/*
===============================================================================
  TOPIC 2 FILE 2: VARIABLE TYPES, SCOPE, BLOCKS, CONST, MACROS
  02_DataTypes_Variables/scope_const_macros.cpp
===============================================================================

  COVERS:
  - Types of variables: local, global, static, register, extern, thread_local
  - Scope: block, function, file, class, namespace
  - Storage classes: auto, extern, static, register (C++17: deprecated)
  - const: 4 forms — const var, const ptr, ptr to const, const method
  - constexpr vs const — compile-time vs runtime constant
  - Macros: #define pitfalls, object-like, function-like, X-macros
  - inline variables (C++17)
  - Why macros are dangerous + modern alternatives

===============================================================================
*/

#include <iostream>
#include <string>
#include <cassert>
#include <type_traits>
using namespace std;

// ─────────────────────────────────────────────
//  1. Types of Variables & Storage Classes
// ─────────────────────────────────────────────
/*
  THEORY — Storage Classes in C++:
  ┌─────────────┬────────────┬──────────────┬────────────────────────────────┐
  │ Class       │ Keyword    │ Lifetime     │ Scope / Default Init           │
  ├─────────────┼────────────┼──────────────┼────────────────────────────────┤
  │ Automatic   │ (none)/auto│ Block        │ Local, GARBAGE if not init'd   │
  │ Static      │ static     │ Program      │ Zero-initialized once          │
  │ External    │ extern     │ Program      │ Defined elsewhere in TU        │
  │ Thread-local│thread_local│ Thread       │ Each thread owns a copy        │
  │ Register    │ (deprecated│ Block        │ HINT to put in CPU register    │
  └─────────────┴────────────┴──────────────┴────────────────────────────────┘

  MEMORY SEGMENTS:
  ┌──────────────────────────────────────────────────────────────┐
  │  global/static vars  → .DATA  (initialized) or .BSS (zero)  │
  │  local (auto) vars   → STACK  (fast, limited ~1-8MB)        │
  │  new/malloc          → HEAP   (large, manual/RAII)          │
  │  const string lits   → .RODATA (read-only)                  │
  │  code / functions    → .TEXT                                 │
  └──────────────────────────────────────────────────────────────┘
*/

// Global variable (EXTERNAL linkage, .DATA segment)
int g_counter = 0;      // zero-initialized automatically
string g_appName = "MyApp";

// Anonymous namespace: file-scope only (replaces static globals in C++)
namespace {
    int filePrivate = 42;  // cannot be seen by other translation units
}

void program1_variable_types() {
    cout << "=== Variable Types & Storage Classes ===\n";

    // 1. Local (automatic) variable — stack, garbage if not initialized!
    {
        int local = 10;        // stack. MUST initialize to avoid UB
        cout << "  local var: " << local << " (stack)\n";
    }  // local destroyed here

    // 2. Static local — ONE copy, persists for program lifetime, zero-init
    auto getCount = []() -> int {
        static int count = 0;  // initialized ONCE, even across calls
        return ++count;
    };
    cout << "  static local call 1: " << getCount() << "\n";
    cout << "  static local call 2: " << getCount() << "\n";
    cout << "  static local call 3: " << getCount() << "\n";
    // Key: static local is thread-safe for INITIALIZATION since C++11
    //      but NOT thread-safe for subsequent reads/writes

    // 3. Global variable (external linkage)
    g_counter++;
    cout << "  g_counter (global): " << g_counter << "\n";
    cout << "  g_appName (global): " << g_appName << "\n";

    // 4. File private (anonymous namespace)
    cout << "  filePrivate (internal linkage): " << filePrivate << "\n";

    // 5. thread_local — each thread has its own copy
    thread_local int tlsVar = 0;
    tlsVar = 99;
    cout << "  thread_local var: " << tlsVar << " (this thread only)\n";

    // 6. extern — declaration without definition (defined in another TU)
    // extern int externalVar;  // would need definition elsewhere

    // 7. Variable sizes
    cout << "\n  Variable Sizes:\n";
    cout << "    bool:        " << sizeof(bool)        << " byte\n";
    cout << "    char:        " << sizeof(char)        << " byte\n";
    cout << "    short:       " << sizeof(short)       << " bytes\n";
    cout << "    int:         " << sizeof(int)         << " bytes\n";
    cout << "    long:        " << sizeof(long)        << " bytes\n";
    cout << "    long long:   " << sizeof(long long)   << " bytes\n";
    cout << "    float:       " << sizeof(float)       << " bytes\n";
    cout << "    double:      " << sizeof(double)      << " bytes\n";
    cout << "    pointer:     " << sizeof(void*)       << " bytes (64-bit)\n";
}

