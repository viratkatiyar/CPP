/*
===============================================================================
  TOPIC 30: DESIGN PATTERNS IN C++
  Folder: 30_Design_Patterns_CPP/
===============================================================================

  THEORY:
  ─────────────────────────────────────────────────────────────────
  Design patterns are proven solutions to recurring design problems.
  In C++, several patterns have unique, more powerful implementations
  than in other languages, enabled by templates, CRTP, and policies.

  CREATIONAL PATTERNS — how objects are created:
  - Singleton     : one instance, global access
  - Factory       : create objects without specifying exact class
  - Builder       : step-by-step complex object construction
  - Prototype     : clone existing objects

  STRUCTURAL PATTERNS — how objects are composed:
  - CRTP          : Curiously Recurring Template Pattern (static polymorphism)
  - Mixin         : multiple inheritance for composable behaviors
  - Policy-Based  : behavior configured via template parameters

  BEHAVIORAL PATTERNS — how objects communicate:
  - Observer      : event notification (pub/sub)
  - Strategy      : interchangeable algorithms
  - Command       : encapsulate operations as objects
  - Chain of Resp : pass requests along handler chain

  CRTP (Curiously Recurring Template Pattern):
  class Derived : public Base<Derived> — the base knows the derived type.
  Enables static (compile-time) polymorphism without virtual dispatch.
  Zero overhead: no vtable, no pointer indirection.

  POLICY-BASED DESIGN:
  Configure behavior via template parameters (policies).
  class Buffer<AllocPolicy, LogPolicy> — mix and match.
  Replaces complex single inheritance hierarchies.

===============================================================================
*/

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <unordered_map>
#include <stdexcept>
#include <sstream>
#include <algorithm>
#include <mutex>
#include <thread>
using namespace std;

// ─────────────────────────────────────────────
//  PROGRAM 1: Singleton (Thread-Safe, Meyers')
// ─────────────────────────────────────────────
/*
  Meyers' Singleton: guaranteed thread-safe since C++11.
  Static local variable initialization is thread-safe (magic statics).
*/
class Logger {
public:
    static Logger& instance() {
        static Logger inst;  // thread-safe since C++11
        return inst;
    }

    void log(const string& level, const string& msg) {
        ostringstream oss;
        oss << "[" << level << "] " << msg;
        entries_.push_back(oss.str());
        cout << "  " << oss.str() << "\n";
    }

    void info (const string& m) { log("INFO ", m); }
    void warn (const string& m) { log("WARN ", m); }
    void error(const string& m) { log("ERROR", m); }
    size_t count() const { return entries_.size(); }

    // Delete copy/move — singleton must not be duplicated
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

private:
    Logger() { cout << "  [Logger constructed]\n"; }
    vector<string> entries_;
};

