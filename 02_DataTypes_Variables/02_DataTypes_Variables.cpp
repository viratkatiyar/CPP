/*
===============================================================================
  TOPIC 2: DATA TYPES & VARIABLES IN C++
===============================================================================

  THEORY:
  -------
  A variable is a named memory location that stores a value.
  A data type defines what kind of data a variable can hold.

  Variable Declaration Syntax:
      dataType variableName = initialValue;

  FUNDAMENTAL DATA TYPES:
  ┌──────────────┬────────────┬──────────────────────────────────────┐
  │ Type         │ Size       │ Range / Notes                        │
  ├──────────────┼────────────┼──────────────────────────────────────┤
  │ bool         │ 1 byte     │ true (1) or false (0)               │
  │ char         │ 1 byte     │ -128 to 127 (ASCII characters)      │
  │ unsigned char│ 1 byte     │ 0 to 255                            │
  │ short        │ 2 bytes    │ -32,768 to 32,767                   │
  │ int          │ 4 bytes    │ -2,147,483,648 to 2,147,483,647     │
  │ unsigned int │ 4 bytes    │ 0 to 4,294,967,295                  │
  │ long         │ 4/8 bytes  │ Platform-dependent                  │
  │ long long    │ 8 bytes    │ -9.2×10^18 to 9.2×10^18            │
  │ float        │ 4 bytes    │ ~7 decimal digits precision         │
  │ double       │ 8 bytes    │ ~15-16 decimal digits precision     │
  │ long double  │ 10/16 bytes│ ~18-19 decimal digits precision     │
  │ void         │ 0 bytes    │ No value (used for functions)       │
  └──────────────┴────────────┴──────────────────────────────────────┘

  DERIVED TYPES: array, pointer, reference, function
  USER-DEFINED TYPES: struct, class, union, enum

  Type Modifiers: signed, unsigned, short, long

  Variable Scope:
  - Local:   declared inside a function/block
  - Global:  declared outside all functions
  - Static:  retains value between function calls
  - Register: hint to store in CPU register (rarely used)

  Storage Classes:
  auto     - default for local variables
  static   - persists across function calls, initialized once
  extern   - references a variable defined elsewhere
  register - hint for register storage (deprecated in C++17)
  mutable  - allows modification in const member functions

  Type Conversion:
  1. Implicit (widening):  int → double (safe, no data loss)
  2. Explicit (narrowing): double → int (may lose data)
     - C-style cast:      (int)3.14  → 3
     - C++ style:         static_cast<int>(3.14) → 3
  
  FAANG TIP: Prefer static_cast over C-style casts for type safety.

===============================================================================
*/

#include <iostream>
#include <string>
#include <climits>   // INT_MAX, LLONG_MAX, etc.
#include <cfloat>    // FLT_MAX, DBL_MAX
#include <typeinfo>  // typeid()
#include <cstdint>   // int32_t, int64_t, uint8_t (fixed-width types)
#include <iomanip>   // setprecision
using namespace std;

// ─────────────────────────────────────────────
//  PROGRAM 1 (BASIC): Declaring & Printing Variables
// ─────────────────────────────────────────────
void program1_basic_variables() {
    // Integer types
    int age = 20;
    long long population = 8000000000LL;  // LL suffix for long long literal
    short temperature = -10;
    unsigned int score = 4294967295U;     // U suffix for unsigned

    // Floating point
    float pi_approx = 3.14f;             // f suffix for float literal
    double pi_precise = 3.14159265358979;
    (void)(3.14159265358979323846L);  // long double literal with L suffix (demo)

    // Character & boolean
    char grade = 'A';
    bool passed = true;

    // String (not a primitive, but essential)
    string name = "Alice";

    cout << "=== Basic Variables ===" << endl;
    cout << "int age         = " << age            << endl;
    cout << "long long pop   = " << population     << endl;
    cout << "short temp      = " << temperature    << endl;
    cout << "unsigned score  = " << score          << endl;
    cout << "float pi        = " << pi_approx      << endl;
    cout << "double pi       = " << pi_precise     << endl;
    cout << "char grade      = " << grade          << endl;
    cout << "bool passed     = " << passed         << endl;  // prints 1
    cout << "string name     = " << name           << endl;

    // boolalpha makes bool print "true"/"false"
    cout << "bool (alpha)    = " << boolalpha << passed << endl;
}

