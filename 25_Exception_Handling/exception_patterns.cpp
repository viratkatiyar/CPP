/*
===============================================================================
  TOPIC 25 – FILE 2: ADVANCED EXCEPTION PATTERNS
  25_Exception_Handling/exception_patterns.cpp
===============================================================================

  COVERS:
  - ScopeGuard / ScopeExit — deferred cleanup without RAII wrappers
  - std::error_code / std::error_category — exception-free error handling
  - std::terminate handler customization
  - Exception in constructors & two-phase init
  - std::expected<T,E> — modern error return (C++23 preview, manual impl)
  - Real-world: layered error handling strategy
===============================================================================
*/

#include <iostream>
#include <stdexcept>
#include <functional>
#include <string>
#include <system_error>
#include <cassert>
#include <vector>
#include <memory>
#include <variant>
#include <optional>
using namespace std;

// ─────────────────────────────────────────────
//  1. ScopeGuard — Deferred Cleanup (std::scope_exit preview)
// ─────────────────────────────────────────────
/*
  THEORY: ScopeGuard generalizes RAII for arbitrary cleanup.
  C++26 has std::scope_success, scope_fail, scope_exit in <scope>.
  Here we implement a production-grade version manually.
*/
class ScopeGuard {
public:
    explicit ScopeGuard(function<void()> cleanup)
        : cleanup_(move(cleanup)), dismissed_(false) {}

    ~ScopeGuard() {
        if (!dismissed_) {
            try { cleanup_(); }
            catch (...) { /* Never throw from destructor */ }
        }
    }

    void dismiss() noexcept { dismissed_ = true; }

    ScopeGuard(const ScopeGuard&) = delete;
    ScopeGuard& operator=(const ScopeGuard&) = delete;
    ScopeGuard(ScopeGuard&&) = delete;

private:
    function<void()> cleanup_;
    bool             dismissed_;
};

// Macro-free factory (C++17 — CTAD and lambdas)
#define SCOPE_EXIT(code) ScopeGuard _guard_##__LINE__ ([&]{ code; })

void simulateResourceWork(bool fail) {
    cout << "  [+] Opening database connection\n";
    ScopeGuard closeDb([]{
        cout << "  [-] Database connection closed (ScopeGuard)\n";
    });

    cout << "  [+] Starting transaction\n";
    ScopeGuard rollback([]{
        cout << "  [-] Transaction rolled back (ScopeGuard)\n";
    });

    if (fail) {
        throw runtime_error("Simulated failure mid-operation");
    }

    cout << "  [+] Committing transaction\n";
    rollback.dismiss();   // commit succeeded — don't rollback
    cout << "  [-] Committed (no rollback)\n";
    // closeDb still fires on exit
}

void program1_scope_guard() {
    cout << "=== ScopeGuard / Scope-Exit ===\n\n";

    cout << "  -- Successful path --\n";
    try { simulateResourceWork(false); }
    catch (...) {}

    cout << "\n  -- Failing path --\n";
    try { simulateResourceWork(true); }
    catch (const runtime_error& e) {
        cout << "  Caught: " << e.what() << "\n";
    }
}

// ─────────────────────────────────────────────
//  2. std::error_code & std::error_category
// ─────────────────────────────────────────────
/*
  THEORY:
  error_code is a lightweight, copyable, non-throwing error value.
  Used by: filesystem, networking (Asio), system calls.
  
  error_code = (integer code, error_category*)
  error_category defines: name(), message(code), equivalence rules.
  
  Benefit over exceptions: no overhead, composable, works across ABI.
  Pattern: f(args, error_code& ec) — if ec, check and handle.
*/
enum class AppError {
    Ok = 0,
    NotFound,
    PermissionDenied,
    NetworkTimeout,
    ParseError,
};

class AppErrorCategory : public error_category {
public:
    static const AppErrorCategory& instance() {
        static AppErrorCategory inst;
        return inst;
    }

    const char* name() const noexcept override { return "AppError"; }