// ─────────────────────────────────────────────
//  2. Scope — block, function, file, namespace
// ─────────────────────────────────────────────
/*
  THEORY:
  Scope: the region of code where a name is visible.
  ─ Block scope:     inside { }
  ─ Function scope:  goto labels (rare)
  ─ File scope:      global + anonymous namespace
  ─ Class scope:     members of a class
  ─ Namespace scope: names within a namespace

  SHADOWING:
  Inner scope can declare SAME NAME as outer — outer is hidden (shadowed).
  Compiler warning: -Wshadow
  Best practice: AVOID shadowing — causes hard-to-find bugs.

  SCOPE RESOLUTION OPERATOR:  ::name  (global scope)
*/

int x = 100;  // global

void program2_scope() {
    cout << "\n=== Scope & Name Visibility ===\n";

    // Block scope nesting
    int x = 50;  // shadows global x (warning: -Wshadow)
    cout << "  Function-level x = " << x << " (shadows global)\n";
    cout << "  Global x via :: = " << ::x << "\n";

    {   // inner block
        int x = 10;  // shadows function-level x
        cout << "  Block-level x = " << x << "\n";
        cout << "  Outer x (not accessible directly) was: 50\n";
    }   // inner x destroyed

    // Blocks as expression scopes (C++)
    {
        int temp1 = 5, temp2 = 7;
        int result = temp1 + temp2;
        cout << "  Block-scoped computation: " << result << "\n";
    }   // temp1, temp2, result all gone — stack frame released

    // for-loop scope: variable lives ONLY inside the loop
    for (int i = 0; i < 3; i++) {
        cout << "  loop i=" << i << "\n";
    }
    // cout << i;  // ERROR: i is out of scope here

    // if/else scope (C++17: init statement)
    if (int val = 42; val > 0) {
        cout << "  if-init val=" << val << " (C++17)\n";
    }
    // val is not accessible here

    // Goto labels have FUNCTION scope (rare — avoid!)
    // goto myLabel;
    // ...
    // myLabel: ...

    cout << "  [Scope correctly limits name lifetimes]\n";
}

// ─────────────────────────────────────────────
//  3. const — 4 Forms + constexpr + consteval
// ─────────────────────────────────────────────
/*
  THEORY:
  const has 4 distinct uses in C++. Read RIGHT TO LEFT for pointer types:

  1. const int x = 5;
     → x is a constant integer. Value never changes.

  2. const int* p = &x;
     → p is a pointer TO a const int. *p cannot change. p (address) can.
     Read: "p is a pointer to int const" (= const int* = int const*)

  3. int* const p = &x;
     → p is a const pointer to int. *p can change. p (address) cannot.
     Read: "p const is a pointer to int"

  4. const int* const p = &x;
     → BOTH the pointer and pointed-to value are const.

  constexpr (C++11):
     → Value computed at COMPILE TIME (stronger than const).
     → Used for: array sizes, template params, switch cases.

  consteval (C++20):
     → MUST be evaluated at compile time (unlike constexpr which CAN be).
*/

class Circle {
public:
    Circle(double r) : radius_(r) {}

    // const method: cannot modify any member variable
    double area() const {
        return 3.14159 * radius_ * radius_;
    }
    // area() const makes 'this' a   const Circle*
    // Without const, you can't call it on const Circle objects!

    // NON-const method: can modify members
    void scale(double factor) { radius_ *= factor; }

    double getRadius() const { return radius_; }

private:
    double radius_;
};

constexpr int square(int n) { return n * n; }    // C++11 constexpr fn
consteval int cube(int n)   { return n * n * n;  }  // C++20 MUST compile-time