// ─────────────────────────────────────────────
//  PROGRAM 2 (BASIC): Sizes & Ranges of Types
// ─────────────────────────────────────────────
void program2_sizes_and_ranges() {
    cout << "\n=== sizeof() and Ranges ===" << endl;
    cout << left;  // left-align output

    cout << "bool:       " << sizeof(bool)      << " bytes | true/false"        << endl;
    cout << "char:       " << sizeof(char)      << " bytes | " << (int)CHAR_MIN << " to " << (int)CHAR_MAX << endl;
    cout << "short:      " << sizeof(short)     << " bytes | " << SHRT_MIN  << " to " << SHRT_MAX  << endl;
    cout << "int:        " << sizeof(int)       << " bytes | " << INT_MIN   << " to " << INT_MAX   << endl;
    cout << "long:       " << sizeof(long)      << " bytes | " << LONG_MIN  << " to " << LONG_MAX  << endl;
    cout << "long long:  " << sizeof(long long) << " bytes | " << LLONG_MIN << " to " << LLONG_MAX << endl;
    cout << "float:      " << sizeof(float)     << " bytes | up to ~" << FLT_MAX  << endl;
    cout << "double:     " << sizeof(double)    << " bytes | up to ~" << DBL_MAX  << endl;
}

// ─────────────────────────────────────────────
//  PROGRAM 3 (BASIC): Constants
// ─────────────────────────────────────────────
void program3_constants() {
    // const: value cannot change after initialization
    const double PI = 3.14159265358979;
    const int MAX_STUDENTS = 100;

    // constexpr (C++11): evaluated at compile time (faster!)
    constexpr int ARRAY_SIZE = 1024;
    constexpr double GRAVITY = 9.81;

    // #define macro constant (avoid in modern C++, prefers const/constexpr)
    #define OLD_PI 3.14

    cout << "\n=== Constants ===" << endl;
    cout << "const PI       = " << PI           << endl;
    cout << "const MAX_STU  = " << MAX_STUDENTS << endl;
    cout << "constexpr SIZE = " << ARRAY_SIZE   << endl;
    cout << "constexpr GRAV = " << GRAVITY      << endl;

    // PI = 3.0;  // ERROR: cannot modify const variable
}

// ─────────────────────────────────────────────
//  PROGRAM 4 (MEDIUM): Type Conversion
// ─────────────────────────────────────────────
void program4_type_conversion() {
    cout << "\n=== Type Conversion ===" << endl;

    // Implicit conversion (promotion / widening)
    int i = 42;
    double d = i;     // int → double (safe, automatic)
    cout << "int " << i << " to double: " << d << endl;

    // Explicit cast (narrowing) - C++ style casts
    double pi = 3.99;
    int truncated = static_cast<int>(pi);  // truncates, does NOT round
    cout << "double " << pi << " to int (static_cast): " << truncated << endl;

    // Character ↔ Integer
    char c = 'A';
    int ascii = static_cast<int>(c);       // 'A' = 65
    char backToChar = static_cast<char>(66); // 66 = 'B'
    cout << "char '" << c << "' → int: " << ascii << endl;
    cout << "int 66 → char: '" << backToChar << "'" << endl;

    // Overflow example (dangerous!)
    int big = INT_MAX;
    long long safe = static_cast<long long>(big) + 1;  // promote first!
    cout << "INT_MAX + 1 (safe with long long): " << safe << endl;

    // Unsigned/signed conversion caution
    unsigned int u = 5;
    int neg = -3;
    // cout << (u + neg);  // CAREFUL: neg becomes a huge unsigned!
    cout << "unsigned 5 + (-3) = " << (int)(u + neg) << " (cast back for correct view)" << endl;
}

// ─────────────────────────────────────────────
//  PROGRAM 5 (MEDIUM): auto & decltype (Modern C++)
// ─────────────────────────────────────────────
void program5_auto_decltype() {
    cout << "\n=== auto & decltype (C++11) ===" << endl;

    auto x = 42;           // int
    auto y = 3.14;         // double
    auto z = 'Z';          // char
    auto flag = true;      // bool
    auto name = string("Bob");  // std::string

    cout << "auto x    = " << x    << " (type: " << typeid(x).name()    << ")" << endl;
    cout << "auto y    = " << y    << " (type: " << typeid(y).name()    << ")" << endl;
    cout << "auto z    = " << z    << " (type: " << typeid(z).name()    << ")" << endl;
    cout << "auto flag = " << flag << " (type: " << typeid(flag).name() << ")" << endl;

    // decltype deduces type of an expression (without evaluating it)
    decltype(x) another_int = 100;  // same type as x
    decltype(y) another_dbl = 2.71828;

    cout << "decltype(x) another_int = " << another_int << endl;
    cout << "decltype(y) another_dbl = " << another_dbl << endl;
}

