/*
===============================================================================
  TOPIC 25: EXCEPTION HANDLING IN C++
  Folder: 25_Exception_Handling/
===============================================================================

  THEORY:
  ─────────────────────────────────────────────────────────────────
  EXCEPTIONS provide a structured way to handle runtime errors
  without polluting normal control flow with error-return codes.

  CORE MECHANICS:
  throw expr;             — signals an error (any type, usually std::exception)
  try { ... }             — guards code that might throw
  catch (Type& e) { ... } — handles exceptions of Type (or derived)
  catch (...) { ... }     — catch-all (use sparingly)

  STACK UNWINDING:
  When an exception is thrown, C++ unwinds the call stack until a
  matching catch block is found. Destructors of ALL local objects
  in the unwound scopes are called (RAII guarantees!).
  If no handler found → std::terminate() → abort.

  EXCEPTION HIERARCHY (std::exception):
  ┌─────────────────────────────────────────────────────────┐
  │ std::exception          (what() const noexcept)         │
  ├────────────────────────────────────────────────────────-┤
  │   std::logic_error                                      │
  │     ├─ std::invalid_argument                            │
  │     ├─ std::out_of_range                                │
  │     ├─ std::domain_error                                │
  │     └─ std::length_error                                │
  │   std::runtime_error                                    │
  │     ├─ std::overflow_error                              │
  │     ├─ std::underflow_error                             │
  │     └─ std::range_error                                 │
  │   std::bad_alloc       (from new)                       │
  │   std::bad_cast        (from dynamic_cast)              │
  │   std::bad_typeid      (from typeid on nullptr)         │
  └─────────────────────────────────────────────────────────┘

  NOEXCEPT SPECIFIER:
  void f() noexcept;        — guarantees f() never throws
  void f() noexcept(cond);  — conditional noexcept
  → If noexcept function throws: std::terminate() called immediately.
  → std::move in containers requires noexcept (for strong exception safety).
  → The compiler can optimize more aggressively.

  EXCEPTION SAFETY LEVELS (Abrahams guarantees):
  ┌───────────────────┬──────────────────────────────────────────────────┐
  │ Level             │ Guarantee                                        │
  ├───────────────────┼──────────────────────────────────────────────────┤
  │ No-throw          │ Never throws (noexcept). Strongest.              │
  │ Strong            │ All-or-nothing: on exception, state is unchanged │
  │ Basic             │ No leak, invariants intact; state may change     │
  │ None (weak)       │ No guarantees at all — AVOID                     │
  └───────────────────┴──────────────────────────────────────────────────┘

  RETHROWING:
  catch (std::exception& e) {
    log(e.what());
    throw;  // rethrow the SAME exception (preserves type!)
    // throw e;  ← WRONG: slices to std::exception!
  }

  std::current_exception() / std::rethrow_exception():
  Capture and store exception objects for later rethrowing.

  EXCEPTION TRANSLATION:
  Convert low-level exceptions to domain-specific ones at API boundaries.

  GOOGLE RULE:
  → Prefer RAII over exception-based cleanup (already guaranteed by RAII).
  → Never use exceptions for flow control or expected conditions.
  → noexcept destructors (compilers enforce this in C++11).
  → Catch by CONST REFERENCE: catch (const std::exception& e)

===============================================================================
*/

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include <memory>
#include <sstream>
#include <exception>
#include <functional>
#include <cassert>
using namespace std;

// ─────────────────────────────────────────────
//  PROGRAM 1 (BASIC): throw, try, catch — all std::exception types
// ─────────────────────────────────────────────
double safeDivide(double a, double b) {
    if (b == 0.0) throw runtime_error("Division by zero");
    return a / b;
}

int safeArrayAccess(const vector<int>& v, int idx) {
    if (idx < 0 || idx >= (int)v.size())
        throw out_of_range("Index " + to_string(idx) + " out of range [0," + to_string(v.size()) + ")");
    return v[idx];
}

