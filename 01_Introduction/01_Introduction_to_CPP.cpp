/*
===============================================================================
  TOPIC 1: INTRODUCTION TO C++
===============================================================================

  THEORY:
  -------
  C++ is a general-purpose, compiled, statically-typed programming language
  created by Bjarne Stroustrup in 1979 as an extension of C.
  
  Key Features:
  - Object-Oriented Programming (OOP): Classes, objects, inheritance, etc.
  - Compiled Language: Source code → (compiler) → machine code
  - Statically Typed: Types must be declared at compile time
  - High Performance: Closest to hardware among high-level languages
  - Standard Template Library (STL): Pre-built data structures & algorithms
  - Memory Management: Manual (new/delete) + RAII/smart pointers
  - Multi-Paradigm: Supports procedural, OOP, generic, functional programming

  C++ Program Structure:
  ┌─────────────────────────────────────────┐
  │  #include <iostream>   // Header        │
  │  using namespace std;  // Namespace     │
  │                                         │
  │  int main() {          // Entry point   │
  │      // statements     // Body          │
  │      return 0;         // Return code   │
  │  }                                      │
  └─────────────────────────────────────────┘

  Compilation Process:
  Source Code (.cpp)
    ↓ Preprocessor (handles # directives)
  Preprocessed Code
    ↓ Compiler (g++ / clang++)
  Object Code (.o)
    ↓ Linker (links libraries)
  Executable (.out / .exe)

  How to compile and run:
    g++ -std=c++17 -O2 program.cpp -o program
    ./program

  Standards: C++98 → C++03 → C++11 → C++14 → C++17 → C++20 → C++23

===============================================================================
*/

#include <iostream>   // For input/output (cin, cout)
#include <string>     // For string type
#include <cstdlib>    // For system functions
using namespace std;  // Allows using cout instead of std::cout

// ─────────────────────────────────────────────
//  PROGRAM 1 (BASIC): Classic "Hello, World!"
// ─────────────────────────────────────────────
/*
   Concepts: #include, main(), cout, endl, return 0
   Every C++ program must have exactly one main() function.
   Return 0 signals success to the OS.
*/
void program1_hello_world() {
    cout << "Hello, World!" << endl;
    cout << "Welcome to C++ Programming!" << "\n";
    // "\n" is faster than endl (endl flushes the buffer)
}

// ─────────────────────────────────────────────
//  PROGRAM 2 (BASIC): Comments & Structure
// ─────────────────────────────────────────────
/*
   Single-line: // comment
   Multi-line:  block comment syntax (nested block comments not allowed)
   Documentation: /// (Doxygen style)
   
   Preprocessor directives start with #:
   #include  - includes header file
   #define   - macro definition
   #pragma   - compiler-specific instruction
   #ifdef    - conditional compilation
*/
void program2_structure() {
    // This is a single-line comment

    /*
       This is a
       multi-line comment
    */

    cout << "C++ has single-line and multi-line comments" << endl;

    #define MACRO_PI 3.14159265358979  // macro constant (renamed to avoid collision)
    cout << "Value of MACRO_PI (macro): " << MACRO_PI << endl;
}

// ─────────────────────────────────────────────
//  PROGRAM 3 (MEDIUM): Namespaces
// ─────────────────────────────────────────────
/*
   Namespaces avoid name collisions in large projects.
   std:: is the standard library namespace.
   
   Instead of "using namespace std;" (pollutes global namespace),
   prefer std:: prefix in professional code (FAANG style).
*/
namespace Geometry {
    double circleArea(double r) {
        const double PI = 3.14159265358979;
        return PI * r * r;
    }
}

namespace Physics {
    double circleArea(double r) {
        // Different implementation in different namespace
        return 3.14 * r * r;
    }
}

void program3_namespaces() {
    // Disambiguate with namespace::
    cout << "Geometry circle area (r=5): " << Geometry::circleArea(5) << endl;
    cout << "Physics  circle area (r=5): " << Physics::circleArea(5)  << endl;
}