    string message(int ev) const override {
        switch (static_cast<AppError>(ev)) {
            case AppError::Ok:              return "success";
            case AppError::NotFound:        return "resource not found";
            case AppError::PermissionDenied:return "permission denied";
            case AppError::NetworkTimeout:  return "network timeout";
            case AppError::ParseError:      return "parse error";
            default:                        return "unknown error";
        }
    }
};

error_code make_app_error(AppError e) {
    return {static_cast<int>(e), AppErrorCategory::instance()};
}

struct UserData { string name; int age; };

bool fetchUser(int id, UserData& out, error_code& ec) {
    ec.clear();
    if (id <= 0) { ec = make_app_error(AppError::ParseError);      return false; }
    if (id > 100){ ec = make_app_error(AppError::NotFound);        return false; }
    if (id == 42){ ec = make_app_error(AppError::PermissionDenied);return false; }
    out = {"User_" + to_string(id), 20 + id % 30};
    return true;
}

void program2_error_code() {
    cout << "\n=== std::error_code & error_category ===\n";

    for (int id : {5, -1, 200, 42}) {
        UserData user;
        error_code ec;
        if (fetchUser(id, user, ec)) {
            cout << "  id=" << id << " -> name=" << user.name << " age=" << user.age << "\n";
        } else {
            cout << "  id=" << id << " -> [" << ec.category().name()
                 << ":" << ec.value() << "] " << ec.message() << "\n";
        }
    }

    // error_code comparison
    auto ec1 = make_app_error(AppError::NotFound);
    auto ec2 = make_app_error(AppError::NotFound);
    auto ec3 = make_app_error(AppError::NetworkTimeout);
    cout << "  ec1 == ec2: " << boolalpha << (ec1 == ec2) << "\n";
    cout << "  ec1 == ec3: " << (ec1 == ec3) << "\n";
    cout << "  bool(ec1):  " << (bool)ec1 << " (true if error)\n";

    // Use with system_error to convert to exception when needed
    if (ec1) {
        try {
            throw system_error(ec1, "While fetching user");
        } catch (const system_error& e) {
            cout << "  system_error: " << e.what() << "\n";
        }
    }
}

// ─────────────────────────────────────────────
//  3. Exception in Constructors & Two-Phase Init
// ─────────────────────────────────────────────
/*
  THEORY:
  A constructor that throws: the object was NEVER created, so its
  destructor is NEVER called. But sub-objects already constructed ARE
  destroyed. RAII + constructor exceptions work together correctly.

  Two-phase init: separate construction from initialization that can fail.
  Anti-pattern: default-construct then call init(). Hard to enforce init() call.
  Better: constructor throws on failure, or use factory function.
*/
class FileDatabase {
public:
    // Constructor can throw — guarantees fully initialized or nothing
    explicit FileDatabase(const string& path, int maxConnections) {
        if (maxConnections <= 0)
            throw invalid_argument("maxConnections must be > 0");
        if (path.empty())
            throw invalid_argument("path cannot be empty");

        // Simulate connection setup
        cout << "  [FileDatabase] Connecting to " << path << "\n";
        path_ = path;
        pool_.resize(maxConnections);
        cout << "  [FileDatabase] Ready with " << maxConnections << " connections\n";
    }

    ~FileDatabase() {
        cout << "  [FileDatabase] Closing connections for " << path_ << "\n";
    }

    // Factory function: wraps constructor, returns optional<>
    static optional<FileDatabase*> tryCreate(const string& path, int maxConn) {
        try {
            return new FileDatabase(path, maxConn);
        } catch (const exception& e) {
            cout << "  [Factory] Failed: " << e.what() << "\n";
            return nullopt;
        }
    }

private:
    string       path_;
    vector<int>  pool_;
};

