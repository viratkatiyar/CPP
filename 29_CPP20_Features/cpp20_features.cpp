/*
===============================================================================
  TOPIC 29: C++20 FEATURES
  Folder: 29_CPP20_Features/
===============================================================================

  THEORY:
  ─────────────────────────────────────────────────────────────────
  C++20 is the largest update since C++11. Key features:

  CONCEPTS:
  Named constraints on template parameters. Replace SFINAE.
  concept C = requires(T t) { expression; };
  template<C T> void f(T x);   // constrained template
  template<typename T> requires C<T> void f(T x);  // requires clause
  Compiler shows meaningful error messages when constraint violated.

  RANGES:
  std::ranges::sort(v);         — no .begin()/.end() needed
  std::views::filter/transform  — lazy pipeline composition
  Pipe operator: v | views::filter(pred) | views::transform(f)
  std::ranges::to<container>    — materialize range (C++23, workaround shown)

  COROUTINES (C++20):
  Functions that can suspend and resume.
  co_return, co_yield, co_await keywords.
  Require a promise_type — complex setup, usually use a library.
  std::generator (C++23) — simplifies generators.

  STD::FORMAT (C++20):
  std::format("Hello, {}! Age: {}", name, age)
  → Python-style format strings. Type-safe at compile time.
  Replaces printf (unsafe) + ostringstream (verbose).
  std::format_to, std::format_to_n, std::vformat

  STD::SPAN (C++20):
  Non-owning view over contiguous data (array, vector, etc.).
  span<T>         — dynamic extent
  span<T, N>      — fixed extent (compile-time size)

  THREE-WAY COMPARISON (SPACESHIP OPERATOR <=>):
  auto result = a <=> b;
  Returns: strong_ordering, weak_ordering, partial_ordering
  = default auto-generates all 6 comparison operators.
  <compare> header.

  OTHER C++20 FEATURES:
  - std::numbers::pi, e, sqrt2 (math constants)
  - Designated initializers: Point p = {.x=1, .y=2};
  - Template lambda: []<typename T>(T x) {}
  - consteval: always evaluated at compile time
  - constinit: variable must be compile-time initialized
  - std::jthread: joining thread (RAII, auto-joins in destructor)

===============================================================================
*/

#include <iostream>
#include <concepts>
#include <ranges>
#include <span>
#include <format>
#include <compare>
#include <vector>
#include <list>
#include <map>
#include <string>
#include <string_view>
#include <algorithm>
#include <numeric>
#include <numbers>
#include <thread>
#include <functional>
#include <type_traits>
#include <cassert>
using namespace std;

// ─────────────────────────────────────────────
//  PROGRAM 1: Concepts — Defining & Using Constraints
// ─────────────────────────────────────────────

// Concept: type must support + and must be numeric
template<typename T>
concept Addable = requires(T a, T b) {
    { a + b } -> convertible_to<T>;
};

// Concept: type must have .size() returning integral
template<typename T>
concept Sized = requires(T t) {
    { t.size() } -> convertible_to<size_t>;
};

// Compose concepts with &&, ||
template<typename T>
concept Number = integral<T> || floating_point<T>;

// Concept with multiple requirements
template<typename T>
concept Printable = requires(T t, ostream& os) {
    { os << t } -> same_as<ostream&>;
};

template<typename T>
concept Container = requires(T c) {
    { c.begin() }  -> input_or_output_iterator;
    { c.end() }    -> input_or_output_iterator;
    { c.size() }   -> convertible_to<size_t>;
    typename T::value_type;
};

// Functions constrained by concepts
template<Addable T>
T sum(T a, T b) { return a + b; }

template<Number T>
T square(T x) { return x * x; }

// Abbreviate: 'auto' with concept constraint (C++20 shorthand)
auto printAll(Container auto& c) {
    cout << "  [";
    bool first = true;
    for (auto& x : c) {
        if (!first) cout << ", ";
        cout << x;
        first = false;
    }
    cout << "]\n";
}

// Concept-constrained class template
template<Number T>
class NumericRange {
public:
    NumericRange(T lo, T hi) : lo_(lo), hi_(hi) {}
    bool contains(T x) const { return x >= lo_ && x <= hi_; }
    T span() const { return hi_ - lo_; }
private:
    T lo_, hi_;
};

