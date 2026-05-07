/*
===============================================================================
  TOPIC 17: TEMPLATES IN C++
  Folder: 17_Templates/
===============================================================================

  THEORY:
  ─────────────────────────────────────────────────────────────────
  Templates enable GENERIC programming — write code that works
  with ANY type without sacrificing type safety.

  The compiler instantiates templates at compile time for each
  concrete type used. No runtime overhead.

  TWO KINDS OF TEMPLATES:
  1. Function Templates  → generic function
  2. Class Templates     → generic class / data structure

  SYNTAX:
  template<typename T>           // T is a type parameter
  template<typename T, int N>    // mixed: type + non-type param
  template<template<typename> class C>  // template template parameter

  TEMPLATE INSTANTIATION:
  Explicit:  f<int>(x);         // force T = int
  Implicit:  f(x);              // compiler deduces T from argument

  TEMPLATE SPECIALIZATION:
  Full specialization:    template<> class Stack<bool> { ... };
  Partial specialization: template<typename T>
                          class Stack<T*>  { ... };   // for pointers

  TYPENAME vs CLASS in template:
  Both are equivalent for type parameters: template<typename T> = template<class T>
  Use typename: for dependent names: typename T::value_type

  SFINAE (Substitution Failure Is Not An Error):
  When template substitution fails, that candidate is silently removed.
  Used with enable_if to constrain templates.
  C++20: use Concepts instead.

  VARIADIC TEMPLATES (C++11):
  template<typename... Ts>  — zero or more type parameters
  sizeof...(Ts)             — number of args

  FOLD EXPRESSIONS (C++17):
  (... + args)  — left fold
  (args + ...)  — right fold
  (init + ... + args)  — left fold with initializer

  NON-TYPE TEMPLATE PARAMETERS:
  template<int N>            — compile-time integer
  template<size_t N>         — size at compile time
  template<auto V>           — any type (C++17)

  CONCEPTS (C++20):
  Constrain types with named predicates:
  template<typename T> requires Integral<T>
  template<Integral T>  ← shorthand syntax

===============================================================================
*/

#include <iostream>
#include <string>
#include <vector>
#include <array>
#include <stdexcept>
#include <type_traits>
#include <sstream>
using namespace std;

// ─────────────────────────────────────────────
//  PROGRAM 1 (BASIC): Function Templates
// ─────────────────────────────────────────────
// Generic max
template<typename T>
T maxOf(T a, T b) { return (a > b) ? a : b; }

// Generic swap
template<typename T>
void mySwap(T& a, T& b) {
    T temp = move(a);
    a = move(b);
    b = move(temp);
}

// Generic print any container
template<typename Container>
void printContainer(const string& name, const Container& c) {
    cout << "  " << name << ": [";
    bool first = true;
    for (const auto& x : c) {
        if (!first) cout << ", ";
        cout << x;
        first = false;
    }
    cout << "]\n";
}

void program1_function_templates() {
    cout << "=== Function Templates ===\n";

    cout << "maxOf(3, 7)       = " << maxOf(3, 7)             << "\n";
    cout << "maxOf(3.14, 2.71) = " << maxOf(3.14, 2.71)      << "\n";
    cout << "maxOf(\"abc\",\"xyz\")= " << maxOf(string("abc"), string("xyz")) << "\n";

    int x = 1, y = 2;
    mySwap(x, y);
    cout << "After mySwap(1,2): x=" << x << " y=" << y << "\n";

    vector<int>     vi = {1, 2, 3, 4, 5};
    array<string,3> as = {"apple", "banana", "cherry"};
    printContainer("vector<int>", vi);
    printContainer("array<string>", as);
}

// ─────────────────────────────────────────────
//  PROGRAM 2 (MEDIUM): Class Template — Generic Stack
// ─────────────────────────────────────────────
template<typename T, size_t MaxSize = 64>
class Stack {
public:
    Stack() = default;