void program3_constructor_exception() {
    cout << "\n=== Exceptions in Constructors ===\n";

    // Valid construction
    try {
        FileDatabase db("/var/db/myapp.db", 5);
        cout << "  db constructed successfully\n";
        // ~FileDatabase called here
    } catch (...) {}

    // Invalid: throws in constructor
    cout << "\n  -- Constructor throws (bad params) --\n";
    try {
        FileDatabase bad("/var/db/myapp.db", -3);
        (void)bad;
    } catch (const invalid_argument& e) {
        cout << "  Caught in constructor: " << e.what() << "\n";
        cout << "  [Destructor was NOT called — object never existed]\n";
    }

    // Factory pattern
    cout << "\n  -- Factory with optional --\n";
    auto db1 = FileDatabase::tryCreate("/tmp/valid.db", 3);
    auto db2 = FileDatabase::tryCreate("", 0);
    cout << "  db1 created: " << boolalpha << db1.has_value() << "\n";
    cout << "  db2 created: " << db2.has_value() << "\n";
    if (db1) { delete *db1; }
}

// ─────────────────────────────────────────────
//  4. Manual expected<T,E> — Result Type (C++23 std::expected preview)
// ─────────────────────────────────────────────
/*
  THEORY:
  std::expected<T,E> (C++23): a type that holds T on success or E on error.
  Like Rust's Result<T,E>. Better than pair<T,bool> or exceptions for:
    - APIs where failure is common (parsing, validation)
    - Performance-critical code
    - Cross-thread or cross-ABI error passing

  We implement a simplified version using variant.
*/
template<typename T, typename E>
class Expected {
public:
    static Expected ok(T val)    { Expected r; r.data_ = move(val); return r; }
    static Expected err(E e)     { Expected r; r.data_ = move(e);   return r; }

    bool has_value() const { return holds_alternative<T>(data_); }
    explicit operator bool() const { return has_value(); }

    T&       value()       { return get<T>(data_); }
    const T& value() const { return get<T>(data_); }

    E&       error()       { return get<E>(data_); }
    const E& error() const { return get<E>(data_); }

    T value_or(T def) const { return has_value() ? get<T>(data_) : def; }

    // Monadic: apply F if ok
    template<typename F>
    auto and_then(F&& f) -> Expected<invoke_result_t<F,T>, E> {
        if (has_value()) return f(value());
        return Expected<invoke_result_t<F,T>, E>::err(error());
    }

private:
    variant<T, E> data_;
};

using ParseResult = Expected<int, string>;

ParseResult parsePositiveInt(const string& s) {
    try {
        size_t pos;
        int v = stoi(s, &pos);
        if (pos != s.size()) return ParseResult::err("Non-integer suffix: " + s);
        if (v <= 0)          return ParseResult::err("Must be positive, got: " + to_string(v));
        return ParseResult::ok(v);
    } catch (...) {
        return ParseResult::err("Not a number: " + s);
    }
}

void program4_expected() {
    cout << "\n=== Expected<T,E> — Result Type ===\n";

    for (auto& s : {"42", "-5", "abc", "100x", "0"}) {
        auto r = parsePositiveInt(s);
        if (r) cout << "  \"" << s << "\" -> ok: " << r.value() << "\n";
        else   cout << "  \"" << s << "\" -> err: " << r.error() << "\n";
    }

    // Monadic chaining: simple non-template version for demo
    auto r = parsePositiveInt("21");
    if (r) {
        auto r2 = parsePositiveInt(to_string(r.value() * 2));
        cout << "  parse(\"21\") * 2 = " << r2.value_or(-1) << "\n";
    }

    auto bad = parsePositiveInt("xyz");
    cout << "  parse(\"xyz\"): " << (bad ? "ok" : "err: " + bad.error()) << "\n";
}

// ─────────────────────────────────────────────
//  5. Custom std::terminate Handler
// ─────────────────────────────────────────────
/*
  THEORY:
  std::terminate() is called when:
  1. An exception escapes from a noexcept function.
  2. An exception is not caught anywhere (unhandled).
  3. Exception during stack unwinding (double exception).
  4. Pure virtual function called.

  std::set_terminate() installs a custom handler (called ONCE before abort).
  The handler should: log the error, flush outputs, maybe dump core.
  Handler must NOT throw or return — it must terminate the process.
*/
static bool terminateHandlerInstalled = false;

void customTerminateHandler() {
    cerr << "\n  [TERMINATE] Custom handler: ungraceful shutdown!\n";
    cerr << "  [TERMINATE] Flushing logs...\n";
    // In production: flush log sinks, write crash dump, etc.
    abort();
}

