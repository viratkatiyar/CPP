/*
===============================================================================
  TOPIC 24: STL — ITERATORS, FUNCTORS & LAMBDAS
  Folder: 24_STL_Iterators_Lambdas/
===============================================================================

  THEORY:
  ─────────────────────────────────────────────────────────────────
  ITERATORS bridge algorithms and containers. They provide
  a uniform way to traverse/access elements regardless of container type.

  ITERATOR CATEGORIES (hierarchy, each includes all below):
  ┌──────────────────────────┬──────────────────────────────────────────┐
  │ Random Access            │ +, -, +=, <, >, [] — vector, array, deque│
  ├──────────────────────────┼──────────────────────────────────────────┤
  │ Bidirectional            │ ++, -- — list, map, set                  │
  ├──────────────────────────┼──────────────────────────────────────────┤
  │ Forward                  │ ++ only — forward_list, unordered_*       │
  ├──────────────────────────┼──────────────────────────────────────────┤
  │ Input                    │ Read, single pass — istream_iterator      │
  ├──────────────────────────┼──────────────────────────────────────────┤
  │ Output                   │ Write, single pass — ostream_iterator     │
  └──────────────────────────┴──────────────────────────────────────────┘

  KEY ITERATOR FUNCTIONS:
  begin()/end()       — range [begin, end)
  cbegin()/cend()     — const iterators (read-only)
  rbegin()/rend()     — reverse iterators
  crbegin()/crend()   — const reverse iterators
  advance(it, n)      — move iterator by n steps (O(N) for non-random)
  distance(it1, it2)  — count steps (O(N) for non-random)
  next(it, n=1)       — iterator n steps ahead (returns new iterator)
  prev(it, n=1)       — iterator n steps behind

  SPECIAL ITERATOR ADAPTORS:
  back_inserter(c)    — output iterator: calls push_back
  front_inserter(c)   — output iterator: calls push_front
  inserter(c, pos)    — output iterator: calls insert at pos
  istream_iterator<T> — read T from stream
  ostream_iterator<T> — write T to stream

  FUNCTORS (Function Objects):
  A class with operator() overloaded. Can hold state (unlike function pointers).
  STL provides: less<T>, greater<T>, plus<T>, multiplies<T>, etc.
  
  LAMBDAS (C++11):
  [capture](params) -> return_type { body }
  
  Capture modes:
  []     — capture nothing
  [=]    — capture all by VALUE (copy)
  [&]    — capture all by REFERENCE
  [x]    — capture x by value
  [&x]   — capture x by reference
  [this] — capture 'this' pointer
  [=, &x]— capture all by value except x by reference

  LAMBDAS IN C++14/17:
  [](auto x) { ... }    — C++14: generic lambda (template param)
  [](auto&& x) { ... }  — C++14: perfect forwarding lambda
  [*this] { ... }       — C++17: capture this by copy
  constexpr lambda      — C++17: can be evaluated at compile time

  STD::FUNCTION<Ret(Args...)>:
  Type-erased callable: stores any callable (function, lambda, functor, std::bind)
  Small overhead (~24 bytes on stack + possible heap). Prefer templates for hot paths.

===============================================================================
*/

#include <iostream>
#include <vector>
#include <list>
#include <algorithm>
#include <numeric>
#include <functional>
#include <iterator>
#include <sstream>
#include <string>
#include <memory>
using namespace std;

