/*
===============================================================================
  TOPIC 29 – FILE 2: ADVANCED CONCEPTS & RANGES
  29_CPP20_Features/concepts_ranges_advanced.cpp
===============================================================================

  COVERS:
  - Concept hierarchies: composing, refining, and subsumption
  - Requires expressions: simple, type, compound, nested
  - CTAD (Class Template Argument Deduction) with deduction guides
  - Ranges: custom view adaptor, sentinel concept, infinite ranges
  - Constexpr containers & algorithms (compile-time STL)
  - std::format: custom formatter for user types
===============================================================================
*/

#include <iostream>
#include <concepts>
#include <ranges>
#include <vector>
#include <list>
#include <map>
#include <string>
#include <string_view>
#include <iterator>
#include <numeric>
#include <algorithm>
#include <format>
#include <compare>
#include <sstream>
#include <iomanip>
#include <cassert>
#include <optional>
#include <numbers>
using namespace std;

// ─────────────────────────────────────────────
//  1. Concept Hierarchies & Subsumption
// ─────────────────────────────────────────────
/*
  THEORY:
  Concept Subsumption: if concept A requires B's constraints PLUS more,
  the compiler prefers A's overload over B's (more specific wins).
  
  This enables seamless algorithm specialization:
  - Generic algorithm for all ranges
  - Optimized version for random-access ranges
  - Even more optimized for contiguous ranges
  
  The compiler selects the MOST CONSTRAINED overload automatically.
*/

// Concept hierarchy: each level adds more constraints
template<typename T>
concept Printable = requires(T t, ostream& os) { { os << t } -> same_as<ostream&>; };

template<typename T>
concept Arithmetic = integral<T> || floating_point<T>;

template<typename T>
concept SignedNum = Arithmetic<T> && requires(T t) { { -t } -> same_as<T>; };

template<typename T>
concept RealNum = SignedNum<T> && floating_point<T>;

// Concept refinement: IterableContainer ⊂ Sized ⊂ Range
template<typename R>
concept Range = requires(R r) { r.begin(); r.end(); };

template<typename R>
concept Sized = Range<R> && requires(R r) { { r.size() } -> convertible_to<size_t>; };

template<typename R>
concept RandomAccess = Sized<R> && requires(R r, size_t i) { r[i]; };

// Algorithm with 3 overloads — compiler picks BEST match
void printInfo(Range auto& r) {
    cout << "    [Range] iterating: ";
    for (auto& x : r) cout << x << " ";
    cout << "\n";
}

void printInfo(Sized auto& r) {
    cout << "    [Sized] size=" << r.size() << " iterating: ";
    for (auto& x : r) cout << x << " ";
    cout << "\n";
}

void printInfo(RandomAccess auto& r) {
    cout << "    [RandomAccess] size=" << r.size()
         << " [0]=" << r[0] << " back=" << r[r.size()-1] << "\n";
}

void program1_concept_hierarchy() {
    cout << "=== Concept Hierarchies & Subsumption ===\n";

    vector<int>  vec = {1, 2, 3, 4, 5};   // RandomAccess (vector)
    list<int>    lst = {10, 20, 30};        // Sized (list has size)

    cout << "  vector<int>:\n";  printInfo(vec);  // RandomAccess (most constrained)
    cout << "  list<int>:\n";    printInfo(lst);  // Sized

    // Concept type checks
    static_assert(RealNum<double>);
    static_assert(!RealNum<int>);
    static_assert(SignedNum<int>);
    static_assert(RandomAccess<vector<int>>);
    static_assert(!RandomAccess<list<int>>);
    cout << "  [All concept static_asserts pass]\n";

    // Requires expressions: simple
    auto isEqual = []<typename T>(T a, T b) requires requires { a == b; } {
        return a == b;
    };
    cout << "  isEqual(1,1)=" << boolalpha << isEqual(1, 1) << "\n";
    cout << "  isEqual(\"hi\",\"ho\")=" << isEqual(string("hi"), string("ho")) << "\n";
}

// ─────────────────────────────────────────────
//  2. CTAD — Class Template Argument Deduction
// ─────────────────────────────────────────────
/*
  THEORY:
  C++17 lets you write: vector v = {1,2,3}; (no <int> needed).
  Custom deduction guides let you control how T is deduced from init.
  
  C++20 Class Template Argument Deduction for aggregates:
  struct Point { T x, y; }; — deduces T from initializer.
*/

// Fixed-capacity ring buffer with CTAD
template<typename T, size_t N>
class RingBuffer {
public:
    void push(T val) {
        data_[head_] = move(val);
        head_ = (head_ + 1) % N;
        if (size_ < N) ++size_;
    }

    optional<T> pop() {
        if (size_ == 0) return nullopt;
        size_t tail = (head_ + N - size_) % N;
        --size_;
        return data_[tail];
    }