// ─────────────────────────────────────────────
//  PROGRAM 6 (MEDIUM): Static Variables & Global Variables
// ─────────────────────────────────────────────
int globalCounter = 0;  // Global variable (accessible everywhere)

void incrementCounter() {
    static int callCount = 0;  // Static: initialized once, persists across calls
    callCount++;
    globalCounter++;
    cout << "Call #" << callCount << " | globalCounter = " << globalCounter << endl;
}

void program6_static_global() {
    cout << "\n=== Static & Global Variables ===" << endl;
    incrementCounter();  // callCount=1
    incrementCounter();  // callCount=2
    incrementCounter();  // callCount=3
}

// ─────────────────────────────────────────────
//  PROGRAM 7 (MEDIUM): Fixed-Width Integer Types (cstdint)
// ─────────────────────────────────────────────
/*
   Always use fixed-width types in competitive programming & FAANG interviews
   to avoid platform-dependent size issues:
   
   int8_t   / uint8_t   → 8-bit  signed / unsigned
   int16_t  / uint16_t  → 16-bit signed / unsigned
   int32_t  / uint32_t  → 32-bit signed / unsigned
   int64_t  / uint64_t  → 64-bit signed / unsigned
*/
void program7_fixed_width_types() {
    cout << "\n=== Fixed-Width Integer Types (cstdint) ===" << endl;

    int8_t   a = 127;           // max for 8-bit signed
    uint8_t  b = 255;           // max for 8-bit unsigned
    int32_t  c = 2147483647;    // same as INT_MAX
    int64_t  d = 9223372036854775807LL;  // same as LLONG_MAX

    cout << "int8_t  max = " << (int)a  << endl;  // cast needed for cout
    cout << "uint8_t max = " << (int)b  << endl;
    cout << "int32_t max = " << c       << endl;
    cout << "int64_t max = " << d       << endl;

    cout << "sizeof(int32_t) = " << sizeof(int32_t) << " bytes (always!)" << endl;
    cout << "sizeof(int64_t) = " << sizeof(int64_t) << " bytes (always!)" << endl;
}

// ─────────────────────────────────────────────
//  PROGRAM 8 (HARD): Structured Bindings & Initializer Lists (C++17)
// ─────────────────────────────────────────────
#include <tuple>
#include <utility>  // std::pair

void program8_modern_initialization() {
    cout << "\n=== Modern Initialization (C++11/17) ===" << endl;

    // Uniform initialization with braces (C++11)
    int a{10};
    double b{3.14};
    int arr[]{1, 2, 3, 4, 5};  // array with initializer list

    cout << "Brace-init: a=" << a << " b=" << b << " arr[2]=" << arr[2] << endl;

    // Narrowing conversion is an error with brace initialization (safer!)
    // int x{3.14};  // ERROR: narrowing (this protects you)
    // int x = 3.14; // WARNING but compiles (dangerous)

    // Pair and tuple
    pair<int, string>  p = {23, "Alice"};
    tuple<int, double, string> t = {1, 3.14, "Bob"};

    cout << "pair:  " << p.first << ", " << p.second << endl;
    cout << "tuple: " << get<0>(t) << ", " << get<1>(t) << ", " << get<2>(t) << endl;

    // Structured bindings (C++17) - auto decomposition
    auto [rollNo, studentName] = p;
    auto [id, score, teacher]  = t;
    cout << "Structured binding: " << rollNo << " " << studentName << endl;
    cout << "Structured binding: " << id     << " " << score << " " << teacher << endl;
}

// ─────────────────────────────────────────────
//  PROGRAM 9 (FAANG LEVEL): Integer Overflow Detection
// ─────────────────────────────────────────────
/*
   FAANG Interview Problem: Detect if a + b overflows

   Safe addition without overflow using mathematical bounds.
   Common in problems like LeetCode 29 (Divide Two Integers),
   or when implementing a safe calculator.
*/
bool safeAdd(int a, int b, int& result) {
    // Check overflow BEFORE performing addition
    if (a > 0 && b > INT_MAX - a) return false;  // positive overflow
    if (a < 0 && b < INT_MIN - a) return false;  // negative overflow
    result = a + b;
    return true;
}

// Alternative: use long long to detect
bool safeAdd2(int a, int b, int& result) {
    long long sum = (long long)a + b;
    if (sum > INT_MAX || sum < INT_MIN) return false;
    result = (int)sum;
    return true;
}