// ─────────────────────────────────────────────
//  PROGRAM 4 (MEDIUM): Header Files & #include
// ─────────────────────────────────────────────
/*
   Standard Headers (C++):
   <iostream>   - cin, cout, cerr
   <string>     - std::string
   <vector>     - std::vector
   <algorithm>  - sort, find, min, max
   <cmath>      - sqrt, pow, sin, cos
   <climits>    - INT_MAX, INT_MIN
   <cstdio>     - printf, scanf (C-style)
   <cassert>    - assert()
   
   #include <file>   → looks in system directories
   #include "file"   → looks in current directory first
*/
#include <cmath>
#include <climits>

void program4_headers() {
    cout << "sqrt(144) = " << sqrt(144) << endl;
    cout << "INT_MAX   = " << INT_MAX   << endl;
    cout << "INT_MIN   = " << INT_MIN   << endl;
}

// ─────────────────────────────────────────────
//  PROGRAM 5 (MEDIUM): Functions - Declaration, Definition, Calling
// ─────────────────────────────────────────────
/*
   Function Anatomy:
   returnType functionName(paramType param1, paramType param2) {
       // body
       return value;
   }
   
   void = no return value
   Functions must be declared before use (or declared first, defined later)
*/

// Forward declaration (prototype)
int add(int a, int b);
double multiply(double a, double b);

void program5_functions() {
    cout << "add(3, 7)       = " << add(3, 7)           << endl;
    cout << "multiply(2.5,4) = " << multiply(2.5, 4.0)  << endl;
}

int add(int a, int b) {
    return a + b;
}

double multiply(double a, double b) {
    return a * b;
}

// ─────────────────────────────────────────────
//  PROGRAM 6 (HARD / FAANG): Compilation Flags & Competitive Setup
// ─────────────────────────────────────────────
/*
   FAANG engineers and competitive programmers use:

   Compilation flags:
   -std=c++17       → Use C++17 standard
   -O2              → Optimize for speed
   -Wall -Wextra   → Enable all warnings
   -g               → Debug symbols
   -fsanitize=address,undefined  → Find memory/UB bugs

   Fast I/O Template (used in competitive programming & FAANG interviews):
   ios_base::sync_with_stdio(false);
   cin.tie(NULL);
   
   This decouples C and C++ I/O streams → much faster for large input

   Standard Template:
   #include <bits/stdc++.h>  // includes EVERYTHING (non-standard, GCC only)
   using namespace std;
   
   int main(){
       ios_base::sync_with_stdio(false);
       cin.tie(NULL);
       // your code
       return 0;
   }
   
   NOTE: bits/stdc++.h is NOT available on MSVC/Clang bare installations.
   For portability, include only what you need.
*/

void program6_fast_io_demo() {
    // Demonstrate fast I/O setup concept
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    cout << "Fast I/O enabled!" << endl;
    cout << "This setup can speed up I/O by 10-100x for large data." << endl;
}