void program1_concepts() {
    cout << "=== Concepts ===\n";

    cout << "  sum(3, 4) = " << sum(3, 4) << "\n";
    cout << "  sum(1.5, 2.5) = " << sum(1.5, 2.5) << "\n";
    // sum(string("a"), string("b")); // OK: string has operator+
    // sum(vector<int>{}, vector<int>{}); // Error: no operator+

    cout << "  square(5) = " << square(5) << "\n";
    cout << "  square(3.14) = " << square(3.14) << "\n";

    vector<int> vi = {1, 2, 3, 4, 5};
    list<string> ls = {"a", "b", "c"};
    cout << "  printAll(vector): "; printAll(vi);
    cout << "  printAll(list):   "; printAll(ls);

    NumericRange<int>    ir(1, 10);
    NumericRange<double> dr(0.0, 1.0);
    cout << "  ir.contains(5)=  " << boolalpha << ir.contains(5) << " span=" << ir.span() << "\n";
    cout << "  dr.contains(0.5)=" << dr.contains(0.5) << " span=" << dr.span() << "\n";

    // Concept checks at compile time with static_assert
    static_assert(Number<int>);
    static_assert(Number<double>);
    static_assert(!Number<string>);
    static_assert(Container<vector<int>>);
    cout << "  [Concept static_asserts all pass]\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 2: Ranges — Lazy Pipelines
// ─────────────────────────────────────────────
void program2_ranges() {
    cout << "\n=== std::ranges & views ===\n";

    vector<int> nums = {5, 1, 8, 3, 9, 2, 7, 4, 6, 10};

    // ranges::sort — no begin/end needed
    vector<int> sorted = nums;
    ranges::sort(sorted);
    cout << "  sort: ";
    for (int x : sorted) cout << x << " ";
    cout << "\n";

    // ranges::find, ranges::count
    auto it = ranges::find(nums, 7);
    cout << "  find(7): " << (it != nums.end() ? "found" : "not found") << "\n";
    cout << "  count_if(>5): " << ranges::count_if(nums, [](int x){return x>5;}) << "\n";

    // views::filter — lazy, no allocation
    auto evens = nums | views::filter([](int x){ return x % 2 == 0; });
    cout << "  views::filter(even): ";
    for (int x : evens) cout << x << " ";
    cout << "\n";

    // views::transform — lazy map
    auto doubled = nums | views::transform([](int x){ return x * 2; });
    cout << "  views::transform(*2): ";
    for (int x : doubled) cout << x << " ";
    cout << "\n";

    // views::take / views::drop
    auto first5 = sorted | views::take(5);
    cout << "  views::take(5): ";
    for (int x : first5) cout << x << " ";
    cout << "\n";

    // Pipeline: filter → transform → take
    auto pipeline = nums
        | views::filter([](int x){ return x % 2 == 0; })   // even
        | views::transform([](int x){ return x * x; })      // squared
        | views::take(3);                                    // first 3
    cout << "  filter(even)|transform(sq)|take(3): ";
    for (int x : pipeline) cout << x << " ";
    cout << "\n";

    // ranges::iota_view
    cout << "  iota(1,6): ";
    for (int x : views::iota(1, 6)) cout << x << " ";
    cout << "\n";

    // ranges::reverse_view
    cout << "  reverse: ";
    for (int x : sorted | views::reverse) cout << x << " ";
    cout << "\n";

    // Materialize: copy to vector
    vector<int> evenVec;
    ranges::copy(nums | views::filter([](int x){ return x%2==0; }),
                 back_inserter(evenVec));
    cout << "  evens materialized: ";
    for (int x : evenVec) cout << x << " ";
    cout << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 3: std::format
// ─────────────────────────────────────────────
void program3_format() {
    cout << "\n=== std::format ===\n";

    // Basic formatting
    string s = format("Hello, {}! You are {} years old.", "Alice", 30);
    cout << "  " << s << "\n";

    // Number formatting
    double pi = numbers::pi;
    cout << "  " << format("pi = {:.5f}", pi) << "\n";
    cout << "  " << format("pi = {:.2e}", pi) << "\n";
    cout << "  " << format("255 hex = {:#x}", 255) << "\n";
    cout << "  " << format("255 bin = {:b}", 255) << "\n";

    // Width & alignment
    cout << "  " << format("{:<15} {:>10}", "left", "right") << "\n";
    cout << "  " << format("{:^15}", "centered") << "\n";
    cout << "  " << format("{:*^15}", "fill") << "\n";

    // Named arguments (positional)
    cout << "  " << format("{0} {1} {0}", "echo", "and") << "\n";

    // Table output
    struct Product { string name; int qty; double price; };
    vector<Product> products = {
        {"Laptop", 10, 1299.99},
        {"Mouse", 100, 29.99},
        {"Monitor", 25, 499.99},
    };
    cout << "\n  " << format("{:<15}{:>6}{:>10}", "Product", "Qty", "Price") << "\n";
    cout << "  " << string(31, '-') << "\n";
    for (auto& p : products)
        cout << "  " << format("{:<15}{:>6}{:>10.2f}", p.name, p.qty, p.price) << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 4: std::span
// ─────────────────────────────────────────────

// Before C++20: overloaded for every container type
void processArrayOld(const int* arr, size_t n) {
    cout << "  old: ";
    for (size_t i = 0; i < n; i++) cout << arr[i] << " ";
    cout << "\n";
}

// With span: unified, safe, zero-overhead
void processArrayNew(span<const int> s) {
    cout << "  span: size=" << s.size() << " data=[";
    for (size_t i = 0; i < s.size(); i++) {
        if (i) cout << ",";
        cout << s[i];
    }
    cout << "]\n";
}

void sumSubspan(span<const int> s, size_t start, size_t len) {
    auto sub = s.subspan(start, len);
    int total = 0;
    for (int x : sub) total += x;
    cout << "  subspan(" << start << "," << len << ") sum=" << total << "\n";
}

void program4_span() {
    cout << "\n=== std::span ===\n";

    int arr[] = {1, 2, 3, 4, 5};
    vector<int> vec = {10, 20, 30, 40, 50};

    // span from array
    processArrayNew(arr);
    // span from vector
    processArrayNew(vec);
    // span from partial vector
    processArrayNew(span{vec}.subspan(1, 3));

    // Fixed-extent span
    span<int, 5> fixed(arr);
    cout << "  fixed span size (compile-time): " << fixed.size() << "\n";

    // Subspan
    sumSubspan(vec, 1, 3);

    // span as output param (modify in-place)
    auto fill = [](span<int> s, int val) {
        for (auto& x : s) x = val;
    };
    fill(vec, 99);
    cout << "  after fill(99): ";
    for (int x : vec) cout << x << " ";
    cout << "\n";

    // span<const int>: read-only view
    span<const int> roView(arr);
    // roView[0] = 999;  // Compile error: read-only
    cout << "  read-only span[0]=" << roView[0] << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 5: Spaceship Operator <=> & Comparison
// ─────────────────────────────────────────────
struct Version {
    int major, minor, patch;

    // Default: generates ==, !=, <, <=, >, >= 
    auto operator<=>(const Version&) const = default;

    string str() const {
        return to_string(major) + "." + to_string(minor) + "." + to_string(patch);
    }
};

struct WeightedPoint {
    int x, y;
    double weight;  // weight influences ordering but not equality

    // Custom <=> (strong ordering on x,y; ignore weight for ordering)
    strong_ordering operator<=>(const WeightedPoint& o) const {
        if (auto cmp = x <=> o.x; cmp != 0) return cmp;
        return y <=> o.y;
    }

    bool operator==(const WeightedPoint& o) const {
        return x == o.x && y == o.y;  // weight doesn't affect equality
    }
};

void program5_spaceship() {
    cout << "\n=== Spaceship Operator <=> ===\n";

    Version v1{1,2,3}, v2{1,3,0}, v3{1,2,3};
    cout << "  v1=" << v1.str() << " v2=" << v2.str() << " v3=" << v3.str() << "\n";
    cout << "  v1 < v2: "  << boolalpha << (v1 < v2)  << "\n";
    cout << "  v1 == v3: " << (v1 == v3) << "\n";
    cout << "  v2 > v1: "  << (v2 > v1) << "\n";

    // Sort versions
    vector<Version> vers = {{2,0,0},{1,0,0},{1,5,3},{1,5,1},{2,1,0}};
    ranges::sort(vers);
    cout << "  sorted: ";
    for (auto& v : vers) cout << v.str() << " ";
    cout << "\n";

    // strong_ordering values
    auto r = 3 <=> 5;
    cout << "  3<=>5: " << (r < 0 ? "less" : r > 0 ? "greater" : "equal") << "\n";
    cout << "  5<=>3: ";
    auto r2 = 5 <=> 3;
    cout << (r2 < 0 ? "less" : r2 > 0 ? "greater" : "equal") << "\n";

    WeightedPoint wp1{1,2,1.0}, wp2{1,2,2.0}, wp3{2,3,0.5};
    cout << "  wp1==wp2 (same xy): " << (wp1 == wp2) << "\n";
    cout << "  wp1<=>wp2 (weight): " << (wp1 <=> wp2 < 0 ? "less" : "geq") << "\n";
    cout << "  wp1<wp3: " << (wp1 < wp3) << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 6: Other C++20 Features
// ─────────────────────────────────────────────

// consteval: MUST be evaluated at compile time (unlike constexpr)
consteval int compileTimeSquare(int x) { return x * x; }

// constinit: initialized at compile time, not constexpr (can be modified)
constinit int gInitAtCompileTime = 100;

// Designated initializers
struct ServerConfig {
    string host = "localhost";
    int    port = 8080;
    bool   tls  = false;
    int    timeout = 30;
};

// Template lambda (C++20) — named myId to avoid clash with std::identity
auto myId = []<typename T>(T x) -> T { return x; };

// Abbreviated function template (using auto + concept)
auto multiply(Number auto a, Number auto b) { return a * b; }

void program6_other_cpp20() {
    cout << "\n=== Other C++20 Features ===\n";

    // consteval
    constexpr int sq = compileTimeSquare(7);  // computed at compile time
    cout << "  consteval square(7) = " << sq << "\n";
    // int n = 5; compileTimeSquare(n); // Error: not constexpr

    // constinit
    cout << "  constinit global: " << gInitAtCompileTime << "\n";
    gInitAtCompileTime = 200;  // can modify
    cout << "  after modify: " << gInitAtCompileTime << "\n";

    // Math constants (std::numbers)
    cout << "  std::numbers::pi    = " << numbers::pi    << "\n";
    cout << "  std::numbers::e     = " << numbers::e     << "\n";
    cout << "  std::numbers::sqrt2 = " << numbers::sqrt2 << "\n";
    cout << "  std::numbers::log2e = " << numbers::log2e << "\n";

    // Designated initializers
    ServerConfig cfg = {.host = "prod.server.com", .port = 443, .tls = true};
    cout << "  cfg: " << cfg.host << ":" << cfg.port
         << " tls=" << boolalpha << cfg.tls
         << " timeout=" << cfg.timeout << "\n";  // default: 30

    // Template lambda
    cout << "  myId(42) = " << myId(42) << "\n";
    cout << "  myId(3.14) = " << myId(3.14) << "\n";
    cout << "  myId(\"hi\") = " << myId(string_view("hi")) << "\n";

    // Abbreviated function template
    cout << "  multiply(3, 4) = " << multiply(3, 4) << "\n";
    cout << "  multiply(2.5, 4) = " << multiply(2.5, 4) << "\n";

    // std::jthread (auto-joining thread — RAII)
    {
        jthread jt([](stop_token st){
            int count = 0;
            while (!st.stop_requested() && count < 3) {
                cout << "  [jthread] tick " << ++count << "\n";
                this_thread::sleep_for(10ms);
            }
        });
        this_thread::sleep_for(25ms);
        // jt goes out of scope: requests stop + joins automatically
    }
    cout << "  [jthread auto-joined]\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 7 (GOOGLE LEVEL): Full Pipeline with Concepts + Ranges + Format
// ─────────────────────────────────────────────
template<typename T>
concept Employee = requires(T e) {
    { e.name }       -> convertible_to<string>;
    { e.department } -> convertible_to<string>;
    { e.salary }     -> convertible_to<double>;
    { e.years }      -> convertible_to<int>;
};

struct Staff {
    string name, department;
    double salary;
    int    years;
};

void program7_pipeline() {
    cout << "\n=== Full Pipeline: Concepts + Ranges + Format ===\n";

    static_assert(Employee<Staff>);  // verify concept at compile time

    vector<Staff> team = {
        {"Alice",   "Engineering", 120000, 5},
        {"Bob",     "Marketing",    75000, 2},
        {"Carol",   "Engineering",  95000, 3},
        {"David",   "HR",           68000, 7},
        {"Eve",     "Engineering", 140000, 8},
        {"Frank",   "Marketing",    80000, 1},
        {"Grace",   "Engineering", 110000, 4},
    };

    // Pipeline: filter senior engineers → sort by salary → take top 3
    auto topEngineers = team
        | views::filter([](const Staff& s){
              return s.department == "Engineering" && s.years >= 4;
          })
        | views::transform([](const Staff& s) -> pair<string,double> {
              return {s.name, s.salary};
          });

    // Materialize
    vector<pair<string,double>> results;
    ranges::copy(topEngineers, back_inserter(results));
    ranges::sort(results, [](auto& a, auto& b){ return a.second > b.second; });

    cout << "  Top Senior Engineers (Engineering, 4+ years) by salary:\n";
    cout << "  " << string(35, '-') << "\n";
    int rank = 1;
    for (auto& [name, sal] : results | views::take(3))
        cout << "  " << format("#{:<2} {:<12} ${:.0f}", rank++, name, sal) << "\n";

    // Department salary stats using ranges
    cout << "\n  Department summary:\n";
    map<string, vector<double>> deptSalaries;
    for (auto& s : team) deptSalaries[s.department].push_back(s.salary);

    for (auto& [dept, salaries] : deptSalaries) {
        double avg = accumulate(salaries.begin(), salaries.end(), 0.0) / salaries.size();
        double mx  = *ranges::max_element(salaries);
        cout << "  " << format("{:<14} avg=${:>8.0f} max=${:>8.0f} n={}",
                               dept, avg, mx, salaries.size()) << "\n";
    }
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: What are C++20 Concepts and why are they better than SFINAE?
      → Concepts: named, reusable, readable constraints on template params.
        SFINAE: cryptic enable_if chains, terrible error messages.
        Concepts: error message says "T does not satisfy Addable"
                  instead of pages of template substitution failures.

  Q2: What is a range vs a view?
      → Range: anything with begin() and end() (container, string, etc.)
        View: lazy range adaptor (doesn't own elements, O(1) construction).
        views::filter, views::transform return views — no computation until iterated.

  Q3: What is std::span and how is it different from string_view?
      → span<T>: non-owning view over contiguous T elements (any type).
        string_view: non-owning view specifically over char data.
        Both are zero-cost abstractions — no copy, no allocation.
        span can be writable (span<T>) or read-only (span<const T>).

  Q4: What is the spaceship operator <=>?
      → Returns a comparison category (strong/weak/partial_ordering).
        = default generates all 6 operators correctly.
        For custom types: implement <=> once instead of 6 separate operators.
        strong_ordering: equal means identical. weak_ordering: may differ.

  Q5: Difference between constexpr, consteval, constinit?
      → constexpr: CAN be evaluated at compile time OR runtime.
        consteval: MUST be evaluated at compile time (immediate function).
        constinit: variable MUST be initialized at compile time (static init).
                   But is NOT const — can be modified at runtime.
                   Prevents "static initialization order fiasco".
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=========================================\n";
    cout << "  TOPIC 29: C++20 FEATURES               \n";
    cout << "  concepts, ranges, format, span, <=>    \n";
    cout << "=========================================\n";

    program1_concepts();
    program2_ranges();
    program3_format();
    program4_span();
    program5_spaceship();
    program6_other_cpp20();
    program7_pipeline();

    return 0;
}
