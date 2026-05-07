/*
===============================================================================
  TOPIC 10 FILE 2: VOID PTR, DOUBLE PTR, FUNCTION PTR — DEEP DIVE
  10_Pointers_References/void_double_fn_ptr.cpp
===============================================================================

  COVERS:
  - void* pointer: type erasure, generic C APIs, casting rules
  - double pointer (int**): pointer-to-pointer, why/when used
  - Array of pointers vs pointer to array
  - Function pointers: syntax, callbacks, typedef/using
  - const correctness with pointers (4 combinations)
  - nullptr vs NULL differences (type safety)
  - Pointer decay: why arrays are "dangerous" C-style
  - Near/far pointers (historical), restrict (C99 hint)
  - Placement new pointer tricks

===============================================================================
*/

#include <iostream>
#include <cstring>
#include <cstdlib>
#include <cassert>
#include <functional>
using namespace std;

// ─────────────────────────────────────────────
//  1. void* — Generic Pointer (Type Erasure)
// ─────────────────────────────────────────────
/*
  THEORY:
  void* ("void pointer") can hold the ADDRESS of any type.
  Cannot be DEREFERENCED directly — must cast first.
  
  WHY IT EXISTS:
  • C-style generic APIs: malloc, memcpy, qsort return/accept void*
  • Pre-template era: single function handling multiple types
  • Low-level memory APIs: passing type-erased data across ABI boundaries
  
  MODERN C++ ALTERNATIVES:
  • std::any:         type-safe, heap-allocated for large types
  • std::variant:     type-safe union of known types
  • templates:        zero-cost abstraction, compile-time polymorphism
  • void*:            still needed for C interop and allocators
  
  KEY RULES:
  ✓ Any pointer → void*: implicit conversion
  ✗ void* → typed ptr:   explicit cast required
  ✗ void* arithmetic:    ILLEGAL in C++ (legal in GCC extension)
  ✗ delete void*:        UNDEFINED BEHAVIOR
*/

// Generic swap using void*
void genericSwap(void* a, void* b, size_t size) {
    // Allocate temp buffer on stack using VLA-like trick (or alloca)
    char temp[256];
    assert(size <= 256);
    memcpy(temp, a,    size);
    memcpy(a,    b,    size);
    memcpy(b,    temp, size);
}

// Generic print: type-erased callback
void printGeneric(const void* data, const char* type) {
    if (strcmp(type, "int") == 0)
        cout << "  (int) " << *static_cast<const int*>(data) << "\n";
    else if (strcmp(type, "double") == 0)
        cout << "  (double) " << *static_cast<const double*>(data) << "\n";
    else if (strcmp(type, "char*") == 0)
        cout << "  (char*) " << static_cast<const char*>(data) << "\n";
}

// Simulated malloc-style allocator (void* return)
void* myAlloc(size_t bytes) {
    return ::operator new(bytes);  // raw allocation, no constructor
}
void myFree(void* ptr) {
    ::operator delete(ptr);
}

void program1_void_ptr() {
    cout << "=== void* — Generic Pointer ===\n";

    // Any pointer → void* (implicit)
    int    i   = 42;
    double d   = 3.14;
    char   str[] = "hello";

    void* vp = &i;                           // int* → void* (implicit)
    int* ip = static_cast<int*>(vp);         // void* → int* (explicit cast)
    cout << "  void* → cast back: " << *ip << "\n";

    // Generic swap
    int x = 10, y = 20;
    genericSwap(&x, &y, sizeof(int));
    cout << "  genericSwap(int): x=" << x << " y=" << y << "\n";

    double a = 1.1, b = 2.2;
    genericSwap(&a, &b, sizeof(double));
    cout << "  genericSwap(double): a=" << a << " b=" << b << "\n";

    // Generic print
    printGeneric(&i, "int");
    printGeneric(&d, "double");
    printGeneric(str, "char*");

    // Custom allocator (void* style)
    void* raw = myAlloc(sizeof(int) * 5);
    int* arr = static_cast<int*>(raw);
    for (int k = 0; k < 5; k++) arr[k] = k * 10;
    cout << "  myAlloc array: ";
    for (int k = 0; k < 5; k++) cout << arr[k] << " ";
    cout << "\n";
    myFree(raw);  // not delete arr! delete on void* = UB

    // DANGER: arithmetic on void* is UB in C++
    // void* vp2 = &i;
    // vp2++;  // ERROR in C++ (GCC extension allows it sadly)
    cout << "  [void* arithmetic is ILLEGAL in C++]\n";
}