    void push(const T& val) {
        if (size_ >= MaxSize) throw overflow_error("Stack overflow!");
        data_[size_++] = val;
    }
    void push(T&& val) {
        if (size_ >= MaxSize) throw overflow_error("Stack overflow!");
        data_[size_++] = move(val);
    }
    void pop() {
        if (empty()) throw underflow_error("Stack underflow!");
        --size_;
    }
    T& top() {
        if (empty()) throw underflow_error("Stack is empty!");
        return data_[size_ - 1];
    }
    const T& top() const {
        if (empty()) throw underflow_error("Stack is empty!");
        return data_[size_ - 1];
    }
    bool   empty() const { return size_ == 0; }
    size_t size()  const { return size_; }
    size_t capacity() const { return MaxSize; }

    void print(const string& label = "") const {
        cout << "  Stack" << (label.empty() ? "" : "["+label+"]")
             << "(size=" << size_ << "/" << MaxSize << "): [";
        for (size_t i = 0; i < size_; i++) {
            cout << data_[i];
            if (i + 1 < size_) cout << ",";
        }
        cout << "] ← top\n";
    }

private:
    array<T, MaxSize> data_;
    size_t            size_ = 0;
};

void program2_class_template() {
    cout << "\n=== Class Template: Stack<T> ===\n";

    Stack<int, 8> intStack;
    for (int i = 1; i <= 5; i++) intStack.push(i * 10);
    intStack.print("int");
    cout << "  top=" << intStack.top() << "\n";
    intStack.pop();
    intStack.print("after pop");

    Stack<string, 4> strStack;
    strStack.push("first");
    strStack.push("second");
    strStack.push("third");
    strStack.print("string");

    // Test overflow
    try {
        Stack<int, 2> tiny;
        tiny.push(1); tiny.push(2);
        tiny.push(3);  // overflow!
    } catch (const overflow_error& e) {
        cout << "  Caught: " << e.what() << "\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 3 (MEDIUM): Template Specialization
// ─────────────────────────────────────────────
/*
   Full specialization: special behavior for a specific type.
   Use when generic version doesn't work or isn't optimal for T.
*/
template<typename T>
class Converter {
public:
    static string toString(const T& val) {
        ostringstream oss;
        oss << val;
        return oss.str();
    }
};

// Full specialization for bool
template<>
class Converter<bool> {
public:
    static string toString(bool val) {
        return val ? "true" : "false";
    }
};

// Full specialization for double
template<>
class Converter<double> {
public:
    static string toString(double val) {
        ostringstream oss;
        oss << fixed;
        oss.precision(6);
        oss << val;
        return oss.str();
    }
};

// Partial specialization: for pointer types
template<typename T>
class Converter<T*> {
public:
    static string toString(const T* ptr) {
        if (!ptr) return "nullptr";
        ostringstream oss;
        oss << "ptr@" << static_cast<const void*>(ptr)
            << "→" << Converter<T>::toString(*ptr);
        return oss.str();
    }
};

void program3_specialization() {
    cout << "\n=== Template Specialization ===\n";

    cout << "int(42):      " << Converter<int>::toString(42)           << "\n";
    cout << "bool(true):   " << Converter<bool>::toString(true)        << "\n";
    cout << "bool(false):  " << Converter<bool>::toString(false)       << "\n";
    cout << "double(3.14): " << Converter<double>::toString(3.14)      << "\n";
    cout << "string:       " << Converter<string>::toString("hello")   << "\n";

    int x = 99;
    int* ptr = &x;
    int* nptr = nullptr;
    cout << "int* :        " << Converter<int*>::toString(ptr)  << "\n";
    cout << "nullptr:      " << Converter<int*>::toString(nptr) << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 4 (MEDIUM): Non-Type Template Parameters
// ─────────────────────────────────────────────
/*
   Non-type parameters: compile-time constants in templates.
   Allows size, bounds, behavior tuned at compile time.
*/
template<typename T, size_t Rows, size_t Cols>
class Matrix {
public:
    Matrix() { fill(data_, data_ + Rows * Cols, T{}); }

    T& at(size_t r, size_t c) {
        return data_[r * Cols + c];
    }
    const T& at(size_t r, size_t c) const {
        return data_[r * Cols + c];
    }

    static constexpr size_t rows() { return Rows; }
    static constexpr size_t cols() { return Cols; }

    // Matrix addition (same dimensions required at compile time)
    Matrix operator+(const Matrix& other) const {
        Matrix result;
        for (size_t i = 0; i < Rows * Cols; i++) result.data_[i] = data_[i] + other.data_[i];
        return result;
    }

    void print(const string& label = "") const {
        if (!label.empty()) cout << "  " << label << ":\n";
        for (size_t r = 0; r < Rows; r++) {
            cout << "  ";
            for (size_t c = 0; c < Cols; c++) {
                cout << at(r, c);
                if (c + 1 < Cols) cout << "\t";
            }
            cout << "\n";
        }
    }

private:
    T data_[Rows * Cols];
};

void program4_nontype_params() {
    cout << "\n=== Non-Type Template Parameters: Matrix<T,R,C> ===\n";

    Matrix<int, 2, 3> m1, m2;
    // Fill m1 and m2
    for (size_t r = 0; r < 2; r++)
        for (size_t c = 0; c < 3; c++) {
            m1.at(r, c) = (int)(r * 3 + c + 1);  // 1..6
            m2.at(r, c) = (int)(10 * (r + 1));    // 10 or 20 each row
        }

    m1.print("M1");
    m2.print("M2");
    auto m3 = m1 + m2;
    m3.print("M1 + M2");

    cout << "  Matrix size: " << m1.rows() << "×" << m1.cols() << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 5 (HARD): Variadic Templates & Tuple Implementation
// ─────────────────────────────────────────────
/*
   Variadic templates power std::tuple, std::make_unique, std::invoke, etc.
   Here we show how variadic templates work across multiple patterns.
*/

// Variadic sum
template<typename T>
T variadicSum(T x) { return x; }

template<typename T, typename... Rest>
T variadicSum(T first, Rest... rest) {
    return first + variadicSum(rest...);
}

// Type-safe printf using variadic templates
void safeLog() { cout << "\n"; }   // base case

template<typename T, typename... Args>
void safeLog(T first, Args... rest) {
    cout << first;
    if (sizeof...(rest) > 0) cout << " ";
    safeLog(rest...);
}

// Compile-time string concatenation
template<typename... Strings>
string buildString(Strings&&... strs) {
    string result;
    ((result += forward<Strings>(strs)), ...);  // fold
    return result;
}

// Count types matching a predicate at compile time
template<template<typename> class Pred, typename... Ts>
constexpr size_t countIf() {
    return (... + (Pred<Ts>::value ? 1 : 0));
}

void program5_variadic() {
    cout << "\n=== Variadic Templates ===\n";

    cout << "sum(1,2,3,4,5)    = " << variadicSum(1, 2, 3, 4, 5)      << "\n";
    cout << "sum(1.1,2.2,3.3)  = " << variadicSum(1.1, 2.2, 3.3)     << "\n";

    cout << "safeLog: ";
    safeLog("Server", "started", "on", "port", 8080, "with", 4, "workers");

    string msg = buildString("Hello", ", ", "World", "! ", "2024");
    cout << "buildString: \"" << msg << "\"\n";

    // Count integral types among {int, double, string, long, float, char}
    constexpr size_t integralCount =
        countIf<is_integral, int, double, string, long, float, char>();
    cout << "Integral types among {int,double,string,long,float,char}: "
         << integralCount << "\n";  // int, long, char = 3
}

// ─────────────────────────────────────────────
//  PROGRAM 6 (HARD): SFINAE & enable_if
// ─────────────────────────────────────────────
/*
   SFINAE: if template substitution fails, that overload is silently skipped.
   enable_if<condition, type>: provides 'type' only if condition is true.
   
   C++20 Concepts replace SFINAE for most use cases.
*/

// Enable only for integral types
template<typename T>
enable_if_t<is_integral_v<T>, string>
category(T) { return "integral"; }

// Enable only for floating point
template<typename T>
enable_if_t<is_floating_point_v<T>, string>
category(T) { return "floating_point"; }

// Enable for neither (uses C++17 if constexpr as fallback)
template<typename T>
enable_if_t<!is_arithmetic_v<T>, string>
category(T) { return "other"; }

// Generic clamp with SFINAE (only for comparable types)
// Named myClamp to avoid ambiguity with std::clamp (C++17)
template<typename T>
enable_if_t<is_arithmetic_v<T>, T>
myClamp(T value, T lo, T hi) {
    return (value < lo) ? lo : (value > hi) ? hi : value;
}

void program6_sfinae() {
    cout << "\n=== SFINAE & enable_if ===\n";

    cout << "category(42)     = " << category(42)     << "\n";
    cout << "category(3.14)   = " << category(3.14)   << "\n";
    cout << "category(\"hi\") = " << category(string("hi")) << "\n";

    cout << "myClamp(150, 0, 100) = " << myClamp(150, 0, 100)   << "\n";
    cout << "myClamp(-5,  0, 100) = " << myClamp(-5,  0, 100)   << "\n";
    cout << "myClamp(3.5, 0.0,5.0)= " << myClamp(3.5, 0.0, 5.0) << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 7 (GOOGLE LEVEL): generic Pair & Optional
// ─────────────────────────────────────────────
template<typename First, typename Second>
struct Pair {
    First  first;
    Second second;

    Pair(First f, Second s) : first(move(f)), second(move(s)) {}

    // Comparison
    bool operator==(const Pair& o) const {
        return first == o.first && second == o.second;
    }
    bool operator<(const Pair& o) const {
        return first < o.first || (first == o.first && second < o.second);
    }
};

template<typename F, typename S>
Pair<F, S> makePair(F&& f, S&& s) {
    return Pair<F, S>(forward<F>(f), forward<S>(s));
}

template<typename F, typename S>
ostream& operator<<(ostream& os, const Pair<F,S>& p) {
    return os << "(" << p.first << ", " << p.second << ")";
}

void program7_generic_pair() {
    cout << "\n=== Generic Pair Template ===\n";

    auto p1 = makePair(1, string("hello"));
    auto p2 = makePair(string("key"), 3.14);
    auto p3 = makePair(1, string("hello"));

    cout << "p1 = " << p1 << "\n";
    cout << "p2 = " << p2 << "\n";
    cout << "p1 == p3? " << boolalpha << (p1 == p3) << "\n";
    // Note: p1 and p2 have different types (Pair<int,string> vs Pair<string,double>)
    // operator< only works on same-type Pairs.
    auto p4 = makePair(2, string("world"));
    cout << "p1 < p4?  " << (p1 < p4)  << " (Pair<int,string> comparison)\n";

    // Pair in vector (like std::map entry)
    vector<Pair<string, int>> config = {
        makePair(string("port"),    8080),
        makePair(string("timeout"), 30),
        makePair(string("workers"), 4),
    };
    cout << "Config:\n";
    for (auto& [key, val] : config) cout << "    " << key << " = " << val << "\n";
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: What is template instantiation?
      → Compiler generates concrete code from template for each used type.
        int f<int>(), double f<double>() etc. all separate functions in binary.
        Templates are compiled once per translation unit per instantiated type.

  Q2: What is the difference between function and class template?
      → Function template: produces overloaded functions. Type deduced from args.
        Class template: produces class types. Must usually specify type explicitly.

  Q3: What is template specialization? When do you use it?
      → Provide a different implementation for a specific type.
        Full: one concrete type. Partial: family of types (e.g., T*).
        Use when generic version is incorrect or suboptimal for a specific type.

  Q4: What is a forwarding reference vs rvalue reference?
      → T&& in template context: forwarding reference (binds to anything).
        T&& outside template (T is concrete): rvalue reference.
        Determine by: is T a deduced type? Yes → forwarding ref.

  Q5: What is SFINAE?
      → Substitution Failure Is Not An Error.
        If template specialization fails, it's silently removed from overload set.
        Enables compile-time dispatch based on type properties.
        C++20 Concepts provide a cleaner syntax for the same purpose.

  Q6: What are non-type template parameters?
      → Compile-time constants in template arguments. e.g., template<int N>.
        Used to bake sizes, limits, options into types at compile time.
        std::array<int, 5>, bitset<64>, Matrix<3,4> — all use non-type params.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=========================================\n";
    cout << "  TOPIC 17: TEMPLATES                    \n";
    cout << "=========================================\n";

    program1_function_templates();
    program2_class_template();
    program3_specialization();
    program4_nontype_params();
    program5_variadic();
    program6_sfinae();
    program7_generic_pair();

    return 0;
}
