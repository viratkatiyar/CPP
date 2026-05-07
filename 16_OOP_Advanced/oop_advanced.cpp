/*
===============================================================================
  TOPIC 16: OOP ADVANCED — RULE OF FIVE, std::move, MOVE SEMANTICS
  Folder: 16_OOP_Advanced/
===============================================================================

  THEORY:
  ─────────────────────────────────────────────────────────────────
  THE RULE OF FIVE (Modern C++):
  If you define ANY of these 5 special member functions, define ALL of them:
  1. Destructor              ~T()
  2. Copy Constructor        T(const T&)
  3. Copy Assignment         T& operator=(const T&)
  4. Move Constructor        T(T&&) noexcept
  5. Move Assignment         T& operator=(T&&) noexcept

  THE RULE OF ZERO:
  If your class uses modern resource management (smart pointers, containers)
  you DON'T need to define any of the five — compiler does the right thing.
  Prefer the Rule of Zero over the Rule of Five.

  WHEN THE COMPILER GENERATES SPECIAL MEMBERS:
  ┌──────────────────────────┬──────────────────────────────────┐
  │ If you define...         │ Compiler NO LONGER generates...  │
  ├──────────────────────────┼──────────────────────────────────┤
  │ Any constructor          │ Default constructor               │
  │ Copy/Move ctor or=       │ Other copy/move operations       │
  │ Destructor               │ Move constructor & move=          │
  └──────────────────────────┴──────────────────────────────────┘

  DEFAULTING & DELETING:
  T() = default;               // explicitly ask compiler to generate
  T(const T&) = delete;        // explicitly forbid
  T& operator=(T&&) = default; // generate move=

  VALUE CATEGORIES (C++11):
  lvalue:  named, persistent object — has address
  rvalue:  temporary, unnamed — expression result or literal
  xvalue:  "expiring" value — returned from std::move()
  prvalue: pure rvalue       — literal, computed temporary

  std::move does NOT move anything — it just casts to rvalue reference.
  The actual move happens in the move constructor or move assignment.

  COPY ELISION / NRVO (Named Return Value Optimization):
  int f() { Type x = ...; return x; }  // copy/move may be elided!
  C++17: mandatory copy elision for prvalues (RVO guaranteed).
  NRVO (Named): optional optimization — compiler may elide copy.

  TYPE TRAITS (for checking types at compile time):
  is_copy_constructible<T>
  is_move_constructible<T>
  is_nothrow_move_constructible<T>
  is_trivially_copyable<T>   → safe to memcpy

===============================================================================
*/

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <type_traits>
#include <utility>
using namespace std;

// ─────────────────────────────────────────────
//  PROGRAM 1 (BASIC): Observe All 5 Special Members
// ─────────────────────────────────────────────
class Observable {
public:
    Observable(const string& name = "unnamed")
        : name_(name), data_(new int[4]{1,2,3,4}) {
        cout << "  [ctor] " << name_ << "\n";
    }
    ~Observable() {
        delete[] data_;
        cout << "  [dtor] " << name_ << "\n";
    }
    Observable(const Observable& o)
        : name_(o.name_ + "(copy)"), data_(new int[4]) {
        copy(o.data_, o.data_ + 4, data_);
        cout << "  [copy ctor] " << name_ << "\n";
    }
    Observable& operator=(const Observable& o) {
        if (this == &o) return *this;
        delete[] data_;
        name_ = o.name_ + "(=copy)";
        data_ = new int[4];
        copy(o.data_, o.data_ + 4, data_);
        cout << "  [copy=] " << name_ << "\n";
        return *this;
    }
    Observable(Observable&& o) noexcept
        : name_(move(o.name_)), data_(o.data_) {
        o.data_ = nullptr;
        cout << "  [move ctor] " << name_ << "\n";
    }
    Observable& operator=(Observable&& o) noexcept {
        if (this == &o) return *this;
        delete[] data_;
        name_ = move(o.name_);
        data_ = o.data_;
        o.data_ = nullptr;
        cout << "  [move=] " << name_ << "\n";
        return *this;
    }
    string name() const { return name_; }

private:
    string name_;
    int*   data_;
};

Observable makeObject(const string& n) {
    Observable obj(n);
    return obj;  // NRVO may eliminate move here
}