// ─────────────────────────────────────────────
//  2. Double Pointer (int**) — When & Why
// ─────────────────────────────────────────────
/*
  THEORY:
  int** = pointer to a pointer to int.
  
  USE CASES:
  1. Modify a pointer inside a function (pass-by-pointer-to-pointer)
  2. 2D dynamic arrays (array of row pointers)
  3. argv in main (char** argv = pointer to array of char*)
  4. Linked list node modification: Node** head

  KEY INSIGHT:
  In C, to modify a pointer inside a function, you must pass **:
      void reset(int** p) { *p = nullptr; }
  
  In C++, pass by REFERENCE to pointer is cleaner:
      void reset(int*& p) { p = nullptr; }
  
  Both work. The reference version is safer (can't be null).
*/

// ❌ Wrong: pass by value — doesn't reset caller's pointer
void resetWrong(int* p) {
    delete[] p;
    p = nullptr;  // modifies LOCAL copy of pointer — caller sees dangling ptr!
}

// ✓ C-style: pass pointer-to-pointer
void resetCStyle(int** pp) {
    delete[] *pp;
    *pp = nullptr;
}

// ✓ C++ style: pass pointer by reference (preferred)
void resetCPPStyle(int*& p) {
    delete[] p;
    p = nullptr;
}

// Double pointer for 2D dynamic array
int** create2DArray(int rows, int cols) {
    int** mat = new int*[rows];     // array of row-pointers
    for (int i = 0; i < rows; i++) {
        mat[i] = new int[cols]();   // each row separately allocated
    }
    return mat;
}

void delete2DArray(int** mat, int rows) {
    for (int i = 0; i < rows; i++) delete[] mat[i];
    delete[] mat;
}

void program2_double_ptr() {
    cout << "\n=== Double Pointer (int**) ===\n";

    // 1. Modify pointer inside function
    int* p1 = new int[5];
    cout << "  Before reset: p1=" << (void*)p1 << "\n";
    resetCStyle(&p1);             // C-style
    cout << "  After resetCStyle: p1=" << (void*)p1 << " (nullptr)\n";

    int* p2 = new int[5];
    cout << "  Before reset: p2=" << (void*)p2 << "\n";
    resetCPPStyle(p2);            // C++ reference (preferred)
    cout << "  After resetCPPStyle: p2=" << (void*)p2 << " (nullptr)\n";

    // 2. 2D dynamic array via double pointer
    cout << "\n  2D Dynamic Array (int**):\n";
    int rows = 3, cols = 4;
    int** mat = create2DArray(rows, cols);
    int val = 1;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            mat[i][j] = val++;

    for (int i = 0; i < rows; i++) {
        cout << "    Row " << i << ": ";
        for (int j = 0; j < cols; j++) cout << mat[i][j] << " ";
        cout << "\n";
    }
    delete2DArray(mat, rows);

    // 3. argv illustration
    cout << "\n  argv is char** = pointer to array of char* strings\n";
    const char* args[] = {"program", "--verbose", "--output=file.txt", nullptr};
    char** argv = const_cast<char**>(args);  // illustrative
    for (int i = 0; argv[i] != nullptr; i++)
        cout << "  argv[" << i << "] = " << argv[i] << "\n";

    // 4. Triple pointer (rare but exists in OS/driver code)
    int baseVal = 99;
    int*  p   = &baseVal;
    int** pp  = &p;
    int*** ppp = &pp;
    cout << "\n  Triple pointer: ***ppp = " << ***ppp << "\n";
}

// ─────────────────────────────────────────────
//  3. Function Pointers & Callbacks
// ─────────────────────────────────────────────
/*
  THEORY:
  A function pointer holds the ADDRESS of a function.
  Enables: callbacks, strategy pattern (C-style), jump tables.

  Syntax (confusingly unlike other types):
    int (*fp)(int, int);              // pointer to function (int,int)->int
    typedef int (*FuncPtr)(int,int);  // C-style typedef (readable)
    using FuncPtr = int(*)(int,int);  // C++11 using alias (preferred)

  In C++, prefer:
    std::function<int(int,int)>  — type-erased, captures lambdas
    auto with lambda             — zero overhead
    Function pointer             — when you NEED C-interop or no captures

  OVERHEAD:
  Function pointer: one indirect call (slightly slower than direct)
  std::function:    heap allocation + virtual dispatch for captures
  Template + lambda: ZERO overhead (inlined at compile time)
*/

