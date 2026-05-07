/*
===============================================================================
  TOPIC 9 FILE 2: WHY int arr[N] IS BAD, VLA, POINTER-ARRAY DUALITY
  09_Arrays_Strings/vla_pointer_duality.cpp
===============================================================================

  COVERS:
  - int arr[n] — Variable Length Arrays (VLA): why they're dangerous
  - Stack overflow from large VLAs
  - Pointer-array duality (decay) — what actually happens
  - int arr[N] vs std::array<int,N> — complete comparison
  - 3D arrays: stack, dynamic, smart pointer approach
  - Array of pointers vs contiguous 2D array
  - Pitfall: sizeof(arr) after decay
  - char arrays: null termination, strncpy dangers
  - std::string vs char array: why always prefer string

===============================================================================
*/

#include <iostream>
#include <array>
#include <vector>
#include <string>
#include <cstring>
#include <memory>
#include <cassert>
#include <stdexcept>
using namespace std;

// ─────────────────────────────────────────────
//  1. WHY int arr[N] with runtime N is BAD (VLA)
// ─────────────────────────────────────────────
/*
  THEORY:
  In C99, Variable Length Arrays (VLA) were added: int arr[n] where n
  is a runtime value. GCC extends this to C++.

  WHY VLAs ARE DANGEROUS:
  1. STACK OVERFLOW: Stack is typically 1-8MB. Large n → program crashes!
     There's NO bounds check, NO error on overflow — just crash/UB.

  2. NOT STANDARD C++: VLA is NOT part of the C++ standard.
     Compiles with GCC (as extension), but:
     - Fails with MSVC (Microsoft compiler)
     - Fails with -std=c++14 -pedantic
     - Production codebases FORBID VLAs (Google C++ Style Guide bans them)

  3. NO RAII: Cannot use constructors/destructors on VLA elements.

  4. CANNOT RETURN: Stack memory is freed when function returns —
     returning a pointer to a VLA is DANGLING POINTER.

  SAFE ALTERNATIVES:
  ✓ std::vector<T>(n):    heap, safe, resizable, RAII
  ✓ std::array<T,N>:      stack, N must be compile-time constant, safe
  ✓ make_unique<T[]>(n):  heap, unique ownership, RAII

  GOOGLE RULE: "Do not use VLAs. Use a std::vector or std::array."
*/

// Bad: VLA (stack, non-standard, dangerous)
// void badVLA(int n) {
//     int arr[n];  // VLA — NOT standard C++!
//     // If n = 1000000, this overflows the stack silently!
// }

// Good: std::vector (heap, safe)
void processData(int n) {
    vector<int> arr(n, 0);   // heap, safe, no overflow, RAII
    for (int i = 0; i < n; i++) arr[i] = i * i;
    cout << "  vector[4]=" << arr[min(4,n-1)] << " (safe heap allocation)\n";
}

// Good: std::array when N is compile-time
template<size_t N>
void processFixed() {
    array<int, N> arr{};   // stack, compile-time size, safe, RAII
    for (size_t i = 0; i < N; i++) arr[i] = (int)(i * i);
    cout << "  array<int," << N << ">[3]=" << arr[min((size_t)3, N-1)] << "\n";
}

void program1_vla_danger() {
    cout << "=== Why int arr[N] (VLA) is Dangerous ===\n";

    // Safe usage — compile-time sizes
    constexpr int SAFE_N = 100;
    int arr1[SAFE_N] = {};     // OK: compile-time constant, goes on stack
    arr1[0] = 42;
    cout << "  int arr1[100]: arr1[0]=" << arr1[0] << " (N=compile-time: OK)\n";

    // sizeof shows array size ONLY if not decayed
    cout << "  sizeof(arr1) = " << sizeof(arr1) << " bytes ("
         << sizeof(arr1)/sizeof(int) << " ints)\n";

    // After decay: sizeof LOSES size info!
    int* ptr = arr1;
    cout << "  sizeof(ptr)  = " << sizeof(ptr) << " bytes "
         << "(just a pointer — SIZE INFO LOST! Always danger in C)\n";

    // Heap alternative
    processData(10);
    processFixed<8>();

    // Stack size danger illustration (without actually overflowing)
    cout << "\n  Stack frame dangers:\n";
    cout << "    Stack size:  ~8MB on most systems\n";
    cout << "    int arr[2000000]: 8MB — will CRASH silently!\n";
    cout << "    VLA int arr[n]:  if user enters n=2000000 → stack overflow\n";
    cout << "    FIX: std::vector<int>(n) — uses heap, no stack risk\n";

    // Smart pointer dynamic array
    int n = 5;
    auto smart = make_unique<int[]>(n);
    for (int i = 0; i < n; i++) smart[i] = i * 10;
    cout << "\n  make_unique<int[]>(5): ";
    for (int i = 0; i < n; i++) cout << smart[i] << " ";
    cout << " (RAII, no manual delete)\n";
}