void program1_singleton() {
    cout << "=== Singleton (Thread-Safe) ===\n";
    Logger::instance().info("Application started");
    Logger::instance().warn("Connection pool low");

    // Same instance from different call sites
    auto& log = Logger::instance();
    log.error("Disk nearly full");

    cout << "  Total entries: " << Logger::instance().count() << "\n";
    cout << "  [All references point to same instance]\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 2: Factory Method & Registry (type-safe)
// ─────────────────────────────────────────────
class Shape {
public:
    virtual ~Shape() = default;
    virtual string name()   const = 0;
    virtual double area()   const = 0;
    virtual string describe() const {
        ostringstream oss;
        oss << name() << " area=" << fixed;
        oss.precision(2);
        oss << area();
        return oss.str();
    }
};

class Circle : public Shape {
    double r_;
public:
    explicit Circle(double r) : r_(r) {}
    string name() const override { return "Circle"; }
    double area() const override { return 3.14159 * r_ * r_; }
};

class Rectangle : public Shape {
    double w_, h_;
public:
    Rectangle(double w, double h) : w_(w), h_(h) {}
    string name() const override { return "Rectangle"; }
    double area() const override { return w_ * h_; }
};

class Triangle : public Shape {
    double b_, h_;
public:
    Triangle(double b, double h) : b_(b), h_(h) {}
    string name() const override { return "Triangle"; }
    double area() const override { return 0.5 * b_ * h_; }
};

// Factory Registry: maps type names → factory functions
class ShapeFactory {
public:
    using Creator = function<unique_ptr<Shape>(const vector<double>&)>;

    static ShapeFactory& instance() {
        static ShapeFactory inst;
        return inst;
    }

    void registerShape(const string& type, Creator creator) {
        registry_[type] = move(creator);
    }

    unique_ptr<Shape> create(const string& type, const vector<double>& args) const {
        auto it = registry_.find(type);
        if (it == registry_.end())
            throw invalid_argument("Unknown shape: " + type);
        return it->second(args);
    }

    vector<string> types() const {
        vector<string> ts;
        for (auto& [k, v] : registry_) ts.push_back(k);
        sort(ts.begin(), ts.end());
        return ts;
    }

private:
    ShapeFactory() = default;
    unordered_map<string, Creator> registry_;
};

void program2_factory() {
    cout << "\n=== Factory Method + Registry ===\n";

    auto& factory = ShapeFactory::instance();
    factory.registerShape("circle",    [](const vector<double>& a){ return make_unique<Circle>(a[0]); });
    factory.registerShape("rectangle", [](const vector<double>& a){ return make_unique<Rectangle>(a[0], a[1]); });
    factory.registerShape("triangle",  [](const vector<double>& a){ return make_unique<Triangle>(a[0], a[1]); });

    cout << "  Registered types: ";
    for (auto& t : factory.types()) cout << t << " ";
    cout << "\n";

    for (auto& [type, args] : vector<pair<string, vector<double>>>{
            {"circle",    {5.0}},
            {"rectangle", {3.0, 4.0}},
            {"triangle",  {6.0, 8.0}},
        }) {
        auto shape = factory.create(type, args);
        cout << "  " << shape->describe() << "\n";
    }

    try { factory.create("hexagon", {}); }
    catch (const invalid_argument& e) { cout << "  Error: " << e.what() << "\n"; }
}

// ─────────────────────────────────────────────
//  PROGRAM 3: Builder Pattern
// ─────────────────────────────────────────────
class HttpRequest {
public:
    class Builder {
    public:
        Builder& method(const string& m)                   { method_ = m; return *this; }
        Builder& url(const string& u)                      { url_    = u; return *this; }
        Builder& header(const string& k, const string& v)  { headers_[k] = v; return *this; }
        Builder& body(const string& b)                     { body_   = b; return *this; }
        Builder& timeout(int ms)                           { timeout_ = ms; return *this; }

        HttpRequest build() const {
            if (method_.empty()) throw invalid_argument("Method required");
            if (url_.empty())    throw invalid_argument("URL required");
            return HttpRequest(*this);
        }

    private:
        friend class HttpRequest;
        string method_, url_, body_;
        unordered_map<string,string> headers_;
        int timeout_ = 5000;
    };

    void print() const {
        cout << "  " << method_ << " " << url_ << "\n";
        for (auto& [k, v] : headers_)
            cout << "    " << k << ": " << v << "\n";
        if (!body_.empty())
            cout << "    body: " << body_ << "\n";
        cout << "    timeout: " << timeout_ << "ms\n";
    }

private:
    explicit HttpRequest(const Builder& b)
        : method_(b.method_), url_(b.url_), headers_(b.headers_),
          body_(b.body_), timeout_(b.timeout_) {}

    string method_, url_, body_;
    unordered_map<string, string> headers_;
    int timeout_;
};

void program3_builder() {
    cout << "\n=== Builder Pattern ===\n";

    auto req = HttpRequest::Builder{}
        .method("POST")
        .url("https://api.example.com/users")
        .header("Content-Type", "application/json")
        .header("Authorization", "Bearer secret123")
        .body(R"({"name":"Alice","email":"alice@example.com"})")
        .timeout(10000)
        .build();

    cout << "  Built HttpRequest:\n";
    req.print();

    // Minimal valid request
    auto simple = HttpRequest::Builder{}
        .method("GET")
        .url("https://api.example.com/health")
        .build();
    cout << "  Simple GET:\n";
    simple.print();

    // Validation
    try {
        HttpRequest::Builder{}.build();
    } catch (const invalid_argument& e) {
        cout << "  Validation: " << e.what() << "\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 4 (HARD): CRTP — Static Polymorphism
// ─────────────────────────────────────────────
/*
  CRTP: Base<Derived> uses static_cast<Derived*>(this) to call derived methods.
  Result: polymorphic behavior with ZERO virtual dispatch overhead.
  Used in: std::iterator, std::enable_shared_from_this, Boost, Eigen.
*/
template<typename Derived>
class Comparable {
public:
    // Define == and < in derived, get all 6 operators for free
    bool operator!=(const Derived& o) const { return !(*asDerived() == o); }
    bool operator<=(const Derived& o) const { return !(o < *asDerived()); }
    bool operator> (const Derived& o) const { return  (o < *asDerived()); }
    bool operator>=(const Derived& o) const { return !(*asDerived() < o); }

private:
    const Derived* asDerived() const { return static_cast<const Derived*>(this); }
};

template<typename Derived>
class Printable {
public:
    string toString() const { return static_cast<const Derived*>(this)->toStringImpl(); }
    void   print()    const { cout << "  " << toString() << "\n"; }
};

template<typename Derived>
class Cloneable {
public:
    unique_ptr<Derived> clone() const {
        return make_unique<Derived>(*static_cast<const Derived*>(this));
    }
};

// Derive from multiple CRTP bases — composable behaviors
class Version
    : public Comparable<Version>
    , public Printable<Version>
    , public Cloneable<Version>
{
public:
    Version(int maj, int min, int pat) : major(maj), minor(min), patch(pat) {}

    // Required by Comparable<Version>
    bool operator==(const Version& o) const {
        return major==o.major && minor==o.minor && patch==o.patch;
    }
    bool operator<(const Version& o) const {
        if (major != o.major) return major < o.major;
        if (minor != o.minor) return minor < o.minor;
        return patch < o.patch;
    }

    // Required by Printable<Version>
    string toStringImpl() const {
        return to_string(major)+"."+to_string(minor)+"."+to_string(patch);
    }

    int major, minor, patch;
};

void program4_crtp() {
    cout << "\n=== CRTP — Static Polymorphism ===\n";

    Version v1{1,2,3}, v2{1,3,0}, v3{2,0,0}, v4{1,2,3};

    v1.print(); v2.print(); v3.print();

    cout << "  v1 < v2:  " << boolalpha << (v1 < v2)  << "\n";
    cout << "  v1 == v4: " << (v1 == v4) << "\n";
    cout << "  v3 > v2:  " << (v3 > v2)  << "\n";
    cout << "  v1 <= v4: " << (v1 <= v4) << "\n";

    // Clone
    auto v1c = v1.clone();
    v1c->major = 99;
    cout << "  original: " << v1.toString() << " clone: " << v1c->toString() << "\n";

    // Can sort Version objects (uses our CRTP operators)
    vector<Version> vers = {v3, v1, v2, v4};
    sort(vers.begin(), vers.end());
    cout << "  sorted: ";
    for (auto& v : vers) cout << v.toString() << " ";
    cout << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 5 (HARD): Observer Pattern (Type-Safe Event System)
// ─────────────────────────────────────────────
template<typename... EventArgs>
class Event {
public:
    using Handler = function<void(EventArgs...)>;

    void subscribe(Handler h) { handlers_.push_back(move(h)); }

    void emit(EventArgs... args) const {
        for (auto& h : handlers_) h(args...);
    }

    size_t subscriberCount() const { return handlers_.size(); }

private:
    vector<Handler> handlers_;
};

class Button {
public:
    Event<string> onClick;
    Event<int, int> onMove;  // x, y

    void click(const string& label) {
        cout << "  [Button] clicked: " << label << "\n";
        onClick.emit(label);
    }

    void move(int x, int y) {
        onMove.emit(x, y);
    }
};

void program5_observer() {
    cout << "\n=== Observer Pattern (Type-Safe Events) ===\n";

    Button btn;

    // Multiple subscribers
    btn.onClick.subscribe([](const string& label) {
        cout << "  [Handler 1] Button clicked: " << label << "\n";
    });
    btn.onClick.subscribe([](const string& label) {
        cout << "  [Handler 2] Logging click: " << label << "\n";
    });
    btn.onMove.subscribe([](int x, int y) {
        cout << "  [Move handler] at (" << x << "," << y << ")\n";
    });

    cout << "  onClick subscribers: " << btn.onClick.subscriberCount() << "\n";

    btn.click("Submit");
    btn.click("Cancel");
    btn.move(100, 200);
}

// ─────────────────────────────────────────────
//  PROGRAM 6 (HARD): Policy-Based Design
// ─────────────────────────────────────────────
// Policies: separate, interchangeable behaviors as template params

struct NoLog {
    void log(const string&) {}
};

struct ConsoleLog {
    void log(const string& msg) { cout << "  [LOG] " << msg << "\n"; }
};

struct DefaultAlloc {
    void* allocate(size_t n) { return ::operator new(n); }
    void  deallocate(void* p, size_t) { ::operator delete(p); }
};

struct TrackingAlloc {
    size_t allocated_ = 0;
    void* allocate(size_t n) {
        allocated_ += n;
        cout << "  [ALLOC] " << n << " bytes (total=" << allocated_ << ")\n";
        return ::operator new(n);
    }
    void deallocate(void* p, size_t n) {
        cout << "  [FREE ] " << n << " bytes\n";
        ::operator delete(p);
    }
};

template<typename T,
         typename AllocPolicy = DefaultAlloc,
         typename LogPolicy   = NoLog>
class SmartBuffer : private AllocPolicy, private LogPolicy {
public:
    explicit SmartBuffer(size_t cap)
        : capacity_(cap), size_(0) {
        data_ = static_cast<T*>(AllocPolicy::allocate(cap * sizeof(T)));
        LogPolicy::log("Buffer constructed cap=" + to_string(cap));
    }

    ~SmartBuffer() {
        for (size_t i = 0; i < size_; i++) data_[i].~T();
        AllocPolicy::deallocate(data_, capacity_ * sizeof(T));
        LogPolicy::log("Buffer destroyed");
    }

    void push(const T& val) {
        if (size_ >= capacity_) throw overflow_error("Buffer full");
        new (data_ + size_) T(val);
        ++size_;
        LogPolicy::log("push -> size=" + to_string(size_));
    }

    const T& operator[](size_t i) const { return data_[i]; }
    size_t size() const { return size_; }

private:
    T*     data_;
    size_t capacity_, size_;
};

void program6_policy() {
    cout << "\n=== Policy-Based Design ===\n";

    // Default buffer — no logging, default alloc
    SmartBuffer<int> buf1(4);
    buf1.push(10); buf1.push(20); buf1.push(30);
    cout << "  buf1: ";
    for (size_t i = 0; i < buf1.size(); i++) cout << buf1[i] << " ";
    cout << "\n";

    // With tracking alloc + console log — different behavior, same interface!
    cout << "  --- Tracked + Logged Buffer ---\n";
    SmartBuffer<int, TrackingAlloc, ConsoleLog> buf2(3);
    buf2.push(100);
    buf2.push(200);
}

// ─────────────────────────────────────────────
//  PROGRAM 7 (GOOGLE LEVEL): Command Pattern + Chain of Responsibility
// ─────────────────────────────────────────────
class Command {
public:
    virtual ~Command() = default;
    virtual void execute() = 0;
    virtual void undo()    = 0;
    virtual string name()  const = 0;
};

class TextEditor {
public:
    void insertText(const string& text)    { doc_ += text; }
    void deleteChars(size_t n)             { if (n <= doc_.size()) doc_.erase(doc_.size()-n); }
    string document() const                { return doc_; }

private:
    string doc_;
};

class InsertCmd : public Command {
    TextEditor& editor_; string text_;
public:
    InsertCmd(TextEditor& e, string t) : editor_(e), text_(move(t)) {}
    void execute() override { editor_.insertText(text_); }
    void undo()    override { editor_.deleteChars(text_.size()); }
    string name()  const override { return "Insert(\"" + text_ + "\")"; }
};

class CommandHistory {
public:
    void execute(unique_ptr<Command> cmd) {
        cout << "  [EXEC] " << cmd->name() << "\n";
        cmd->execute();
        history_.push_back(move(cmd));
    }

    bool undo() {
        if (history_.empty()) return false;
        auto& cmd = history_.back();
        cout << "  [UNDO] " << cmd->name() << "\n";
        cmd->undo();
        history_.pop_back();
        return true;
    }

    size_t historySize() const { return history_.size(); }

private:
    vector<unique_ptr<Command>> history_;
};

// Chain of Responsibility: request passes through handlers
class RequestHandler {
public:
    RequestHandler& setNext(RequestHandler* next) { next_ = next; return *next; }

    virtual bool handle(int priority, const string& msg) {
        if (next_) return next_->handle(priority, msg);
        cout << "  [No handler for priority " << priority << "]\n";
        return false;
    }

    virtual ~RequestHandler() = default;

protected:
    RequestHandler* next_ = nullptr;
};

class CriticalHandler : public RequestHandler {
public:
    bool handle(int pri, const string& msg) override {
        if (pri >= 9) {
            cout << "  [CRITICAL] " << msg << " — paging on-call!\n";
            return true;
        }
        return RequestHandler::handle(pri, msg);
    }
};

class HighHandler : public RequestHandler {
public:
    bool handle(int pri, const string& msg) override {
        if (pri >= 6) {
            cout << "  [HIGH    ] " << msg << " — creating ticket\n";
            return true;
        }
        return RequestHandler::handle(pri, msg);
    }
};

class LowHandler : public RequestHandler {
public:
    bool handle(int pri, const string& msg) override {
        if (pri >= 1) {
            cout << "  [LOW     ] " << msg << " — logged\n";
            return true;
        }
        return RequestHandler::handle(pri, msg);
    }
};

void program7_command_chain() {
    cout << "\n=== Command Pattern + Chain of Responsibility ===\n";

    // Command: text editor with undo
    cout << "  --- Command Pattern: Text Editor with Undo ---\n";
    TextEditor editor;
    CommandHistory history;
    history.execute(make_unique<InsertCmd>(editor, "Hello"));
    history.execute(make_unique<InsertCmd>(editor, ", World"));
    history.execute(make_unique<InsertCmd>(editor, "!"));
    cout << "  Doc: \"" << editor.document() << "\"\n";

    history.undo();
    cout << "  After 1 undo: \"" << editor.document() << "\"\n";
    history.undo();
    cout << "  After 2 undo: \"" << editor.document() << "\"\n";

    // Chain of Responsibility: alert escalation
    cout << "\n  --- Chain of Responsibility: Alert Routing ---\n";
    CriticalHandler critical;
    HighHandler high;
    LowHandler low;
    critical.setNext(&high).setNext(&low);  // chain: critical → high → low

    for (auto& [pri, msg] : vector<pair<int,string>>{
            {2, "Cache miss rate elevated"},
            {7, "API latency >200ms"},
            {10, "Database unreachable"},
            {5, "Memory usage 80%"}}) {
        critical.handle(pri, msg);
    }
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: What is CRTP and what is it used for?
      → "Curiously Recurring Template Pattern": class Derived : Base<Derived>.
        The base uses static_cast<Derived*>(this) to call derived methods.
        Provides compile-time polymorphism — no vtable, no virtual overhead.
        Used for: mixins, static interface enforcement, zero-cost abstractions.
        Real examples: std::enable_shared_from_this, Boost.Iterator, Eigen.

  Q2: What is Policy-Based Design?
      → Decompose complex classes into orthogonal "policies" — template params
        that provide specific behaviors. Each policy handles one concern.
        Example: SmartBuffer<T, AllocPolicy, LogPolicy>.
        Benefit: all combinations at zero cost, configured at compile time.
        vs inheritance: no vtable overhead, can specialize each policy.

  Q3: Why is Meyers' Singleton thread-safe?
      → C++11 guarantees that static local variable initialization is
        thread-safe: if two threads reach the static declaration, one waits
        while the other initializes. No mutex needed for the init itself.
        Note: the singleton's OPERATIONS may still need thread safety.

  Q4: When Factory vs Builder?
      → Factory: creates objects in one step, hides which subclass is created.
          Good for: polymorphic type, when one set of params is enough.
        Builder: constructs complex objects step-by-step with chainable calls.
          Good for: many optional params, immutable result, fluent API.

  Q5: Command vs Strategy?
      → Strategy: encapsulates an interchangeable algorithm (HOW to do X).
          Example: SortPolicy, CompressStrategy.
        Command: encapsulates an operation with possible undo (WHAT to do).
          Example: Insert/Delete text command with undo/redo support.
          Command stores state (parameters, targets) needed for undo.

  Q6: What is the Observer pattern and what are its downsides?
      → Publisher maintains list of subscriber callbacks. On event: notify all.
        Downsides: event loops / cascades. Subscribers must manage lifetime
        (dangling references if subscriber destroyed before publisher).
        Modern: use weak_ptr for subscribers, or an explicit unsubscribe mechanism.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=========================================\n";
    cout << "  TOPIC 30: DESIGN PATTERNS IN C++       \n";
    cout << "  Singleton, Factory, Builder, CRTP,     \n";
    cout << "  Observer, Policy-Based, Command, Chain \n";
    cout << "=========================================\n";

    program1_singleton();
    program2_factory();
    program3_builder();
    program4_crtp();
    program5_observer();
    program6_policy();
    program7_command_chain();

    return 0;
}