void program9_overflow_detection() {
    cout << "\n=== FAANG: Integer Overflow Detection ===" << endl;

    int result;
    if (safeAdd(INT_MAX, 1, result)) {
        cout << "Sum = " << result << endl;
    } else {
        cout << "Overflow detected! INT_MAX + 1 overflows." << endl;
    }

    if (safeAdd(100, 200, result)) {
        cout << "100 + 200 = " << result << endl;
    }

    if (safeAdd2(INT_MIN, -1, result)) {
        cout << "Sum = " << result << endl;
    } else {
        cout << "Overflow detected! INT_MIN + (-1) overflows." << endl;
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 10 (FAANG): Type Promotion Gotchas
// ─────────────────────────────────────────────
/*
   Arithmetic Promotion Rules:
   - If either operand is double → both become double
   - If either operand is float → both become float  
   - Otherwise (int, short, char) → both become int
   
   FAANG trick: integer division vs float division
*/
void program10_type_promotion() {
    cout << "\n=== FAANG: Type Promotion Gotchas ===" << endl;

    // Integer division (truncates!)
    int x = 7, y = 2;
    cout << "7 / 2  (int/int)    = " << x / y           << endl;  // 3 not 3.5!
    cout << "7 / 2  (double)     = " << (double)x / y   << endl;  // 3.5
    cout << "7 / 2  (1.0*)       = " << 1.0 * x / y     << endl;  // 3.5

    // char arithmetic
    char ch = '0';
    cout << "'0' + 5 = '" << (char)(ch + 5) << "' (ASCII " << (int)(ch + 5) << ")" << endl;

    // FAANG: digit extraction
    char digit = '7';
    int value = digit - '0';  // converts char digit to int
    cout << "char '7' - '0' = " << value << endl;

    // FAANG: uppercase ↔ lowercase conversion
    char lower = 'a';
    char upper = lower - 32;         // OR: lower & ~32 (bitwise trick)
    char backLower = upper + 32;     // OR: upper | 32
    cout << "'" << lower << "' to upper: '" << upper    << "'" << endl;
    cout << "'" << upper << "' to lower: '" << backLower << "'" << endl;
}

// ─────────────────────────────────────────────
//  FAANG INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1 (Easy):   What is the size of int in C++?
               → Platform-dependent, but typically 4 bytes on 32/64-bit systems.
                  Guaranteed: at least 16 bits. Use int32_t for fixed 4 bytes.

  Q2 (Easy):   What is the difference between float and double?
               → float: 4 bytes, ~7 significant digits.
                  double: 8 bytes, ~15-16 significant digits.
                  Always prefer double unless memory is a concern.

  Q3 (Medium): What is the difference between int x = 3; and int x{3};?
               → {} (brace initialization) prevents narrowing conversions.
                  int x{3.14} is a compile error; int x = 3.14; just truncates.

  Q4 (Medium): What is the difference between const and constexpr?
               → const: evaluated at runtime (value may not be known at compile time).
                  constexpr: evaluated at compile time (faster, can be used in array sizes).

  Q5 (Hard):   How does integer promotion work in C++?
               → char, short, bool are promoted to int in arithmetic expressions.
                  This can cause surprises: char a=200, b=100; a+b may overflow int.

  Q6 (Hard):   What happens when a signed integer overflows?
               → UNDEFINED BEHAVIOR for signed integers. Never rely on wrap-around.
                  Use long long or detect before overflow.
                  Note: unsigned integer overflow IS defined → wraps around modulo 2^n.

  Q7 (FAANG):  Design a function to safely multiply two integers without overflow.
               Solution:
               bool safeMul(int a, int b, int& res) {
                   long long product = (long long)a * b;
                   if (product > INT_MAX || product < INT_MIN) return false;
                   res = (int)product;
                   return true;
               }

  Q8 (FAANG):  LeetCode 7 - Reverse Integer (uses overflow detection)
               Classic FAANG problem requiring INT_MAX/INT_MIN knowledge.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "========================================" << endl;
    cout << "  TOPIC 2: DATA TYPES & VARIABLES       " << endl;
    cout << "========================================" << endl;

    program1_basic_variables();
    program2_sizes_and_ranges();
    program3_constants();
    program4_type_conversion();
    program5_auto_decltype();
    program6_static_global();
    program7_fixed_width_types();
    program8_modern_initialization();
    program9_overflow_detection();
    program10_type_promotion();

    return 0;
}
