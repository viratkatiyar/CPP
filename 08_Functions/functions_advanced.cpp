/*
===============================================================================
  TOPIC 8: FUNCTIONS (ADVANCED) IN C++
  Folder: 08_Functions/
===============================================================================

  THEORY:
  ─────────────────────────────────────────────────────────
  A function is a self-contained, named block of code that
  performs a specific task. Core principle: DRY (Don't Repeat Yourself).

  FUNCTION ANATOMY:
  ┌──────────────────────────────────────────────────────────────────┐
  │  [inline] returnType name(param1, param2, ...) [const] [noexcept]│
  │  {                                                               │
  │      // body                                                     │
  │      return value;                                               │
  │  }                                                               │
  └──────────────────────────────────────────────────────────────────┘

  PARAMETER PASSING MODES:
  ┌──────────────────────┬───────────────────────────────────────────┐
  │ Mode                 │ When to Use                               │
  ├──────────────────────┼───────────────────────────────────────────┤
  │ By Value  int x      │ Primitives (int, double, char)            │
  │ By Ref    int& x     │ When you want to modify the original      │
  │ By CRef   const T& x │ Large objects, read-only (PREFERRED)      │
  │ By Ptr    T* p       │ Nullable args, C APIs, optional param     │
  │ By R-Ref  T&& x      │ Move semantics (C++11), sinks             │
  └──────────────────────┴───────────────────────────────────────────┘

  GOOGLE/INDUSTRY RULE:
  - Primitives (int, bool, char, enum) → by value
  - std::string, std::vector, custom classes → by const reference
  - Output parameters → by non-const reference OR return a struct/tuple
  - Avoid raw output pointer params; prefer multiple return values via struct

  FUNCTION FEATURES IN MODERN C++:
  ✅ Overloading          — same name, different signature
  ✅ Default arguments    — rightmost params may have defaults
  ✅ inline/constexpr     — compile-time evaluation
  ✅ Recursion            — function calls itself
  ✅ Lambda (C++11)       — anonymous functions, closures
  ✅ std::function        — type-erased callable wrapper
  ✅ noexcept             — promise not to throw exceptions
  ✅ [[nodiscard]]        — compiler warning if return value ignored
  ✅ Variadic templates   — any number/type of arguments

  LAMBDA SYNTAX:
  [capture_list](param_list) -> return_type { body }

  Capture modes:
  []        – capture nothing
  [=]       – all locals by value (copy)
  [&]       – all locals by reference
  [x]       – only x by value
  [&x]      – only x by reference
  [=, &x]   – everything by value, except x by reference
  [this]    – capture current class instance (in member functions)

  CONSTEXPR FUNCTIONS (C++11/14/17):
  - Evaluated at COMPILE TIME when called with constant arguments
  - Result can be used in array sizes, template parameters, etc.
  - Must be simple: no static locals, no virtual, single return (C++11)
  - C++14: loops and if statements allowed inside constexpr

  NOEXCEPT:
  - Documents that a function won't throw exceptions
  - Enables compiler optimizations (e.g., in move semantics)
  - If it does throw: std::terminate() is called immediately

  [[NODISCARD]] (C++17):
  - Warns if caller ignores the return value
  - Use on functions where ignoring return value is a bug
  - e.g., error codes, allocation results, transform results

===============================================================================
*/

#include <iostream>
#include <string>
#include <vector>
#include <functional>
#include <tuple>
#include <optional>
#include <cmath>
#include <map>
using namespace std;

// ─────────────────────────────────────────────
//  PROGRAM 1 (BASIC): Pass-by-Value vs Pass-by-Reference vs Pass-by-ConstRef
// ─────────────────────────────────────────────

// Value — gets a copy; original unchanged
void scaleByValue(int x, int factor) {
    x *= factor;
    cout << "  inside scaleByValue: x = " << x << " (copy)\n";
}

// Reference — modifies original directly
void scaleByRef(int& x, int factor) {
    x *= factor;
}

// Const reference — reads original; no copy; cannot modify
string repeatWord(const string& word, int n) {
    string result;
    result.reserve(word.size() * n);  // efficient allocation
    for (int i = 0; i < n; i++) result += word;
    return result;
}