void program3_const() {
    cout << "\n=== const — All 4 Forms ===\n";

    // Form 1: const variable
    const int MAX = 100;
    // MAX = 200;  // ERROR: assignment to const
    cout << "  const int MAX = " << MAX << "\n";

    // Form 2: pointer to const (cannot change *p)
    int val = 42;
    const int* p1 = &val;  // pointer to const int
    cout << "  const int* p1 = &val: *p1=" << *p1 << "\n";
    // *p1 = 99;   // ERROR: read-only
    p1 = &MAX;    // OK: can change address
    cout << "  p1 = &MAX: *p1=" << *p1 << "\n";

    // Form 3: const pointer (cannot change address)
    int a = 10, b = 20;
    int* const p2 = &a;  // const pointer to int
    *p2 = 999;           // OK: can change value
    // p2 = &b;          // ERROR: can't change address
    cout << "  int* const p2 = &a: after *p2=999, a=" << a << "\n";

    // Form 4: const pointer to const
    const int* const p3 = &MAX;
    cout << "  const int* const p3 = &MAX: *p3=" << *p3 << "\n";
    // *p3 = 1;   // ERROR
    // p3 = p1;   // ERROR

    // const in classes
    const Circle circle(5.0);
    cout << "  circle.area() = " << circle.area() << " (const method OK)\n";
    // circle.scale(2);  // ERROR: scale() is non-const, can't call on const obj

    // constexpr: compile-time constant
    constexpr int sz = square(10);   // computed at compile time
    static_assert(sz == 100, "square(10) must be 100");
    int arr[sz];  // array size = compile-time constant
    cout << "  constexpr sz = " << sz << " (compile-time, used as array size)\n";

    // consteval: ONLY compile-time
    constexpr int c = cube(3);  // cube MUST be evaluated at compile time
    cout << "  consteval cube(3) = " << c << "\n";

    // const vs constexpr:
    int runtimeN = 5;
    const int runtimeConst = runtimeN;     // const, but NOT compile-time
    // constexpr int bad = runtimeN;       // ERROR: runtimeN not constexpr
    cout << "  const (runtime) = " << runtimeConst << " (OK, just not constexpr)\n";
}

// ─────────────────────────────────────────────
//  4. Macros — #define, Pitfalls, X-Macros, Modern Alternatives
// ─────────────────────────────────────────────
/*
  THEORY:
  Macros are TEXTUAL SUBSTITUTION by the PREPROCESSOR.
  They run BEFORE compilation — they have NO TYPE SAFETY.

  PITFALLS of macros:
  1. No type checking (silently accepts wrong types)
  2. Double evaluation side effect: MAX(i++, j++) increments TWICE
  3. No scope — macros are global, no namespacing
  4. Debug nightmares — error messages show expanded code

  Object-like macro:   #define NAME value
  Function-like macro: #define NAME(args) expression

  MODERN ALTERNATIVES:
  ─ const/constexpr   instead of #define VALUE
  ─ inline functions  instead of #define function-like macros
  ─ enum class        instead of #define enum-like constants
  ─ templates         instead of type-generic macros
  ─ [[nodiscard]]     instead of #define to add attributes

  VALID USES of macros (where nothing else works):
  ─ Include guards: #ifndef HEADER_H ... #endif
  ─ Conditional compilation: #ifdef DEBUG
  ─ X-Macros (code generation)
  ─ __FILE__, __LINE__, __func__ — compiler-provided macros
*/

// DANGEROUS macro (double-evaluation bug):
#define BAD_MAX(a, b) ((a) > (b) ? (a) : (b))

// SAFE alternative: template function (or inline)
template<typename T>
inline T safeMax(T a, T b) { return a > b ? a : b; }

// Object-like macro vs constexpr
#define MACRO_SIZE 256        // no type! could clash with anything named 'MACRO_SIZE'
constexpr int BUFFER_SIZE = 256;  // typed, scoped, debuggable

// X-Macro pattern (code generation — valid use)
// Define data once, generate multiple code blocks from it
#define COLORS(X)   \
    X(RED,   0)     \
    X(GREEN, 1)     \
    X(BLUE,  2)     \
    X(ALPHA, 3)

#define MAKE_ENUM(name, val) name = val,
#define MAKE_STRING(name, val) case name: return #name;

enum Color {
    COLORS(MAKE_ENUM)
};