// ─────────────────────────────────────────────
//  PROGRAM 1 (BASIC): Iterator Traversal Techniques
// ─────────────────────────────────────────────
void program1_iterator_basics() {
    cout << "=== Iterator Basics ===\n";

    vector<int> v = {10, 20, 30, 40, 50};

    // Forward iteration (explicit iterator)
    cout << "  Forward (iterator): ";
    for (auto it = v.begin(); it != v.end(); ++it) cout << *it << " ";
    cout << "\n";

    // Reverse iteration
    cout << "  Reverse (riterator): ";
    for (auto it = v.rbegin(); it != v.rend(); ++it) cout << *it << " ";
    cout << "\n";

    // Const iterator (read-only)
    cout << "  Const (citerator): ";
    for (auto it = v.cbegin(); it != v.cend(); ++it) cout << *it << " ";
    cout << "\n";

    // advance, next, prev, distance
    auto it = v.begin();
    advance(it, 2);          // jump forward 2
    cout << "  After advance(2): *it=" << *it << "\n";

    auto it2 = next(it, 1);  // one ahead (does not modify it)
    cout << "  next(it,1): " << *it2 << " (it still=" << *it << ")\n";

    auto it3 = prev(it, 1);  // one behind
    cout << "  prev(it,1): " << *it3 << "\n";

    cout << "  distance(begin, it=" << *it << "): " << distance(v.begin(), it) << "\n";

    // Modify via iterator
    *it = 99;
    cout << "  After *it=99: ";
    for (int x : v) cout << x << " ";
    cout << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 2 (MEDIUM): Iterator Adaptors
// ─────────────────────────────────────────────
void program2_iterator_adaptors() {
    cout << "\n=== Iterator Adaptors ===\n";

    vector<int> src = {1, 2, 3, 4, 5};
    vector<int> dst1, dst2;
    list<int>   lst;

    // back_inserter: calls push_back
    copy(src.begin(), src.end(), back_inserter(dst1));
    cout << "  back_inserter copy: ";
    for (int x : dst1) cout << x << " ";
    cout << "\n";

    // front_inserter: calls push_front (reverses order!)
    copy(src.begin(), src.end(), front_inserter(lst));
    cout << "  front_inserter (reversed): ";
    for (int x : lst) cout << x << " ";
    cout << "\n";

    // inserter: insert at specific position
    dst2 = {10, 20, 30};
    auto pos = dst2.begin();
    advance(pos, 1);  // position at index 1
    copy(src.begin(), src.end(), inserter(dst2, pos));
    cout << "  inserter at [1]: ";
    for (int x : dst2) cout << x << " ";
    cout << "\n";

    // ostream_iterator: write to stream
    cout << "  ostream_iterator: ";
    copy(src.begin(), src.end(), ostream_iterator<int>(cout, "-"));
    cout << "\n";

    // istream_iterator: read from string stream
    istringstream iss("10 20 30 40 50");
    vector<int> parsed{
        istream_iterator<int>(iss),
        istream_iterator<int>()  // end sentinel
    };
    cout << "  istream_iterator parsed: ";
    for (int x : parsed) cout << x << " ";
    cout << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 3 (BASIC): Lambdas — All Capture Modes
// ─────────────────────────────────────────────
void program3_lambda_captures() {
    cout << "\n=== Lambda Captures ===\n";

    int x = 10, y = 20;

    // Capture nothing
    auto add = [](int a, int b) { return a + b; };
    cout << "  [no capture] add(3,4) = " << add(3, 4) << "\n";

    // Capture by value
    auto byValue = [x, y]() { return x + y; };
    x = 100;  // changing x doesn't affect lambda's copy
    cout << "  [by value] x+y = " << byValue() << " (x was 10 when captured)\n";

    // Capture by reference
    int counter = 0;
    auto byRef = [&counter]() { ++counter; };
    byRef(); byRef(); byRef();
    cout << "  [by ref] counter = " << counter << "\n";

    // Capture all by value
    auto allByVal = [=]() { return x + y; };  // x=100 now
    cout << "  [=] all by value: " << allByVal() << "\n";

    // Mutable lambda (allows modifying captured values)
    int val = 5;
    auto mutableLambda = [val]() mutable { return ++val; };
    cout << "  [mutable] val in lambda: " << mutableLambda() << "\n";
    cout << "  Original val unchanged: " << val << "\n";

    // Immediate invocation
    int result = [](int a, int b){ return a * b; }(7, 8);
    cout << "  IIFE: 7*8 = " << result << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 4 (MEDIUM): Lambdas with STL Algorithms
// ─────────────────────────────────────────────
struct Product {
    string name;
    double price;
    int    stock;
};

void program4_lambda_with_algos() {
    cout << "\n=== Lambdas with STL Algorithms ===\n";

    vector<Product> products = {
        {"Laptop", 999.99, 5},
        {"Mouse",   29.99, 50},
        {"Keyboard",79.99, 30},
        {"Monitor",499.99, 10},
        {"Headset", 89.99, 0},
    };

    // Filter in-stock products
    vector<Product> inStock;
    copy_if(products.begin(), products.end(), back_inserter(inStock),
        [](const Product& p){ return p.stock > 0; });
    cout << "  In-stock products:\n";
    for (auto& p : inStock) {
        cout << "    " << p.name << " $" << p.price << " (x" << p.stock << ")\n";
    }

    // Sort by price (ascending)
    sort(inStock.begin(), inStock.end(),
        [](const Product& a, const Product& b){ return a.price < b.price; });
    cout << "  Sorted by price: ";
    for (auto& p : inStock) cout << p.name << "($" << p.price << ") ";
    cout << "\n";

    // Total inventory value using transform + accumulate
    double totalValue = 0;
    for (auto& p : inStock) totalValue += p.price * p.stock;
    cout << "  Total inventory value: $" << totalValue << "\n";

    // Find most expensive product
    auto expensive = max_element(products.begin(), products.end(),
        [](const Product& a, const Product& b){ return a.price < b.price; });
    cout << "  Most expensive: " << expensive->name << " $" << expensive->price << "\n";

    // Check if any product out of stock
    bool hasOutOfStock = any_of(products.begin(), products.end(),
        [](const Product& p){ return p.stock == 0; });
    cout << "  Any out of stock: " << boolalpha << hasOutOfStock << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 5 (MEDIUM): Functors (Function Objects)
// ─────────────────────────────────────────────
// Stateful functor — can hold state unlike plain functions
class Counter {
public:
    explicit Counter(int start = 0) : count_(start) {}
    int operator()() { return count_++; }  // callable!
    int value() const { return count_; }

private:
    int count_;
};

// Functor with threshold
class GreaterThan {
public:
    explicit GreaterThan(int threshold) : threshold_(threshold) {}
    bool operator()(int x) const { return x > threshold_; }

private:
    int threshold_;
};

void program5_functors() {
    cout << "\n=== Functors (Stateful Callables) ===\n";

    // Counter functor used as generator
    Counter gen(1);
    vector<int> v(6);
    generate(v.begin(), v.end(), gen);  // gen called 6 times
    cout << "  Generated: ";
    for (int x : v) cout << x << " ";
    cout << "\n";

    // GreaterThan functor
    GreaterThan gt5(5);
    vector<int> src = {1, 7, 3, 9, 2, 8, 4, 6};
    long cnt = count_if(src.begin(), src.end(), gt5);
    cout << "  Elements > 5: " << cnt << "\n";

    // STL built-in functors
    vector<int> nums = {3, 1, 4, 1, 5, 9};
    sort(nums.begin(), nums.end(), greater<int>());  // descending
    cout << "  greater<int> sort desc: ";
    for (int x : nums) cout << x << " ";
    cout << "\n";

    int product = accumulate(nums.begin(), nums.end(), 1, multiplies<int>());
    cout << "  multiplies<int> product: " << product << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 6 (HARD): std::function & Higher-Order Functions
// ─────────────────────────────────────────────
/*
   std::function<R(Args...)>: type-erased callable.
   Holds functions, lambdas, functors, bind expressions.
   Slight overhead vs templates — use for virtual dispatch of callables.
*/

using Predicate   = function<bool(int)>;
using Transformer = function<int(int)>;

// Higher-order function: apply pipeline of transforms
vector<int> pipeline(vector<int> data, vector<Transformer> transforms) {
    for (auto& t : transforms) {
        transform(data.begin(), data.end(), data.begin(), t);
    }
    return data;
}

// Higher-order function: filter
vector<int> filter(const vector<int>& data, Predicate pred) {
    vector<int> result;
    copy_if(data.begin(), data.end(), back_inserter(result), pred);
    return result;
}

void program6_std_function() {
    cout << "\n=== std::function & Higher-Order Functions ===\n";

    vector<int> data = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Build a pipeline of transformations
    vector<Transformer> transforms = {
        [](int x){ return x * 2; },             // double
        [](int x){ return x + 1; },             // add 1
        [](int x){ return x * x / 10; },        // square / 10
    };

    auto result = pipeline(data, transforms);
    cout << "  Pipeline result: ";
    for (int x : result) cout << x << " ";
    cout << "\n";

    // Compose predicates
    int lo = 10, hi = 50;
    auto inRange = [lo, hi](int x){ return x >= lo && x <= hi; };

    auto filtered = filter(result, inRange);
    cout << "  Filter [" << lo << "," << hi << "]: ";
    for (int x : filtered) cout << x << " ";
    cout << "\n";

    // std::function stores function pointer, lambda, functor
    function<int(int, int)> ops[] = {
        plus<int>{},
        minus<int>{},
        multiplies<int>{},
        [](int a, int b){ return a > 0 ? b : -b; },  // sign
    };
    vector<string> names = {"plus","minus","multiply","sign"};
    for (size_t i = 0; i < 4; i++) {
        cout << "  " << names[i] << "(6, 3) = " << ops[i](6, 3) << "\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 7 (GOOGLE LEVEL): Custom Iterator
// ─────────────────────────────────────────────
/*
   Custom forward iterator for a range of integers (like Python's range).
   Satisfies STL forward iterator requirements:
   - default constructible
   - copy constructible / assignable
   - equality comparable
   - dereferenceable (*it)
   - prefix incrementable (++it)
*/
class IntRange {
public:
    class Iterator {
    public:
        using value_type        = int;
        using difference_type   = ptrdiff_t;
        using pointer           = const int*;
        using reference         = const int&;
        using iterator_category = forward_iterator_tag;

        explicit Iterator(int val, int step = 1) : val_(val), step_(step) {}

        int  operator*() const { return val_; }
        Iterator& operator++() { val_ += step_; return *this; }
        Iterator  operator++(int) { auto tmp = *this; ++*this; return tmp; }
        bool operator==(const Iterator& o) const { return val_ == o.val_; }
        bool operator!=(const Iterator& o) const { return !(*this == o); }

    private:
        int val_, step_;
    };

    IntRange(int start, int stop, int step = 1)
        : start_(start), stop_(stop), step_(step) {}

    Iterator begin() const { return Iterator(start_, step_); }
    Iterator end()   const {
        // Compute actual end (handle step != 1)
        int n = (stop_ - start_ + step_ - 1) / step_;
        return Iterator(start_ + n * step_, step_);
    }

private:
    int start_, stop_, step_;
};

void program7_custom_iterator() {
    cout << "\n=== Custom Iterator: IntRange ===\n";

    // Range-based for loop
    cout << "  range(0,10): ";
    for (int x : IntRange(0, 10)) cout << x << " ";
    cout << "\n";

    cout << "  range(0,20,3): ";
    for (int x : IntRange(0, 20, 3)) cout << x << " ";
    cout << "\n";

    // Works with STL algorithms!
    IntRange r(1, 11);
    int sum = accumulate(r.begin(), r.end(), 0);
    cout << "  accumulate(1..10) = " << sum << "\n";

    vector<int> vec;
    copy(r.begin(), r.end(), back_inserter(vec));
    sort(vec.begin(), vec.end(), greater<int>());
    cout << "  copy+sort desc: ";
    for (int x : vec) cout << x << " ";
    cout << "\n";

    cout << "  count odd in range(1,20): "
         << count_if(r.begin(), r.end(), [](int x){ return x % 2 != 0; }) << "\n";
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: What are iterator categories and why do they matter?
      → Categories define what operations are valid.
        sort requires random access (vector, array).
        advance() is O(1) for random, O(N) for bidirectional/forward.
        Enables generic algorithms to work correctly and efficiently.

  Q2: What is the difference between a functor and a lambda?
      → Both are callables. Functor is a class with operator().
        Lambda: syntactic sugar for an anonymous functor.
        Functors: can be default-constructible, stored in containers easily.
        Lambdas: more concise, can capture local state inline.

  Q3: What is std::function and when should you avoid it?
      → Type-erased callable wrapper. Can store any callable.
        Overhead: type erasure requires virtual dispatch or small buffer optimization.
        Avoid in performance-critical hot loops — prefer templates or function pointers.

  Q4: What is the difference between back_inserter and inserter?
      → back_inserter(c): calls c.push_back() for each output element.
        inserter(c, pos): calls c.insert(pos, elem) at a specific position.
        Use inserter for ordered containers (set, map) or mid-container insert.

  Q5: How do you write a C++ range-compatible (iterable) type?
      → Provide begin() and end() methods that return compatible iterators.
        Iterators need: operator*, operator++, operator!=.
        For full STL compatibility: also provide iterator_category, value_type, etc.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=========================================\n";
    cout << "  TOPIC 24: STL ITERATORS, LAMBDAS       \n";
    cout << "=========================================\n";

    program1_iterator_basics();
    program2_iterator_adaptors();
    program3_lambda_captures();
    program4_lambda_with_algos();
    program5_functors();
    program6_std_function();
    program7_custom_iterator();

    return 0;
}