// ─────────────────────────────────────────────
//  2. Pointer-Array Duality (Decay)
// ─────────────────────────────────────────────
/*
  THEORY:
  In C/C++, arrays DECAY to a pointer to their first element in almost
  all contexts:
    int arr[5] → when passed to function → int* (address of arr[0])

  WHAT IS LOST ON DECAY:
  ✗ Array size (sizeof gives pointer size, not array size)
  ✗ Bounds checking (no range-based-for after decay)

  WHAT REMAINS:
  ✓ The address is still the same (arr == &arr[0])
  ✓ Pointer arithmetic still works: *(arr+i) == arr[i]

  DECAY CONTEXTS:
  • Passing array to function: func(arr) → ptr
  • Assignment: int* p = arr
  • Arithmetic: arr + i
  
  NO DECAY in:
  • sizeof(arr): gives total bytes, not pointer size
  • decltype(arr): gives array type
  • &arr: address of whole array (different type: int(*)[5])
  • template<typename T, int N> func(T (&arr)[N]): array by reference
*/

// Function accepting array by pointer (DECAYED — size lost)
void printDecayed(int* arr, int n) {
    cout << "  printDecayed: sizeof=" << sizeof(arr)
         << " (pointer size only!) n must be passed separately\n";
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
    cout << "\n";
}

// Function accepting array by REFERENCE (NO decay — size known!)
template<size_t N>
void printNoDecay(const int (&arr)[N]) {
    cout << "  printNoDecay: N=" << N << " sizeof=" << sizeof(arr)
         << " (full array size)\n";
    for (int x : arr) cout << x << " ";  // range-based for works!
    cout << "\n";
}

// C++ safe: span (C++20) — size-preserving non-owning view
#include <span>
void printSpan(span<const int> arr) {
    cout << "  std::span: size=" << arr.size() << " data: ";
    for (int x : arr) cout << x << " ";
    cout << "\n";
}

void program2_array_decay() {
    cout << "\n=== Pointer-Array Duality & Decay ===\n";

    int arr[5] = {10, 20, 30, 40, 50};

    // Decay illustration
    cout << "  arr      = " << (void*)arr      << "\n";
    cout << " &arr[0]   = " << (void*)&arr[0]  << " (same address)\n";
    cout << " &arr      = " << (void*)&arr      << " (same address, type int(*)[5])\n";
    cout << "  sizeof(arr) = " << sizeof(arr)   << " bytes (BEFORE decay)\n";
    cout << "\n";

    // Decayed: size info lost
    printDecayed(arr, 5);

    // Template: no decay (array reference)
    printNoDecay(arr);

    // C++20 span: safe, size-aware non-owning view
    printSpan(arr);
    printSpan({arr, 3});  // sub-span of first 3 elements

    // Pointer arithmetic
    cout << "\n  Pointer arithmetic (arr + i == &arr[i]):\n";
    int* p = arr;
    for (int i = 0; i < 5; i++)
        cout << "  *(arr+" << i << ") = " << *(arr+i) << "  arr[" << i << "] = " << arr[i] << "\n";
}

// ─────────────────────────────────────────────
//  3. 3D Arrays: Stack vs Dynamic vs Smart
// ─────────────────────────────────────────────
/*
  THEORY:
  3D arrays in C++:
  
  Stack: int arr[X][Y][Z]
    ✓ Contiguous memory, cache-friendly
    ✗ X,Y,Z must be compile-time constants
    ✗ Stack size limit

  Dynamic (C-style): int*** arr
    ✓ Runtime dimensions
    ✗ Pointer chase for each dimension (cache miss)
    ✗ Verbose manual allocation/deletion

  vector<vector<vector<int>>>:
    ✓ Runtime, safe, RAII
    ✗ Pointer chasing (not contiguous)

  vector<int> with manual index calculation:
    ✓ Contiguous, runtime, RAII, cache-friendly
    ✓ Single allocation
    → PREFERRED for performance-critical code

  Flat index formula: arr[x][y][z] → flat[x*Y*Z + y*Z + z]
*/

struct Array3D {
    int X, Y, Z;
    vector<int> data;

    Array3D(int x, int y, int z) : X(x), Y(y), Z(z), data(x*y*z, 0) {}

    int& at(int x, int y, int z) {
        assert(x < X && y < Y && z < Z);
        return data[x*Y*Z + y*Z + z];
    }
    const int& at(int x, int y, int z) const {
        return data[x*Y*Z + y*Z + z];
    }
};

void program3_3d_arrays() {
    cout << "\n=== 3D Arrays (Stack vs Flat Vector) ===\n";

    // Stack 3D (compile-time dimensions)
    constexpr int X=2, Y=3, Z=4;
    int stack3D[X][Y][Z] = {};
    stack3D[1][2][3] = 99;
    cout << "  Stack 3D [1][2][3] = " << stack3D[1][2][3] << "\n";
    cout << "  Stack 3D total size: " << sizeof(stack3D) << " bytes ("
         << X*Y*Z << " ints)\n";
    cout << "  Is contiguous: YES (stack3D[0][0] to [1][2][3] is one block)\n";

    // Flat vector (contiguous, runtime dimensions)
    Array3D cube(3, 3, 3);
    cube.at(0,0,0) = 1;
    cube.at(1,1,1) = 5;
    cube.at(2,2,2) = 9;
    cout << "\n  Flat vector 3D (3x3x3):\n";
    cout << "  at(0,0,0)=" << cube.at(0,0,0)
         << " at(1,1,1)=" << cube.at(1,1,1)
         << " at(2,2,2)=" << cube.at(2,2,2) << "\n";
    cout << "  Total bytes: " << cube.data.size() * sizeof(int) << "\n";
}