void program1_five_specials() {
    cout << "=== All 5 Special Members ===\n";

    Observable a("Alpha");

    cout << "-- copy ctor:\n";
    Observable b(a);

    cout << "-- copy assignment:\n";
    Observable c("Gamma");
    c = a;

    cout << "-- move ctor:\n";
    Observable d(move(b));    // b becomes "moved-from"

    cout << "-- move assignment:\n";
    Observable e("Epsilon");
    e = move(c);

    cout << "-- From factory (NRVO):\n";
    Observable f = makeObject("Factory");

    cout << "-- Leaving scope:\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 2 (BASIC): Rule of Zero — Prefer This!
// ─────────────────────────────────────────────
/*
   When members manage their own resources via RAII types,
   the compiler-generated specials work correctly for free.
*/
class RuleOfZero {
public:
    RuleOfZero(const string& name, vector<int> data)
        : name_(name), data_(move(data)) {}

    // NO destructor needed → string and vector clean themselves up
    // NO copy/move defs → compiler generates correct ones for free!

    void print() const {
        cout << "  RuleOfZero{name=" << name_ << " data=[";
        for (size_t i = 0; i < data_.size(); i++) {
            cout << data_[i];
            if (i + 1 < data_.size()) cout << ",";
        }
        cout << "]}\n";
    }
    string name() const { return name_; }

private:
    string       name_;
    vector<int>  data_;   // manages its own memory
};

void program2_rule_of_zero() {
    cout << "\n=== Rule of Zero (Prefer This) ===\n";

    RuleOfZero r1("Alice", {1, 2, 3, 4, 5});
    r1.print();

    // Compiler-generated copy works correctly (deep copy via vector)
    RuleOfZero r2 = r1;
    r2.print();

    // Compiler-generated move works correctly
    RuleOfZero r3 = move(r1);
    cout << "r1 after move: name='" << r1.name() << "'\n"; // valid but unspecified
    r3.print();

    cout << "  [Zero user-defined special functions needed!]\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 3 (MEDIUM): Copy & Move for Container Design
// ─────────────────────────────────────────────
/*
   Real-world: designing a class that stores/manages data efficiently.
   Demonstrates perfect forwarding and move in practice.
*/
class StringPool {
public:
    StringPool() = default;

    // Copy constructor — deep copy
    StringPool(const StringPool& other)
        : pool_(other.pool_) {
        cout << "  [StringPool] copied (all " << pool_.size() << " strings)\n";
    }

    // Move constructor — O(1)
    StringPool(StringPool&& other) noexcept
        : pool_(move(other.pool_)) {
        cout << "  [StringPool] moved\n";
    }

    // Template "add" accepts lvalue (copy) or rvalue (move)
    template<typename T>
    void add(T&& s) {
        pool_.emplace_back(forward<T>(s));  // perfect forwarding!
    }

    size_t size()          const { return pool_.size(); }
    const string& at(size_t i) const { return pool_[i]; }

    void print(const string& label = "") const {
        cout << "  StringPool" << (label.empty() ? "" : "[" + label + "]")
             << " (" << pool_.size() << "):\n";
        for (auto& s : pool_) cout << "    \"" << s << "\"\n";
    }

private:
    vector<string> pool_;
};

void program3_container_design() {
    cout << "\n=== Container Design: Copy, Move & Perfect Forward ===\n";

    StringPool p1;
    string s1 = "hello";
    p1.add(s1);           // lvalue → copy of s1
    p1.add("world");      // rvalue literal → move
    p1.add(string("from C++"));  // rvalue → moved
    p1.print("p1");

    cout << "-- Copying p1:\n";
    StringPool p2 = p1;   // copy
    p2.print("p2");

    cout << "-- Moving p1:\n";
    StringPool p3 = move(p1); // move (O(1))
    p3.print("p3");
    cout << "  p1.size() after move: " << p1.size() << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 4 (MEDIUM): Perfect Forwarding with std::forward
// ─────────────────────────────────────────────
/*
   Perfect forwarding: pass arguments while preserving their value category.
   Template + T&&: "universal reference" (forwarding reference).
   std::forward<T>(): cast to original category (lvalue stays lvalue, rvalue stays rvalue).
*/
void process(int&  x) { cout << "  process(lvalue): " << x << "\n"; }
void process(int&& x) { cout << "  process(rvalue): " << x << "\n"; }

// Without perfect forwarding: always calls lvalue version!
template<typename T>
void badForward(T&& arg) {
    process(arg);  // arg is always lvalue (it has a name!)
}

// With perfect forwarding: preserves original category
template<typename T>
void goodForward(T&& arg) {
    process(forward<T>(arg));  // cast back to original category
}

// Emplace (construct in-place): avoids extra copy/move
template<typename T, typename... Args>
unique_ptr<T> makeUnique(Args&&... args) {
    return unique_ptr<T>(new T(forward<Args>(args)...));
}

void program4_perfect_forward() {
    cout << "\n=== Perfect Forwarding (std::forward) ===\n";

    int x = 10;

    cout << "Without perfect forwarding:\n";
    badForward(x);    // lvalue → should call process(int&)
    badForward(20);   // rvalue → should call process(int&&), but doesn't!

    cout << "With perfect forwarding:\n";
    goodForward(x);    // lvalue → calls process(int&)   ✓
    goodForward(20);   // rvalue → calls process(int&&)  ✓

    // Emplace: construct directly (no extra copy)
    auto s = makeUnique<string>(10, 'x');  // string(10, 'x') = "xxxxxxxxxx"
    cout << "makeUnique<string>: \"" << *s << "\"\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 5 (HARD): Type Traits & Concepts (C++17/20)
// ─────────────────────────────────────────────
/*
   Type traits: compile-time predicates about types.
   In <type_traits>. Used for conditional compilation.
   
   Examples:
   is_integral<T>::value       — true for int, long, etc.
   is_floating_point<T>::value — true for float, double
   is_same<T, U>::value        — true if T == U
   is_base_of<Base, Derived>   — true if inheritance
   is_trivially_copyable<T>    — safe to memcpy
   is_nothrow_move_constructible<T>
*/
template<typename T>
void describeType() {
    cout << "  Type: " << typeid(T).name() << "\n";
    cout << "    is_integral:           " << boolalpha << is_integral<T>::value           << "\n";
    cout << "    is_floating_point:     " << is_floating_point<T>::value                  << "\n";
    cout << "    is_trivially_copyable: " << is_trivially_copyable<T>::value              << "\n";
    cout << "    is_move_constructible: " << is_move_constructible<T>::value              << "\n";
    cout << "    is_nothrow_move_ctor:  " << is_nothrow_move_constructible<T>::value      << "\n";
}

// SFINAE: enable function only for arithmetic types
template<typename T>
enable_if_t<is_arithmetic_v<T>, T>
safeAbs(T x) { return x < 0 ? -x : x; }

// C++17: if constexpr — branch at compile time
template<typename T>
string describe(T val) {
    if constexpr (is_integral_v<T>) {
        return "integral(" + to_string(val) + ")";
    } else if constexpr (is_floating_point_v<T>) {
        return "floating(" + to_string(val) + ")";
    } else {
        return "other";
    }
}

void program5_type_traits() {
    cout << "\n=== Type Traits & SFINAE ===\n";

    describeType<int>();
    describeType<double>();
    describeType<string>();

    cout << "safeAbs(-42)   = " << safeAbs(-42)     << "\n";
    cout << "safeAbs(-3.14) = " << safeAbs(-3.14)   << "\n";

    cout << "describe(42)    = " << describe(42)    << "\n";
    cout << "describe(3.14)  = " << describe(3.14f) << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 6 (GOOGLE LEVEL): Swap Idiom & Copy-Swap for strong exception safety
// ─────────────────────────────────────────────
/*
   COPY-SWAP IDIOM:
   Implements assignment operator via copy constructor + swap.
   Provides:
   - Strong exception safety (all-or-nothing)
   - Self-assignment safety (trivially handled)
   - No code duplication (reuses copy ctor)
   
   Canonical pattern in professional C++ code.
*/
class SafeBuffer {
public:
    explicit SafeBuffer(size_t size, int fill = 0)
        : size_(size), data_(size > 0 ? new int[size] : nullptr) {
        if (data_) fill_n(data_, size_, fill);
        cout << "  SafeBuffer(" << size_ << ") created\n";
    }
    ~SafeBuffer() {
        delete[] data_;
        cout << "  SafeBuffer(" << size_ << ") destroyed\n";
    }

    // Copy constructor
    SafeBuffer(const SafeBuffer& other)
        : size_(other.size_), data_(other.size_ > 0 ? new int[other.size_] : nullptr) {
        if (data_) copy(other.data_, other.data_ + size_, data_);
        cout << "  SafeBuffer copy ctor\n";
    }

    // Swap (never throws — swaps raw pointers)
    friend void swap(SafeBuffer& a, SafeBuffer& b) noexcept {
        using std::swap;
        swap(a.data_, b.data_);
        swap(a.size_, b.size_);
    }

    // Unified assignment via copy-swap idiom
    SafeBuffer& operator=(SafeBuffer other) noexcept {  // takes by VALUE (copy or move)
        swap(*this, other);  // swap with the copy/moved-from temp
        return *this;        // old *this now in 'other' → deleted on exit
    }

    // Move constructor (takes from rvalue)
    SafeBuffer(SafeBuffer&& other) noexcept
        : size_(0), data_(nullptr) {
        swap(*this, other);  // steal via swap
        cout << "  SafeBuffer move ctor\n";
    }

    void fill(int val) { if (data_) fill_n(data_, size_, val); }
    size_t size() const { return size_; }
    int at(size_t i)  const { return data_[i]; }

    void print() const {
        cout << "  Buffer[";
        for (size_t i = 0; i < min(size_, size_t(6)); i++) {
            cout << data_[i];
            if (i+1 < min(size_, size_t(6))) cout << ",";
        }
        if (size_ > 6) cout << "...";
        cout << "]\n";
    }

private:
    size_t size_;
    int*   data_;
};

void program6_copy_swap() {
    cout << "\n=== Copy-Swap Idiom (Strong Exception Safety) ===\n";

    SafeBuffer b1(5, 1);  b1.print();
    SafeBuffer b2(3, 9);  b2.print();

    cout << "-- Assign b2 = b1:\n";
    b2 = b1;    // copy-swap: b1 copied → swapped into b2 → old b2 destroyed
    b2.print();

    cout << "-- Move b3 from temp:\n";
    SafeBuffer b3 = SafeBuffer(4, 7);  // move
    b3.print();

    cout << "-- Self assignment (safe):\n";
    b1 = b1;   // copy of b1 made → swapped back → safe!
    b1.print();
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: What is the Rule of Five?
      → If any of {dtor, copy ctor, copy=, move ctor, move=} is defined,
        define ALL five. Avoids partial resource management.

  Q2: What is the Rule of Zero?
      → If class uses RAII types (vector, string, unique_ptr) as members,
        define NONE of the five—compiler generates correct defaults.
        Preferred over Rule of Five for simpler, safer code.

  Q3: What does std::move actually do?
      → It's a CAST to rvalue reference. Does NOT move anything.
        The actual move happens in the move constructor/assignment.
        After std::move(), source is in valid but unspecified state.

  Q4: What is perfect forwarding? Why is std::forward needed?
      → Pass arguments preserving their value category (lvalue/rvalue).
        Template T&& is a forwarding reference (not just rvalue ref).
        std::forward<T>(arg) restores original value category.
        Without forward: all args become lvalues (they have names!).

  Q5: What is the copy-swap idiom?
      → Implement operator= by: 1) copy construct arg, 2) swap with *this.
        Benefits: strong exception safety, self-assignment safe, DRY.
        The swap should be noexcept for strong guarantee.

  Q6: What is copy elision / NRVO?
      → Compiler optimization: eliminate unnecessary copy/move when:
        - Returning a local variable by value (NRVO, optional)
        - Returning an expression temporary (RVO, mandatory C++17)
        Result: object constructed directly in caller's storage.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=========================================\n";
    cout << "  TOPIC 16: OOP ADVANCED                 \n";
    cout << "  (Rule of Five, Move Semantics, Traits) \n";
    cout << "=========================================\n";

    program1_five_specials();
    program2_rule_of_zero();
    program3_container_design();
    program4_perfect_forward();
    program5_type_traits();
    program6_copy_swap();

    return 0;
}