void program5_terminate_handler() {
    cout << "\n=== Custom terminate() Handler ===\n";

    auto oldHandler = set_terminate(customTerminateHandler);
    terminateHandlerInstalled = true;

    cout << "  Custom terminate handler installed\n";
    cout << "  Restoring original handler\n";
    set_terminate(oldHandler);  // restore so we don't break other demos
    terminateHandlerInstalled = false;

    // Demonstrate noexcept + throwing causes terminate (normally)
    // Not actually calling it to avoid killing the demo
    cout << "  [noexcept violation would trigger terminate]\n";
    cout << "  [unhandled exception would trigger terminate]\n";
    cout << "  In production: always install a terminate handler for crash reporting\n";
}

// ─────────────────────────────────────────────
//  HARD INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: What happens to fully-constructed sub-objects if a constructor throws?
      → C++ guarantees all fully-constructed sub-objects (base classes, member
        variables, etc.) have their destructors called in reverse order.
        Only the partially-constructed members are NOT destroyed.
        The object's own destructor is NOT called (object never fully constructed).

  Q2: Why is double-exception (exception during unwinding) fatal?
      → If a destructor throws while stack unwinding from another exception,
        C++ has TWO active exceptions — undefined which to propagate.
        C++11: calls std::terminate() if a destructor throws during unwinding.
        RULE: Destructors must NEVER throw. Mark them noexcept.

  Q3: What are the tradeoffs of exceptions vs error_code vs Expected<T,E>?
      → Exceptions:   Best for truly exceptional cases. Zero overhead on success
                      path (zero-cost exceptions). Verbose catch hierarchies.
        error_code:   Lightweight, no overhead, explicit handling required.
                      Used in latency-sensitive code (networking, I/O).
        Expected<T,E>:Monadic composition. Makes errors part of the type.
                      Cannot be ignored accidentally. Rust-style.

  Q4: What is "exception neutrality" in generic code?
      → A generic component (template, library) should not swallow exceptions.
        It must let exceptions propagate through it unchanged.
        Pattern: catch (...) { cleanup(); throw; }  — cleanup then rethrow.
        A library that silently swallows exceptions breaks the user's error handling.

  Q5: How do you write exception-safe generic containers?
      → Use RAII for all resources. Separate "allocation" from "move".
        Key: if move ctor is noexcept, use it (vector realloc is strong safe).
        If T's copy ctor throws mid-insert, container must be in pre-op state.
        Pattern: allocate new memory → copy/move → swap pointers (noexcept).
*/
void hardQuestions() {
    cout << "\n=== Demonstration: Exception Neutrality ===\n";

    // Generic transform that is exception-neutral
    auto safeTransform = [](vector<int>& v, auto f) {
        vector<int> tmp;
        tmp.reserve(v.size());
        for (auto x : v) tmp.push_back(f(x));  // if f throws, tmp is discarded
        v = move(tmp);  // noexcept swap
    };

    vector<int> data = {1, 2, 3, 4, 5};
    safeTransform(data, [](int x){ return x * x; });
    cout << "  safeTransform(square): ";
    for (int x : data) cout << x << " ";
    cout << "\n";

    // If transform throws mid-way: data is UNCHANGED (strong guarantee)
    vector<int> orig = {1, 2, 3, 4, 5};
    try {
        safeTransform(orig, [](int x) -> int {
            if (x == 3) throw runtime_error("Error at 3!");
            return x * 10;
        });
    } catch (const runtime_error& e) {
        cout << "  Caught: " << e.what() << "\n";
        cout << "  orig unchanged: ";
        for (int x : orig) cout << x << " ";
        cout << "\n  [Strong exception safety!]\n";
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=====================================================\n";
    cout << "  TOPIC 25 FILE 2: ADVANCED EXCEPTION PATTERNS      \n";
    cout << "=====================================================\n";

    program1_scope_guard();
    program2_error_code();
    program3_constructor_exception();
    program4_expected();
    program5_terminate_handler();
    hardQuestions();

    return 0;
}