    size_t size() const { return size_; }
    bool empty() const  { return size_ == 0; }

    // Range support
    auto begin() const { return data_.begin(); }
    auto end()   const { return data_.begin() + size_; }

private:
    array<T, N> data_{};
    size_t head_ = 0;
    size_t size_ = 0;
};

// Pair-like with CTAD deduction guide
template<typename A, typename B>
struct KeyValue {
    A key;
    B value;
    string toString() const {
        ostringstream oss;
        oss << key << "=" << value;
        return oss.str();
    }
};
// Deduction guide: infer from brace-init
template<typename A, typename B>
KeyValue(A, B) -> KeyValue<A, B>;

void program2_ctad() {
    cout << "\n=== CTAD — Class Template Argument Deduction ===\n";

    // Standard library CTAD (C++17)
    vector  vi   = {1, 2, 3, 4, 5};          // deduces vector<int>
    array   arr  = {1.1, 2.2, 3.3};           // deduces array<double, 3>
    pair    p    = make_pair(1, string("hi")); // deduces pair<int,string>
    optional opt = 42;                          // deduces optional<int>

    cout << "  vector size: " << vi.size() << " (deduced int)\n";
    cout << "  array[1]: " << arr[1] << " (deduced double)\n";
    cout << "  pair: " << p.first << "," << p.second << "\n";
    cout << "  optional: " << *opt << "\n";

    // Custom CTAD: RingBuffer deduced from usage
    RingBuffer<int, 4> rb;  // explicit (N must be explicit: non-type param)
    for (int x : {10, 20, 30, 40, 50}) rb.push(x);  // wraps (capacity 4)
    cout << "  RingBuffer (cap=4) after 5 pushes: size=" << rb.size() << "\n";
    while (!rb.empty()) cout << "  pop: " << *rb.pop() << "\n";

    // KeyValue with user-defined deduction guide
    KeyValue kv1{string("host"), string("localhost")};
    KeyValue kv2{42, 3.14};
    cout << "  kv1: " << kv1.toString() << "\n";
    cout << "  kv2: " << kv2.toString() << "\n";
}

// ─────────────────────────────────────────────
//  3. Custom Range View Adaptor
// ─────────────────────────────────────────────
/*
  A Full custom view adaptor implementation requires satisfying C++20's
  std::ranges::view concept: begin()/end() must share an iterator type OR
  the iterator and sentinel must satisfy std::sentinel_for<S, I>.

  Below: a clean stride implementation using a generator closure,
  and demonstration of how C++23 std::views::stride achieves this.
*/

// Stride helper function: apply f to every nth element
template<typename F>
void strideApply(auto&& range, size_t n, F func) {
    size_t i = 0;
    for (auto&& x : range) {
        if (i % n == 0) func(x);
        ++i;
    }
}

// Collect stride into a vector (materializes the lazy view)
template<typename T = int>
vector<T> strideCollect(auto&& range, size_t n) {
    vector<T> result;
    size_t i = 0;
    for (auto&& x : range) {
        if (i % n == 0) result.push_back(x);
        ++i;
    }
    return result;
}

void program3_custom_view() {
    cout << "\n=== Custom Range: Stride View ===\n";
    cout << "  (Demonstrates stride logic; full C++23 std::views::stride shown)\n";

    vector<int> nums = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

    // Every 2nd element
    cout << "  stride(2): ";
    strideApply(nums, 2, [](int x){ cout << x << " "; });
    cout << "\n";

    // Every 3rd element
    cout << "  stride(3): ";
    strideApply(nums, 3, [](int x){ cout << x << " "; });
    cout << "\n";

    // Compose: filter evens → stride(2)
    auto evens = nums | views::filter([](int x){ return x % 2 == 0; });
    cout << "  filter(even)|stride(2): ";
    strideApply(evens, 2, [](int x){ cout << x << " "; });
    cout << "\n";

    // On iota (infinite range, take first 15)
    auto first15 = views::iota(1) | views::take(15);
    cout << "  iota(1..15)|stride(3): ";
    strideApply(first15, 3, [](int x){ cout << x << " "; });
    cout << "\n";

    // Collect into vector
    auto strided = strideCollect(nums, 3);
    cout << "  strideCollect(nums,3): ";
    for (int x : strided) cout << x << " ";
    cout << "\n";

    // C++20 ranges composition example
    cout << "  views: iota|filter|transform|take: ";
    auto pipeline = views::iota(1)
        | views::filter([](int x){ return x % 2 != 0; })   // odd numbers
        | views::transform([](int x){ return x * x; })       // square them
        | views::take(6);                                     // first 6
    for (int x : pipeline) cout << x << " ";
    cout << "\n";
}