void program1_pass_modes() {
    cout << "=== Parameter Passing Modes ===\n";

    int a = 10;
    cout << "Before scaleByValue: a = " << a << "\n";
    scaleByValue(a, 3);
    cout << "After  scaleByValue: a = " << a << "  ← unchanged!\n";

    cout << "Before scaleByRef:   a = " << a << "\n";
    scaleByRef(a, 3);
    cout << "After  scaleByRef:   a = " << a << "  ← changed!\n";

    // Best practice: any non-trivial object → const ref
    string word = "Hello";
    cout << "repeatWord: " << repeatWord(word, 4) << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 2 (BASIC): Function Overloading
// ─────────────────────────────────────────────
/*
   Compiler selects the best match at compile time.
   Overloads differ by: number, type, order of params.
   Return type ALONE does not distinguish overloads.
*/
double area(double radius)                    { return M_PI * radius * radius; }
double area(double length, double width)      { return length * width; }
double area(double a, double b, double c)     {   // triangle via Heron's formula
    double s = (a + b + c) / 2.0;
    return sqrt(s * (s-a) * (s-b) * (s-c));
}

void program2_overloading() {
    cout << "\n=== Overloading: area() ===\n";
    cout << "Circle (r=5):       " << area(5.0)            << "\n";
    cout << "Rectangle (4x6):    " << area(4.0, 6.0)       << "\n";
    cout << "Triangle (3,4,5):   " << area(3.0, 4.0, 5.0)  << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 3 (BASIC): Default Arguments
// ─────────────────────────────────────────────
/*
   Rules:
   - Default values must appear on rightmost parameters.
   - Once a parameter has a default, all to its right must have defaults.
   - Default values normally go in the DECLARATION (header), not definition.
*/
string formatName(const string& first,
                  const string& last,
                  const string& title = "",
                  bool lastFirst = false) {
    if (lastFirst) return last + ", " + first;
    string result;
    if (!title.empty()) result = title + " ";
    result += first + " " + last;
    return result;
}

void program3_default_args() {
    cout << "\n=== Default Arguments ===\n";
    cout << formatName("Alice", "Smith")                        << "\n";
    cout << formatName("Alice", "Smith", "Dr.")                 << "\n";
    cout << formatName("Alice", "Smith", "Dr.", true)           << "\n";
    cout << formatName("Bob", "Jones", "", true)                << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 4 (MEDIUM): constexpr Functions
// ─────────────────────────────────────────────
/*
   constexpr = "can be evaluated at compile time"
   - Used in array sizes, switch cases, template args
   - Falls back to runtime evaluation if called with non-constant args
   - All calculations happen at compile time → zero runtime cost
*/
constexpr int factorial(int n) {
    return (n <= 1) ? 1 : n * factorial(n - 1);
}

constexpr double degreesToRadians(double deg) {
    return deg * M_PI / 180.0;
}

constexpr int power2(int exp) {
    return 1 << exp;  // 2^exp using bit shift
}

void program4_constexpr() {
    cout << "\n=== constexpr Functions ===\n";

    // Evaluated at compile time:
    constexpr int f5 = factorial(5);       // computed at compile time!
    constexpr int size = power2(10);       // 1024
    constexpr double angle = degreesToRadians(45.0);

    cout << "factorial(5) [compile-time] = " << f5    << "\n";
    cout << "2^10         [compile-time] = " << size  << "\n";
    cout << "45° in radians              = " << angle << "\n";

    // Array size using constexpr
    int arr[power2(3)] = {};  // int arr[8] — valid!
    cout << "Array size from constexpr:  " << sizeof(arr)/sizeof(int) << "\n";

    // Runtime evaluation still works
    int n;
    cout << "Enter n: ";
    n = 6;  // simulated
    cout << "factorial(" << n << ") [runtime] = " << factorial(n) << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 5 (MEDIUM): noexcept & [[nodiscard]]
// ─────────────────────────────────────────────
/*
   noexcept:
   - Documents/guarantees no exception will be thrown
   - Critical for move operations (rule: make move ctors noexcept)
   - Enables compiler optimizations in STL containers
   
   [[nodiscard]] (C++17):
   - Warning if caller discards the return value
   - Perfect for: factory functions, error codes, bool results
*/

[[nodiscard]] bool connectToDatabase(const string& url) noexcept {
    // Simulated: would attempt DB connection
    return url.find("://") != string::npos;  // trivial validity check
}

[[nodiscard]] int safeDivide(int a, int b, int& result) noexcept {
    if (b == 0) return -1;  // error code — NEVER ignored (nodiscard)
    result = a / b;
    return 0;   // success
}

void program5_noexcept_nodiscard() {
    cout << "\n=== noexcept & [[nodiscard]] ===\n";

    // [[nodiscard]]: ignoring return value → compiler warning
    bool connected = connectToDatabase("postgresql://localhost:5432/mydb");
    cout << "DB connected: " << boolalpha << connected << "\n";

    // connectToDatabase("bad_url"); // ← compiler warns: nodiscard result ignored!

    int result = 0;
    if (safeDivide(100, 4, result) == 0) {
        cout << "100 / 4 = " << result << "\n";
    }
    if (safeDivide(100, 0, result) != 0) {
        cout << "Division by zero: error returned safely!\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 6 (MEDIUM): Returning Multiple Values
// ─────────────────────────────────────────────
/*
   Modern C++ approaches (prefer over output parameters):
   1. std::pair<T1, T2>       — two values
   2. std::tuple<T...>         — multiple values
   3. struct                   — named fields (most readable)
   4. std::optional<T>         — value or "nothing" (C++17)
   
   GOOGLE STYLE: prefer struct with named fields over tuple.
*/
struct DivisionResult {
    int quotient;
    int remainder;
};

DivisionResult divide(int dividend, int divisor) {
    return {dividend / divisor, dividend % divisor};
}

// optional: returns "no value" if file not found
optional<string> readConfigValue(const string& key) {
    // Simulated config
    if (key == "host")    return "localhost";
    if (key == "port")    return "5432";
    return nullopt;  // key not found
}

// C++17 structured bindings
tuple<string, int, double> getEmployeeInfo() {
    return {"Alice", 30, 95000.0};
}

void program6_multiple_return() {
    cout << "\n=== Multiple Return Values ===\n";

    // Struct return
    auto [q, r] = divide(17, 5);  // C++17 structured binding
    cout << "17 / 5 = " << q << " remainder " << r << "\n";

    // optional
    for (const string& key : {"host", "port", "password"}) {
        auto val = readConfigValue(key);
        if (val.has_value()) {
            cout << "Config[" << key << "] = " << val.value() << "\n";
        } else {
            cout << "Config[" << key << "] = NOT FOUND\n";
        }
    }

    // tuple structured binding
    auto [name, age, salary] = getEmployeeInfo();
    cout << "Employee: " << name << ", age " << age << ", salary $" << salary << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 7 (MEDIUM): Lambda Expressions (C++11/14/17/20)
// ─────────────────────────────────────────────
void program7_lambdas() {
    cout << "\n=== Lambda Expressions ===\n";

    // Basic lambda
    auto add = [](int a, int b) { return a + b; };
    cout << "add(3,4) = " << add(3, 4) << "\n";

    // Capture by value
    double taxRate = 0.18;
    auto withTax = [taxRate](double price) {  // taxRate copied at lambda creation
        return price * (1.0 + taxRate);
    };
    cout << "Price $100 with 18% tax = $" << withTax(100.0) << "\n";

    // Capture by reference — can modify outer variable
    int callCount = 0;
    auto trackCall = [&callCount](const string& op) {
        callCount++;
        cout << "  [Call #" << callCount << "] " << op << "\n";
    };
    trackCall("connect");
    trackCall("query");
    trackCall("disconnect");
    cout << "Total calls: " << callCount << "\n";

    // Mutable lambda — copy capture but modifies the copy
    int counter = 0;
    auto mutableCounter = [counter]() mutable {
        return ++counter;  // modifies the COPY, not original
    };
    cout << "Mutable: " << mutableCounter() << " " << mutableCounter() << "\n";
    cout << "Original counter unchanged: " << counter << "\n";

    // Generic lambda (C++14) — auto parameters
    auto printPair = [](auto a, auto b) {
        cout << "(" << a << ", " << b << ")\n";
    };
    printPair(1, "hello");
    printPair(3.14, true);

    // Lambda returning lambda (higher-order)
    auto multiplier = [](int factor) {
        return [factor](int x) { return x * factor; };
    };
    auto triple = multiplier(3);
    auto times5 = multiplier(5);
    cout << "triple(7) = " << triple(7) << ", times5(7) = " << times5(7) << "\n";

    // Immediately invoked lambda expression (IILE) — common in Google code
    const int initialized = []() {
        int x = 10;
        x += 5;
        x *= 2;
        return x;
    }();
    cout << "IILE result: " << initialized << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 8 (MEDIUM): std::function — Type-Erased Callable
// ─────────────────────────────────────────────
/*
   std::function<RetType(ParamTypes...)>:
   - Wraps ANY callable: lambda, function pointer, functor, method
   - Allows storing, passing, returning callables uniformly
   - Small overhead vs raw function pointer (type erasure cost)
   - Use when you need runtime polymorphism on callables
*/
using Predicate  = function<bool(int)>;
using Transformer = function<int(int)>;

vector<int> filter(const vector<int>& v, Predicate pred) {
    vector<int> result;
    for (int x : v) if (pred(x)) result.push_back(x);
    return result;
}

vector<int> transformVector(const vector<int>& v, Transformer t) {
    vector<int> result;
    for (int x : v) result.push_back(t(x));
    return result;
}

void printVector(const string& label, const vector<int>& v) {
    cout << label << ": [";
    for (int i = 0; i < (int)v.size(); i++) {
        cout << v[i];
        if (i+1 < (int)v.size()) cout << ", ";
    }
    cout << "]\n";
}

void program8_std_function() {
    cout << "\n=== std::function (Type-Erased Callable) ===\n";

    vector<int> numbers = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    printVector("Original", numbers);

    auto evens  = filter(numbers, [](int x) { return x % 2 == 0; });
    auto odds   = filter(numbers, [](int x) { return x % 2 != 0; });
    auto gt5    = filter(numbers, [](int x) { return x > 5; });
    printVector("Evens > 0", evens);
    printVector("Odds", odds);
    printVector("> 5", gt5);

    auto squared = transformVector(numbers, [](int x) { return x * x; });
    auto doubled = transformVector(numbers, [](int x) { return x * 2; });
    printVector("Squared", squared);
    printVector("Doubled", doubled);

    // Store functions in a map (strategy pattern)
    std::map<string, Transformer> strategies = {
        {"double",  [](int x) { return x * 2; }},
        {"square",  [](int x) { return x * x; }},
        {"negate",  [](int x) { return -x; }},
        {"abs",     [](int x) { return abs(x); }},
    };
    vector<int> input = {-3, -1, 2, -4, 5};
    for (auto& [name, fn] : strategies) {
        auto result = transformVector(input, fn);
        cout << "Strategy '" << name << "': ";
        for (int x : result) cout << x << " ";
        cout << "\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 9 (HARD): Variadic Templates — Generic Sum & Logger
// ─────────────────────────────────────────────
/*
   Variadic templates (C++11) allow functions/classes to accept
   any number and type of arguments, checked at compile time.
   
   Two approaches:
   1. Recursive unpacking (C++11)
   2. Fold expressions (C++17) — much cleaner
*/

// C++17 fold expression: sum of any types
template<typename... Args>
auto sum(Args&&... args) {
    return (... + args);   // left fold: ((a + b) + c) + ...
}

// Type-safe variadic logger (using fold)
template<typename... Args>
void log(const string& level, Args&&... messages) {
    cout << "[" << level << "] ";
    ((cout << messages << " "), ...);   // print each message
    cout << "\n";
}

// Build a vector from any number of arguments
template<typename T, typename... Args>
vector<T> makeVector(T first, Args... rest) {
    vector<T> v = {first, static_cast<T>(rest)...};
    return v;
}

void program9_variadic() {
    cout << "\n=== Variadic Templates ===\n";

    cout << "sum(1,2,3)           = " << sum(1, 2, 3)                << "\n";
    cout << "sum(1.1, 2.2, 3.3)   = " << sum(1.1, 2.2, 3.3)         << "\n";
    cout << "sum(10, 20, 30, 40)  = " << sum(10, 20, 30, 40)         << "\n";

    log("INFO",    "Server started on port", 8080);
    log("WARNING", "Memory usage at", 85, "%");
    log("ERROR",   "Connection failed:", "timeout after 30s");

    auto v = makeVector<int>(1, 2, 3, 4, 5);
    printVector("makeVector", v);
}

// ─────────────────────────────────────────────
//  PROGRAM 10 (HARD): Function Composition & Pipelines
// ─────────────────────────────────────────────
/*
   Functional programming style: compose multiple functions.
   Modern C++20 ranges support this natively, but it's useful
   to understand the building blocks.
*/
template<typename F, typename G>
auto compose(F f, G g) {
    return [f, g](auto x) { return f(g(x)); };
}

// Pipeline: apply a series of transformations
template<typename T>
T pipeline(T value, initializer_list<function<T(T)>> fns) {
    for (auto& fn : fns) value = fn(value);
    return value;
}

void program10_composition() {
    cout << "\n=== Function Composition & Pipelines ===\n";

    auto addOne  = [](double x) { return x + 1; };
    auto double_ = [](double x) { return x * 2; };
    auto square  = [](double x) { return x * x; };

    // compose: double then addOne
    auto doubleAndAdd = compose(addOne, double_);  // addOne(double_(x))
    cout << "doubleAndAdd(5) = " << doubleAndAdd(5) << "\n";  // (5*2)+1 = 11

    // Pipeline: sequential transformations
    double result = pipeline<double>(3.0, {
        [](double x) { return x + 1; },   // 4
        [](double x) { return x * x; },   // 16
        [](double x) { return x / 2; },   // 8
        [](double x) { return x - 0.5; }, // 7.5
    });
    cout << "Pipeline(3): 3→+1→^2→/2→-0.5 = " << result << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 11 (HARD / GOOGLE): Callbacks & Event Handlers
// ─────────────────────────────────────────────
/*
   In Google-style code, callbacks and event systems use:
   - std::function for type-safe storage
   - Lambdas for inline definitions
   - Optional: weak_ptr to avoid dangling callbacks
*/
class EventEmitter {
public:
    using Handler = function<void(const string&)>;

    void on(const string& event, Handler h) {
        handlers_[event].push_back(h);
    }

    void emit(const string& event, const string& data = "") {
        auto it = handlers_.find(event);
        if (it != handlers_.end()) {
            for (auto& h : it->second) h(data);
        }
    }

private:
    std::map<string, vector<Handler>> handlers_;
};

void program11_callbacks() {
    cout << "\n=== Callbacks & Event System ===\n";

    EventEmitter emitter;

    // Register multiple handlers for the same event
    emitter.on("login", [](const string& user) {
        cout << "  [Auth] User logged in: " << user << "\n";
    });
    emitter.on("login", [](const string& user) {
        cout << "  [Audit] Login event recorded for: " << user << "\n";
    });
    emitter.on("logout", [](const string& user) {
        cout << "  [Auth] User logged out: " << user << "\n";
    });
    emitter.on("error", [](const string& msg) {
        cout << "  [Error] " << msg << "\n";
    });

    emitter.emit("login",  "alice@google.com");
    emitter.emit("login",  "bob@google.com");
    emitter.emit("error",  "Database connection timed out");
    emitter.emit("logout", "alice@google.com");
}

// ─────────────────────────────────────────────
//  PROGRAM 12 (GOOGLE LEVEL): Memoize Decorator
// ─────────────────────────────────────────────
/*
   Memoize wraps any pure function and caches results.
   Powerful generic utility used in production code.
*/
#include <unordered_map>

template<typename Ret, typename Arg>
function<Ret(Arg)> memoize(function<Ret(Arg)> f) {
    auto cache = make_shared<unordered_map<Arg, Ret>>();
    return [cache, f](Arg x) -> Ret {
        auto it = cache->find(x);
        if (it != cache->end()) {
            cout << "  [cache hit] " << x << "\n";
            return it->second;
        }
        cout << "  [computing] " << x << "\n";
        return (*cache)[x] = f(x);
    };
}

void program12_memoize() {
    cout << "\n=== Memoize Decorator (Generic) ===\n";

    function<int(int)> expensiveSquare = [](int x) {
        return x * x;
    };
    auto cachedSquare = memoize<int, int>(expensiveSquare);

    for (int x : {5, 3, 5, 7, 3, 5}) {
        cout << "cachedSquare(" << x << ") = " << cachedSquare(x) << "\n";
    }
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: What is the difference between inline and constexpr?
      → inline: hints compiler to expand call site (avoids call overhead).
        constexpr: evaluated at compile-time when arguments are constants.
        constexpr functions are implicitly inline.

  Q2: When would you use std::optional?
      → When a function may or may not return a meaningful value.
        e.g., find(), lookup(), conversion.
        Cleaner than returning a bool + output param or throwing exceptions.

  Q3: What are the capture modes in a lambda?
      → [] = capture nothing, [=] = all by value, [&] = all by reference,
        [x, &y] = x by value, y by ref, [this] = current object.

  Q4: Why should move constructors be noexcept?
      → STL containers (vector, deque) use strong exception guarantee:
        they only move elements if moves are noexcept.
        Otherwise, they copy (slower). Mark all moves noexcept.

  Q5: What is type erasure in std::function?
      → std::function erases the concrete type of the callable,
        allowing any callable with the right signature to be stored.
        Implemented via internal virtual dispatch (small overhead).

  Q6: What is an IILE (Immediately Invoked Lambda Expression)?
      → [](){ ... }(); — lambda defined and called at the same place.
        Used to initialize complex const variables cleanly.
        Common in Google codebase for one-shot initialization logic.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=========================================\n";
    cout << "  TOPIC 8: FUNCTIONS ADVANCED            \n";
    cout << "=========================================\n";

    program1_pass_modes();
    program2_overloading();
    program3_default_args();
    program4_constexpr();
    program5_noexcept_nodiscard();
    program6_multiple_return();
    program7_lambdas();
    program8_std_function();
    program9_variadic();
    program10_composition();
    program11_callbacks();
    program12_memoize();

    return 0;
}