// Raw function (can take its address)
int add(int a, int b) { return a + b; }
int sub(int a, int b) { return a - b; }
int mul(int a, int b) { return a * b; }

// C-style qsort comparator (requires function pointer)
int compareDesc(const void* a, const void* b) {
    return (*(int*)b) - (*(int*)a);
}

// Function accepting callback
using BinaryOp = int(*)(int, int);

int applyOp(int x, int y, BinaryOp op) {
    return op(x, y);
}

// Jump table (array of function pointers — O(1) dispatch)
BinaryOp jumpTable[] = { add, sub, mul };

void program3_function_ptr() {
    cout << "\n=== Function Pointers & Callbacks ===\n";

    // Basic function pointer
    BinaryOp fp = add;
    cout << "  fp(3,4) = " << fp(3, 4) << "\n";
    fp = sub;
    cout << "  fp(10,4) = " << fp(10, 4) << "\n";

    // Callback
    cout << "  applyOp(10,3,mul) = " << applyOp(10, 3, mul) << "\n";

    // Jump table
    int ops[] = {0, 1, 2};
    const char* names[] = {"add", "sub", "mul"};
    for (int op : ops)
        cout << "  jumpTable[" << op << "](5,3) = "
             << jumpTable[op](5, 3) << " (" << names[op] << ")\n";

    // C-style qsort with function pointer
    int data[] = {5, 2, 8, 1, 9, 3};
    qsort(data, 6, sizeof(int), compareDesc);
    cout << "  qsort desc: ";
    for (int x : data) cout << x << " ";
    cout << "\n";

    // Modern: std::function (type-erased, works with lambdas)
    function<int(int,int)> fn = [](int a, int b) { return a + b; };
    cout << "  std::function lambda: fn(7,8) = " << fn(7, 8) << "\n";
    fn = add;  // also works with raw function pointer
    cout << "  std::function fn=add: fn(7,8) = " << fn(7, 8) << "\n";

    // Template + lambda: zero overhead
    auto tpl = [](int a, int b, auto op) { return op(a, b); };
    cout << "  Template lambda: tpl(10,5,sub) = " << tpl(10, 5, sub) << "\n";
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: When would you use void* in modern C++?
      → Primarily for: C interop (malloc, memcpy, callbacks), raw allocator
        interfaces (operator new), serialization/deserialization buffers.
        Avoid for new C++ code — use templates or std::any instead.

  Q2: What is the difference between int** and int*&?
      → int**:  pass pointer-to-pointer (C-style). Can be null.
        int*&:  reference to pointer (C++ style). Cannot be null.
        Both allow modifying the caller's pointer. Prefer int*& in C++.

  Q3: Why is deleting a void* undefined behavior?
      → The compiler doesn't know the TYPE, so it can't call the destructor.
        Objects with non-trivial destructors will have their destructor
        SKIPPED → resource leaks. Always delete the typed pointer.

  Q4: What is a function pointer vs std::function?
      → Function pointer: raw address, no captures, no heap allocation.
        std::function: type-erased wrapper, CAN hold lambdas with captures,
        but incurs heap allocation + virtual dispatch overhead.
        For performance-critical callbacks: use templates (zero overhead).

  Q5: What is a jump table and why is it O(1)?
      → An array of function pointers indexed by a value (e.g., opcode).
        Dispatch: jumpTable[opcode](args) — ONE array lookup + ONE call.
        Used in: interpreters, state machines, protocol decoders.
        vs switch: switch may compile to jump table too, but jump table
        is explicit and guaranteed O(1) regardless of case count.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=====================================================\n";
    cout << "  TOPIC 10 FILE 2: void*, double ptr, fn pointers  \n";
    cout << "  Type Erasure, Double Pointer patterns,            \n";
    cout << "  Callbacks, Jump Tables, std::function             \n";
    cout << "=====================================================\n\n";

    program1_void_ptr();
    program2_double_ptr();
    program3_function_ptr();

    return 0;
}