// ─────────────────────────────────────────────
//  4. char Array vs std::string
// ─────────────────────────────────────────────
/*
  THEORY:
  char array (C-string):
  - Null-terminated: {'h','e','l','l','o','\0'}
  - Fixed buffer size — strncpy/strlen must be used carefully
  - No bounds checking → buffer OVERFLOW is a security vulnerability
  - No automatic memory management

  std::string:
  - Heap-allocated (usually), null-terminated internally
  - RAII: auto memory management
  - Full operator support: +, ==, !=, <, >, find, substr
  - Small String Optimization (SSO): short strings stored in-object (no heap)

  RULES:
  • char* argv[] in main: use string(argv[i]) to work safely
  • Interop with C APIs requiring char*: use str.c_str()
  • NEVER modify c_str() result — it's const
  • strncpy(dest, src, sizeof(dest)-1): ALWAYS leave room for '\0'
*/

void program4_char_vs_string() {
    cout << "\n=== char array vs std::string ===\n";

    // char array (C-string)
    char name[20] = "Alice";
    char greeting[50];
    strncpy(greeting, "Hello, ", sizeof(greeting)-1);
    strncat(greeting, name, sizeof(greeting)-strlen(greeting)-1);
    cout << "  char array: " << greeting << "\n";
    cout << "  strlen: " << strlen(greeting) << "\n";

    // Buffer overflow risk
    char small[5];
    // strcpy(small, "toolongstring");  // OVERFLOW! UB
    strncpy(small, "toolongstring", sizeof(small)-1);
    small[sizeof(small)-1] = '\0';  // ensure null terminator
    cout << "  strncpy into small[5]: \"" << small << "\" (truncated, safe)\n";

    // Null terminator importance
    char noNull[3] = {'A', 'B', 'C'};  // NO null terminator!
    // cout << noNull;  // UB: reads past end until '\0' found somewhere
    cout << "  char without null: DANGEROUS (printing would cause UB)\n";

    // std::string — always safer
    string s1 = "Alice";
    string s2 = "Hello, " + s1;
    cout << "\n  std::string: " << s2 << "\n";
    cout << "  s2.length() = " << s2.length() << "\n";
    cout << "  s2.find(\"Alice\") at pos " << s2.find("Alice") << "\n";
    cout << "  s2.substr(7) = \"" << s2.substr(7) << "\"\n";

    // C interop: c_str()
    const char* cptr = s2.c_str();  // pointer valid as long as s2 not modified
    cout << "  c_str() for C API: " << cptr << "\n";

    // Small String Optimization
    string shortStr = "hi";   // likely stored IN the string object (no heap)
    string longStr(100, 'x'); // definitely on heap
    cout << "\n  SSO: short strings often avoid heap allocation entirely\n";
    cout << "  sizeof(string) = " << sizeof(string) << " bytes (object size)\n";
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: Why is int arr[n] (VLA) bad in C++?
      → Not part of C++ standard.
        No bounds check — stack overflow crashes silently.
        Cannot use constructors on VLA elements.
        Google C++ Style Guide explicitly forbids VLAs.
        USE: std::vector<int>(n) for heap, std::array<int,N> for stack.

  Q2: What is array decay and what information is lost?
      → Array name decays to pointer to first element in most contexts.
        LOST: size information (sizeof now returns pointer size, not array).
        PRESERVED: address remains the same.
        FIX: pass by template reference (T (&arr)[N]) or use std::span.

  Q3: What is the flat index formula for a 3D array arr[X][Y][Z]?
      → flat_index = x*Y*Z + y*Z + z
        This maps 3D indices to a single contiguous 1D array.
        Benefits over int***: single allocation, cache-friendly, no pointer chase.

  Q4: Why is strncpy safer than strcpy but STILL dangerous?
      → strncpy does NOT guarantee null termination if src >= dest size.
        Always: strncpy(dest, src, N-1); dest[N-1] = '\0';
        Even better: use std::string.

  Q5: What is sizeof an array vs sizeof a pointer?
      → sizeof(int arr[5])  = 20 (5 * 4 bytes) — full array size
        sizeof(int* ptr)     = 8 (pointer size on 64-bit) — NO size info
        This is why passing arrays to functions requires a separate size param.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=====================================================\n";
    cout << "  TOPIC 9 FILE 2: VLA dangers, Pointer Decay        \n";
    cout << "  int arr[n] bad, 3D arrays, char vs string         \n";
    cout << "=====================================================\n\n";

    program1_vla_danger();
    program2_array_decay();
    program3_3d_arrays();
    program4_char_vs_string();

    return 0;
}