// ─────────────────────────────────────────────
//  PROGRAM 7 (HARD / FAANG): Undefined Behavior Awareness
// ─────────────────────────────────────────────
/*
   Undefined Behavior (UB) - Most important C++ concept for interviews!
   
   Common UB examples:
   1. Signed integer overflow:       int x = INT_MAX + 1;   // UB
   2. Out-of-bounds array access:    int a[5]; a[10] = 1;   // UB
   3. Dereferencing null pointer:    int* p = nullptr; *p;  // UB
   4. Use after free:                delete p; *p = 1;      // UB
   5. Reading uninitialized var:     int x; cout << x;      // UB
   6. Double free:                   delete p; delete p;    // UB
   7. Data race (threading)                                  // UB
   
   FAANG Interview Tip: Always initialize variables, check array bounds,
   check pointers before dereferencing.
*/
void program7_undefined_behavior() {
    // SAFE: Initialize before use
    int x = 0;
    cout << "Initialized x = " << x << endl;

    // SAFE: Check bounds before access
    int arr[5] = {1, 2, 3, 4, 5};
    int index = 3;
    if (index >= 0 && index < 5) {
        cout << "arr[" << index << "] = " << arr[index] << endl;
    }

    // SAFE: Check pointer before dereference
    int* ptr = nullptr;
    if (ptr != nullptr) {
        cout << *ptr << endl;
    } else {
        cout << "Pointer is null, skipping dereference." << endl;
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 8 (FAANG LEVEL): RAII - Resource Acquisition Is Initialization
// ─────────────────────────────────────────────
/*
   RAII is one of the most important C++ idioms.
   Resource (memory, file, lock) is tied to object lifetime.
   Constructor acquires → Destructor releases (automatically!)
   
   This prevents resource leaks and is the foundation of:
   - Smart pointers (unique_ptr, shared_ptr)
   - std::lock_guard
   - std::fstream (closes file automatically)
   
   FAANG interview: "How do you prevent memory leaks in C++?"
   Answer: RAII / Smart Pointers
*/
#include <memory>  // for smart pointers

class Resource {
public:
    Resource(int id) : id_(id) {
        cout << "Resource " << id_ << " acquired" << endl;
    }
    ~Resource() {
        cout << "Resource " << id_ << " released (RAII)" << endl;
    }
    void use() {
        cout << "Using resource " << id_ << endl;
    }
private:
    int id_;
};

void program8_raii() {
    cout << "\n--- RAII Demo ---" << endl;
    {
        Resource r1(1);  // acquired
        r1.use();
    }  // r1 goes out of scope → destructor called automatically → released

    cout << "\n--- Smart Pointer Demo ---" << endl;
    {
        auto ptr = make_unique<Resource>(2);  // unique_ptr (C++14+)
        ptr->use();
    }  // ptr goes out of scope → memory freed automatically
}

// ─────────────────────────────────────────────
//  FAANG PRACTICE QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1 (Easy):   What does "return 0" in main() signify?
               → Signals successful program termination to the OS (exit code 0).
               Non-zero return codes typically indicate errors.

  Q2 (Easy):   What is the difference between #include <> and #include ""?
               → <> searches system/standard library directories.
                  "" searches current directory first, then system dirs.

  Q3 (Medium): What is the difference between endl and "\n"?
               → endl outputs '\n' AND flushes the output buffer (slower).
                  "\n" only outputs the newline character (faster).
                  Prefer "\n" in performance-critical code.

  Q4 (Medium): What is a namespace and why is it needed?
               → Namespaces encapsulate identifiers to avoid naming conflicts.
                  E.g., std::cout vs a user-defined cout in a game engine.

  Q5 (Hard):   Why should we avoid "using namespace std;" in header files?
               → It pollutes the global namespace for EVERY file that includes
                  the header, potentially causing unexpected name collisions.
                  Always use std:: prefix in headers.

  Q6 (Hard):   What is Undefined Behavior in C++? Give 3 examples.
               → UB = program behavior not defined by the C++ standard.
                  The compiler may do ANYTHING (crash, produce wrong results, etc.)
                  Examples:
                  1. Signed integer overflow (INT_MAX + 1)
                  2. Out-of-bounds array access
                  3. Dereferencing a null or dangling pointer

  Q7 (FAANG):  What is RAII and how do smart pointers use it?
               → Resource Acquisition Is Initialization.
                  Resources are tied to object lifetimes.
                  unique_ptr/shared_ptr automatically free memory when they
                  go out of scope (destructor called), preventing memory leaks.

  Q8 (FAANG):  How does the C++ compilation pipeline work?
               → Preprocessing → Compilation → Assembly → Linking
                  1. Preprocessor: handles #include, #define, #ifdef
                  2. Compiler: translates to assembly
                  3. Assembler: assembly → object code (.o)
                  4. Linker: combines .o files + libraries → executable
*/

// ─────────────────────────────────────────────
//  MAIN FUNCTION
// ─────────────────────────────────────────────
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "========================================" << endl;
    cout << "  TOPIC 1: INTRODUCTION TO C++         " << endl;
    cout << "========================================" << endl;

    cout << "\n--- Program 1: Hello World ---" << endl;
    program1_hello_world();

    cout << "\n--- Program 2: Comments & Macros ---" << endl;
    program2_structure();

    cout << "\n--- Program 3: Namespaces ---" << endl;
    program3_namespaces();

    cout << "\n--- Program 4: Headers & Math ---" << endl;
    program4_headers();

    cout << "\n--- Program 5: Functions ---" << endl;
    program5_functions();

    cout << "\n--- Program 6: Fast I/O Setup ---" << endl;
    program6_fast_io_demo();

    cout << "\n--- Program 7: Safe Practices (avoiding UB) ---" << endl;
    program7_undefined_behavior();

    program8_raii();

    return 0;
}