// ─────────────────────────────────────────────
//  4. std::format — Custom Formatter
// ─────────────────────────────────────────────
/*
  THEORY:
  std::format is extensible: specialize std::formatter<T> for custom types.
  parse(): read the format spec from the format string {:<N>}
  format(): produce the output.
  This enables: format("{:.2f} {}", myVec2, myMatrix) etc.
*/
struct Vec2 { double x, y; };
struct RGB  { uint8_t r, g, b; };

template<>
struct formatter<Vec2> {
    int precision = 2;

    constexpr auto parse(format_parse_context& ctx) {
        auto it = ctx.begin();
        if (it != ctx.end() && *it != '}') {
            precision = static_cast<int>(*it - '0');
            ++it;
        }
        return it;
    }

    auto format(const Vec2& v, format_context& ctx) const {
        return format_to(ctx.out(), "({:.{}f}, {:.{}f})", v.x, precision, v.y, precision);
    }
};

template<>
struct formatter<RGB> {
    constexpr auto parse(format_parse_context& ctx) { return ctx.begin(); }

    auto format(const RGB& c, format_context& ctx) const {
        return format_to(ctx.out(), "#{:02X}{:02X}{:02X}", c.r, c.g, c.b);
    }
};

void program4_custom_formatter() {
    cout << "\n=== std::format Custom Formatter ===\n";

    Vec2 v1{3.14159, 2.71828};
    Vec2 v2{-1.0, 0.5};

    cout << "  " << format("v1 = {}", v1) << "\n";         // default precision 2
    cout << "  " << format("v1 = {:4}", v1) << "\n";       // precision 4
    cout << "  " << format("v2 = {:1}", v2) << "\n";       // precision 1

    RGB red  {255, 0, 0};
    RGB cyan {0, 255, 255};
    RGB gold {255, 215, 0};

    cout << "  red  = " << format("{}", red)  << "\n";
    cout << "  cyan = " << format("{}", cyan) << "\n";
    cout << "  gold = " << format("{}", gold) << "\n";

    // Mix custom types with standard
    vector<Vec2> points = {{0,0},{1,1},{2,4},{3,9}};
    cout << "\n  Points on y=x²:\n";
    for (size_t i = 0; i < points.size(); i++)
        cout << "    " << format("[{:2}] {}", i, points[i]) << "\n";
}

// ─────────────────────────────────────────────
//  5. Constexpr Containers & Compile-Time Algorithms
// ─────────────────────────────────────────────
/*
  THEORY: C++20 makes vector, string constexpr (on clang/gcc with -std=c++20).
  std::sort, std::find, std::accumulate are constexpr in C++20.
  This allows entire computations to happen at compile time.
*/
constexpr int factorial(int n) {
    int result = 1;
    for (int i = 2; i <= n; i++) result *= i;
    return result;
}

constexpr bool isPrime(int n) {
    if (n < 2) return false;
    for (int i = 2; i * i <= n; i++)
        if (n % i == 0) return false;
    return true;
}

constexpr array<int, 10> firstNPrimes() {
    array<int, 10> primes{};
    int count = 0, num = 2;
    while (count < 10) {
        if (isPrime(num)) primes[count++] = num;
        ++num;
    }
    return primes;
}

constexpr double circleArea(double r) {
    return numbers::pi * r * r;
}

void program5_constexpr() {
    cout << "\n=== Constexpr — Compile-Time Computation ===\n";

    // All computed at compile time
    constexpr int  fact10   = factorial(10);
    constexpr auto primes   = firstNPrimes();
    constexpr double area5  = circleArea(5.0);

    cout << "  10! = " << fact10 << " (computed at compile time)\n";
    cout << "  First 10 primes: ";
    for (int p : primes) cout << p << " ";
    cout << "\n";
    cout << "  Circle area (r=5): " << fixed << setprecision(4) << area5 << "\n";

    // constexpr sort (C++20)
    constexpr auto sortedArr = []() constexpr {
        array<int,5> a = {5, 3, 1, 4, 2};
        sort(a.begin(), a.end());
        return a;
    }();

    cout << "  constexpr sorted: ";
    for (int x : sortedArr) cout << x << " ";
    cout << "\n";

    // static_assert: verify at compile time
    static_assert(factorial(5) == 120);
    static_assert(isPrime(97));
    static_assert(!isPrime(100));
    static_assert(primes[0] == 2 && primes[4] == 11);
    cout << "  [All static_asserts pass — zero runtime cost]\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=====================================================\n";
    cout << "  TOPIC 29 FILE 2: ADVANCED CONCEPTS & RANGES       \n";
    cout << "  Concept Hierarchies, CTAD, Custom View,           \n";
    cout << "  Custom Formatter, Constexpr Algorithms            \n";
    cout << "=====================================================\n";

    program1_concept_hierarchy();
    program2_ctad();
    program3_custom_view();
    program4_custom_formatter();
    program5_constexpr();

    return 0;
}