const char* colorName(Color c) {
    switch (c) {
        COLORS(MAKE_STRING)
        default: return "Unknown";
    }
}

// Stringify macro (__LINE__, __FILE__ — valid)
#define LOG(msg) \
    cout << "  [" << __FILE__ << ":" << __LINE__ << "] " << msg << "\n"

void program4_macros() {
    cout << "\n=== Macros — Pitfalls & Patterns ===\n";

    // Double-evaluation bug
    int i = 3, j = 5;
    int r1 = BAD_MAX(i++, j++);   // expands to: ((i++)>(j++)? (i++):(j++))
    // j gets incremented TWICE! i and j are now 4 and 7 not 4,6
    cout << "  BAD_MAX(i++,j++): result=" << r1
         << " i=" << i << " j=" << j << " [BUG: j incremented twice]\n";

    // Safe template version
    int a = 3, b = 5;
    int r2 = safeMax(a++, b++);   // expands to normal function call
    cout << "  safeMax(a++,b++):  result=" << r2
         << " a=" << a << " b=" << b << " [CORRECT]\n";

    // X-Macro pattern: enum + string from same definition
    Color c = BLUE;
    cout << "  X-Macro Color name: " << colorName(c) << "\n";
    Color a2 = RED;
    cout << "  X-Macro Color name: " << colorName(a2) << "\n";

    // Stringify macros (legitimate use)
    LOG("This is a log message");

    // Static logging
    cout << "  BUFFER_SIZE (constexpr) = " << BUFFER_SIZE << "\n";
    cout << "  MACRO_SIZE  (#define)   = " << MACRO_SIZE  << "\n";

    // Type safety: constexpr vs macro
    // BAD: MACRO_SIZE + 1.5 → works silently (type not enforced)
    // GOOD: constexpr int → type mismatch = compile error
    double bad_arith = MACRO_SIZE + 1.5;   // compiles fine, might surprise you
    (void)bad_arith;
    cout << "  Macros have no type — BUFFER_SIZE enforces int\n";

    cout << "\n  Modern C++ macro alternatives:\n";
    cout << "    #define VALUE  →  constexpr T VALUE = ...\n";
    cout << "    #define MAX(a,b) → template<typename T> T max(T,T)\n";
    cout << "    enum constants  → enum class (scoped enums)\n";
    cout << "    Include guards  → #pragma once (compiler extension)\n";
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: What is the difference between const and constexpr?
      → const:      value may be set at runtime, just cannot change after init.
        constexpr:  MUST be computable at compile time. Stronger guarantee.
        Both: declare read-only; constexpr is usable in template args, array
        sizes, switch cases. const is not always.

  Q2: What is the difference between static global and anonymous namespace?
      → Both restrict to file scope. But anonymous namespace also gives
        external linkage control: each translation unit gets its own copy.
        Anonymous namespace is PREFERRED in modern C++ (static is C-style).

  Q3: What happens if a static local variable isn't thread-safe?
      → Initialization of a static local IS thread-safe since C++11 (the
        compiler inserts a guard variable). But SUBSEQUENT READS/WRITES to
        the static are NOT protected — you need mutex for those.

  Q4: What is the double-evaluation problem with macros?
      → BAD_MAX(i++, j++): the macro expands the arguments VERBATIM.
        j++ may appear twice → j incremented twice. Use inline functions or
        templates — arguments evaluated exactly ONCE.

  Q5: Why is register deprecated in C++17?
      → Modern compilers are better than programmers at register allocation.
        The keyword had become a no-op hint ignored by optimizers. Removed
        from C++17 to free the keyword for future use.

  Q6: What is an X-macro and when is it useful?
      → Define a table of data once (#define TABLE(...)) then instantiate it
        multiple times with different macros (enum, string, switch, etc.).
        Avoids maintaining parallel data structures (enum + name array) in sync.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=====================================================\n";
    cout << "  TOPIC 2 FILE 2: SCOPE, CONST, MACROS              \n";
    cout << "  Variable Types, Storage Classes, const forms,     \n";
    cout << "  constexpr, X-Macros, Pitfalls                     \n";
    cout << "=====================================================\n\n";

    program1_variable_types();
    program2_scope();
    program3_const();
    program4_macros();

    return 0;
}