void program1_basic_exceptions() {
    cout << "=== Basic try/catch/throw ===\n";

    // runtime_error
    try {
        double r = safeDivide(10.0, 0.0);
        (void)r;  // won't reach here
    } catch (const runtime_error& e) {
        cout << "  Caught runtime_error: " << e.what() << "\n";
    }

    // out_of_range
    vector<int> v = {1, 2, 3};
    try {
        int x = safeArrayAccess(v, 10);
        (void)x;
    } catch (const out_of_range& e) {
        cout << "  Caught out_of_range: " << e.what() << "\n";
    }

    // invalid_argument
    try {
        throw invalid_argument("Negative numbers not allowed");
    } catch (const invalid_argument& e) {
        cout << "  Caught invalid_argument: " << e.what() << "\n";
    }

    // bad_alloc (simulate via new)
    try {
        // Request absurdly large memory to trigger bad_alloc
        volatile size_t huge = static_cast<size_t>(-1);  // near max
        if (huge > 1'000'000'000'000ULL) {
            throw bad_alloc();  // simulate
        }
    } catch (const bad_alloc& e) {
        cout << "  Caught bad_alloc: " << e.what() << "\n";
    }

    // Catch-all base class
    auto throwRandom = [](int n) {
        if (n % 2 == 0) throw logic_error("even number logic failure");
        throw runtime_error("odd number runtime failure");
    };
    for (int i = 0; i < 2; i++) {
        try {
            throwRandom(i);
        } catch (const exception& e) {
            cout << "  Caught base std::exception: [" << typeid(e).name() << "] " << e.what() << "\n";
        }
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 2 (MEDIUM): Custom Exception Hierarchy
// ─────────────────────────────────────────────
/*
  Best practice: derive from std::exception or its subclasses.
  Provide what() override. Store context.
*/
class AppException : public runtime_error {
public:
    explicit AppException(const string& msg, int code = -1)
        : runtime_error(msg), code_(code) {}

    int code() const noexcept { return code_; }

    // Override what() to include code
    const char* what() const noexcept override {
        // Rebuild message with code (cached in full_message_)
        static string buf;
        buf = "[E" + to_string(code_) + "] " + runtime_error::what();
        return buf.c_str();
    }

private:
    int code_;
};

class DatabaseException : public AppException {
public:
    DatabaseException(const string& msg, const string& query, int code = 5001)
        : AppException(msg, code), query_(query) {}
    const string& query() const noexcept { return query_; }

private:
    string query_;
};

class NetworkException : public AppException {
public:
    NetworkException(const string& msg, int httpCode, int appCode = 5002)
        : AppException(msg, appCode), httpCode_(httpCode) {}
    int httpCode() const noexcept { return httpCode_; }

private:
    int httpCode_;
};

void simulateDbQuery(bool fail) {
    if (fail) throw DatabaseException("Connection refused", "SELECT * FROM users", 5001);
}

void simulateHttpRequest(int status) {
    if (status >= 500) throw NetworkException("Server error", status);
    if (status >= 400) throw NetworkException("Client error", status);
}

void program2_custom_exceptions() {
    cout << "\n=== Custom Exception Hierarchy ===\n";

    // DatabaseException
    try {
        simulateDbQuery(true);
    } catch (const DatabaseException& e) {
        cout << "  DB error: " << e.what() << "\n";
        cout << "  Query: " << e.query() << "\n";
        cout << "  Code: " << e.code() << "\n";
    }

    // NetworkException
    for (int status : {200, 404, 503}) {
        try {
            simulateHttpRequest(status);
            cout << "  HTTP " << status << ": OK\n";
        } catch (const NetworkException& e) {
            cout << "  HTTP " << e.httpCode() << " error: " << e.what() << "\n";
        } catch (const AppException& e) {
            cout << "  App error: " << e.what() << "\n";
        }
    }

    // CATCH ORDER MATTERS: Derived first, base last
    try {
        throw DatabaseException("Disk full", "INSERT INTO logs", 5010);
    } catch (const DatabaseException& e) {
        cout << "  Caught specific DatabaseException: " << e.what() << "\n";
    } catch (const AppException& e) {           // would also catch DatabaseException
        cout << "  (Would be caught here too)\n";
    } catch (const runtime_error& e) {           // and here
        cout << "  (And here)\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 3 (MEDIUM): Stack Unwinding & RAII Safety
// ─────────────────────────────────────────────
/*
  Stack unwinding calls destructors of local objects in reverse order.
  RAII resources (unique_ptr, fstream, etc.) are always released.
  This is WHY RAII is the right pattern for resource management.
*/
struct Guard {
    string name;
    explicit Guard(string n) : name(move(n)) {
        cout << "  [GUARD] " << name << " acquired\n";
    }
    ~Guard() {
        cout << "  [GUARD] " << name << " released (dtor)\n";
    }
};

void inner() {
    Guard g3("DB connection");
    cout << "  inner(): about to throw\n";
    throw runtime_error("Something went wrong in inner()");
    // g3 destructor IS called even though we throw here
}

void middle() {
    Guard g2("File handle");
    inner();  // throws
    // g2 destructor IS called
}

void program3_stack_unwinding() {
    cout << "\n=== Stack Unwinding & RAII ===\n";

    try {
        Guard g1("Mutex lock");
        middle();  // triggers throw deep inside
    } catch (const runtime_error& e) {
        cout << "  Caught: " << e.what() << "\n";
        cout << "  [All Guards released correctly — no leaks!]\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 4 (MEDIUM): noexcept – Specifier & Operator
// ─────────────────────────────────────────────
class FastBuffer {
public:
    explicit FastBuffer(size_t size) : data_(new double[size]), size_(size) {}
    ~FastBuffer() { delete[] data_; }

    // Move constructor MUST be noexcept for vector to use it during reallocation
    FastBuffer(FastBuffer&& other) noexcept
        : data_(other.data_), size_(other.size_) {
        other.data_ = nullptr;
        other.size_ = 0;
        cout << "  [noexcept move]\n";
    }

    FastBuffer(const FastBuffer& other)
        : data_(new double[other.size_]), size_(other.size_) {
        copy(other.data_, other.data_ + size_, data_);
        cout << "  [copy — slower]\n";
    }

    FastBuffer& operator=(FastBuffer&&)      noexcept = default;
    FastBuffer& operator=(const FastBuffer&)          = default;

    size_t size() const noexcept { return size_; }

private:
    double* data_;
    size_t  size_;
};

void safeOp() noexcept {
    int x = 1 + 1;
    (void)x;
}

void riskyOp() {  // may throw
    throw runtime_error("Risky!");
}

void program4_noexcept() {
    cout << "\n=== noexcept Specifier & Operator ===\n";

    // noexcept operator: compile-time check
    cout << "  noexcept(safeOp()):  " << boolalpha << noexcept(safeOp())  << "\n";
    cout << "  noexcept(riskyOp()): " << noexcept(riskyOp()) << "\n";

    // Vector of FastBuffer: uses move ctor (noexcept) during reallocation
    vector<FastBuffer> vec;
    cout << "  Pushing 3 buffers (should use move, not copy):\n";
    vec.push_back(FastBuffer(100));
    vec.push_back(FastBuffer(200));
    vec.push_back(FastBuffer(300));

    cout << "  Buffer sizes: ";
    for (auto& b : vec) cout << b.size() << " ";
    cout << "\n";

    // Type traits for noexcept
    cout << "  is_nothrow_move_constructible<FastBuffer>: "
         << is_nothrow_move_constructible<FastBuffer>::value << "\n";
    cout << "  is_nothrow_move_constructible<vector<int>>: "
         << is_nothrow_move_constructible<vector<int>>::value << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 5 (HARD): Exception Safety — Strong Guarantee
// ─────────────────────────────────────────────
/*
  STRONG exception safety: if an operation throws, the object
  remains in its exact pre-operation state (all-or-nothing).

  Pattern: copy → operate on copy → swap (swap is noexcept).
  Known as copy-modify-swap.
*/
class AccountLedger {
public:
    AccountLedger() : balance_(0) {}

    // BASIC safety: may change state before throwing
    void addEntryUnsafe(double amount, const string& desc) {
        if (amount == 0) throw invalid_argument("Zero amount not allowed");
        balance_ += amount;                // state changed!
        entries_.push_back({amount, desc});
        if (desc.empty()) {
            balance_ -= amount;            // try to rollback, but already messy
            entries_.pop_back();
            throw invalid_argument("Empty description");
        }
    }

    // STRONG safety: copy-modify-swap pattern
    void addEntryStrong(double amount, const string& desc) {
        if (amount == 0) throw invalid_argument("Zero amount not allowed");
        if (desc.empty()) throw invalid_argument("Empty description");

        // All validation done BEFORE modifying *this
        auto newEntries = entries_;             // copy
        double newBalance = balance_ + amount;  // compute new balance

        // If anything above this line throws, *this is UNCHANGED.
        // Only the copies are affected.
        // Now perform the no-throw swap:
        entries_ = move(newEntries);            // noexcept
        balance_ = newBalance;                  // noexcept (arithmetic)

        cout << "  + Added: " << desc << " (" << amount << ") balance=" << balance_ << "\n";
    }

    double balance() const noexcept { return balance_; }
    size_t count()   const noexcept { return entries_.size(); }

private:
    struct Entry { double amount; string desc; };
    double          balance_;
    vector<Entry>   entries_;
};

void program5_exception_safety() {
    cout << "\n=== Exception Safety — Strong Guarantee ===\n";

    AccountLedger ledger;
    ledger.addEntryStrong(1000.0, "Initial deposit");
    ledger.addEntryStrong( 500.0, "Second deposit");

    cout << "  Before failed op: balance=" << ledger.balance() << " entries=" << ledger.count() << "\n";
    try {
        ledger.addEntryStrong(0.0, "");  // throws BEFORE any modification
    } catch (const invalid_argument& e) {
        cout << "  Caught: " << e.what() << "\n";
    }
    cout << "  After failed op: balance=" << ledger.balance() << " entries=" << ledger.count() << "\n";
    cout << "  [Ledger state unchanged — strong guarantee!]\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 6 (HARD): Rethrow, Exception Pointers & Nested Exceptions
// ─────────────────────────────────────────────
void logAndRethrow(const string& context) {
    try {
        throw;  // rethrow the current active exception
    } catch (const exception& e) {
        cout << "  [LOG] " << context << ": " << e.what() << "\n";
        throw;  // rethrow again (type preserved!)
    }
}

void program6_rethrow_nested() {
    cout << "\n=== Rethrow & Nested Exceptions ===\n";

    // Plain rethrow
    try {
        try {
            throw DatabaseException("Table not found", "SELECT * FROM orders");
        } catch (...) {
            logAndRethrow("DB Layer");
        }
    } catch (const DatabaseException& e) {
        cout << "  Final catch DatabaseException: " << e.what() << "\n";
    }

    // std::exception_ptr — store and rethrow later
    cout << "\n  --- exception_ptr (defer rethrow) ---\n";
    exception_ptr stored;
    try {
        throw runtime_error("Deferred error");
    } catch (...) {
        stored = current_exception();  // capture
    }
    cout << "  Exception captured, doing other work...\n";
    // Later:
    try {
        rethrow_exception(stored);
    } catch (const runtime_error& e) {
        cout << "  Rethrown later: " << e.what() << "\n";
    }

    // std::nested_exception: wrap one exception inside another
    cout << "\n  --- Nested Exceptions ---\n";
    auto translateError = [](auto func, const string& context) {
        try { func(); }
        catch (...) {
            throw_with_nested(
                AppException("Error in " + context, 9001)
            );
        }
    };
    try {
        translateError([]{
            throw runtime_error("low-level I/O failure");
        }, "DataLoader");
    } catch (const AppException& outer) {
        cout << "  Outer: " << outer.what() << "\n";
        try {
            rethrow_if_nested(outer);
        } catch (const runtime_error& inner) {
            cout << "  Inner: " << inner.what() << "\n";
        }
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 7 (GOOGLE LEVEL): Exception-Safe Resource Manager
// ─────────────────────────────────────────────
/*
  Real-world pattern: a transactional resource manager.
  Provides commit/rollback semantics with full exception safety.
  This is how database drivers and file systems implement atomic operations.
*/
class TransactionManager {
public:
    struct Operation {
        string name;
        function<void()> execute;
        function<void()> rollback;
    };

    void addOperation(const string& name,
                      function<void()> execute,
                      function<void()> rollback) {
        ops_.push_back({name, move(execute), move(rollback)});
    }

    // Commits all operations. On any failure: rolls back ALL completed ones.
    void commit() {
        size_t completed = 0;
        try {
            for (auto& op : ops_) {
                cout << "  [EXEC ] " << op.name << "\n";
                op.execute();
                ++completed;
            }
            ops_.clear();
            cout << "  [COMMIT] All " << completed << " operations committed.\n";
        } catch (...) {
            cout << "  [FAIL ] Failure at step " << completed << ". Rolling back...\n";
            // Rollback in REVERSE order (LIFO)
            for (int i = (int)completed - 1; i >= 0; --i) {
                try {
                    cout << "  [ROLL ] " << ops_[i].name << "\n";
                    ops_[i].rollback();
                } catch (...) {
                    cout << "  [WARN ] Rollback of " << ops_[i].name << " also failed!\n";
                }
            }
            ops_.clear();
            throw;  // rethrow original exception
        }
    }

private:
    vector<Operation> ops_;
};

void program7_transaction_manager() {
    cout << "\n=== Transaction Manager (Exception-Safe) ===\n";

    cout << "--- Successful transaction ---\n";
    {
        TransactionManager tm;
        tm.addOperation("Create user",
            []{ cout << "    user created\n"; },
            []{ cout << "    user deleted (rollback)\n"; });
        tm.addOperation("Send welcome email",
            []{ cout << "    email sent\n"; },
            []{ cout << "    email cancel request sent\n"; });
        tm.addOperation("Log signup",
            []{ cout << "    log written\n"; },
            []{ cout << "    log entry removed\n"; });
        try { tm.commit(); } catch (...) {}
    }

    cout << "\n--- Failing transaction (op3 throws) ---\n";
    {
        TransactionManager tm;
        tm.addOperation("Create user",
            []{ cout << "    user created\n"; },
            []{ cout << "    user deleted (rollback)\n"; });
        tm.addOperation("Debit account",
            []{ cout << "    account debited\n"; },
            []{ cout << "    account credited (rollback)\n"; });
        tm.addOperation("Notify payment service",
            []{ throw runtime_error("Payment service unavailable"); },
            []{ cout << "    payment notification cancelled\n"; });
        try {
            tm.commit();
        } catch (const runtime_error& e) {
            cout << "  [CAUGHT] " << e.what() << " — transaction rolled back.\n";
        }
    }
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: What is stack unwinding?
      → When an exception is thrown, C++ unwinds the call stack looking
        for a matching catch. Every local object's destructor is called
        in reverse order of construction. RAII guarantees no resource leaks.

  Q2: What is the difference between throw; and throw e;?
      → throw;     — rethrows the current exception, preserving its ACTUAL type.
        throw e;   — creates a NEW exception from e, potentially SLICING it
                     to the type of e (loses derived type info). Never do this.

  Q3: What are the four exception safety levels?
      → No-throw:  Never throws (noexcept). Used for destructors, swap, move.
        Strong:    All-or-nothing. If it throws, state is unchanged.
        Basic:     No leaks, invariants held, but state may have changed.
        None/Weak: No guarantees. Avoid.

  Q4: Why must move constructors be noexcept?
      → std::vector reallocates using move if move is noexcept, else copies.
        If move ctor can throw during reallocation, vector can't guarantee
        strong exception safety → falls back to the slower copy.
        Mark all move operations noexcept whenever they can't throw.

  Q5: What is std::exception_ptr and when would you use it?
      → current_exception() captures the active exception into exception_ptr.
        rethrow_exception(ptr) rethrows it. Use cases:
        - Pass exceptions across thread boundaries (std::async does this).
        - Defer exception handling to a later point in the code.
        - Collect multiple exceptions (e.g., parallel operation failures).

  Q6: What is the difference between logic_error and runtime_error?
      → logic_error: programming mistakes detectable before runtime
          (invalid_argument, out_of_range, length_error).
        runtime_error: errors that can only be detected at runtime
          (overflow_error, underflow_error, I/O failures, network errors).

  Q7: How does std::terminate() differ from abort()?
      → std::terminate() is called when exception handling fails
          (unhandled exception, noexcept violation, pure virtual call).
        abort() sends SIGABRT — ungraceful, no cleanup.
        Both are fatal. terminate() calls a registered handler first.
        Set handler with std::set_terminate().
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=========================================\n";
    cout << "  TOPIC 25: EXCEPTION HANDLING           \n";
    cout << "=========================================\n";

    program1_basic_exceptions();
    program2_custom_exceptions();
    program3_stack_unwinding();
    program4_noexcept();
    program5_exception_safety();
    program6_rethrow_nested();
    program7_transaction_manager();

    return 0;
}
