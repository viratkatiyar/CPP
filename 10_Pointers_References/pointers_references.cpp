/*
===============================================================================
  TOPIC 10: POINTERS & REFERENCES IN C++
  Folder: 10_Pointers_References/
===============================================================================

  THEORY — POINTERS:
  ─────────────────────────────────────────────────────────────────
  A pointer is a variable that holds the MEMORY ADDRESS of another variable.

  Declaration:
    int* p;             // pointer to int (uninitialized — DANGEROUS!)
    int* p = nullptr;   // pointer to int, initialized to null (SAFE)
    int* p = &variable; // pointer to variable

  Operators:
    &  → address-of: gets address of a variable   (&x returns int*)
    *  → dereference: gets value at address         (*p returns int)

  Pointer Arithmetic:
    p + 1   → advances by sizeof(*p) bytes (not 1 byte!)
    p++     → moves to next element
    p[i]    → same as *(p + i)
    p2 - p1 → number of elements between two pointers (ptrdiff_t)

  POINTER TYPES:
  ┌──────────────────────┬────────────────────────────────────────┐
  │ Declaration          │ Meaning                                │
  ├──────────────────────┼────────────────────────────────────────┤
  │ int* p               │ pointer to int                        │
  │ const int* p         │ pointer to const int (can't modify *p)│
  │ int* const p         │ const pointer (can't move p)          │
  │ const int* const p   │ both const                            │
  │ int** pp             │ pointer to pointer                    │
  │ void* p              │ generic pointer (no type info)        │
  │ int (*fp)(int,int)   │ function pointer                      │
  │ nullptr              │ null pointer (type-safe, C++11)       │
  └──────────────────────┴────────────────────────────────────────┘

  Read right-to-left for declarations:
  const int* p  → p is a pointer to (const int)  — data constant
  int* const p  → p is a const pointer to int    — pointer constant

  THEORY — REFERENCES:
  ─────────────────────────────────────────────────────────────────
  A reference is an ALIAS for another variable.
  
  Key differences from pointers:
  ┌────────────────────┬─────────────────┬────────────────────────┐
  │ Feature            │ Pointer         │ Reference              │
  ├────────────────────┼─────────────────┼────────────────────────┤
  │ Can be null?       │ Yes             │ No (must bind at init) │
  │ Can be reassigned? │ Yes             │ No (bound for life)    │
  │ Needs dereference? │ Yes (*p, p=&x)  │ No (transparent)       │
  │ Arithmetic?        │ Yes             │ No                     │
  │ Use case           │ Nullable, arrays│ Aliases, parameters    │
  └────────────────────┴─────────────────┴────────────────────────┘

  LVALUE vs RVALUE REFERENCES (C++11):
  Lvalue: has identity, can take address — exists beyond expression
  Rvalue: temporary, no permanent address — exists only in expression
  
  int& lr  = x;   // lvalue reference — binds to lvalue only
  int&& rr = 5;   // rvalue reference — binds to rvalue (temporary)
  
  Rvalue references enable MOVE SEMANTICS (covered in OOP topic).

  POINTER SAFETY RULES (Google Style):
  1. Always initialize pointers (to nullptr if not to a value)
  2. Check for null before dereferencing
  3. Never use a pointer after the pointed-to object is destroyed
  4. Prefer references to pointers when null is not valid
  5. Prefer smart pointers over raw pointers for ownership
  6. Prefer std::span or std::array over raw array + pointer

===============================================================================
*/

#include <iostream>
#include <string>
#include <vector>
#include <array>
#include <memory>
using namespace std;

// ─────────────────────────────────────────────
//  PROGRAM 1 (BASIC): Pointer Fundamentals
// ─────────────────────────────────────────────
void program1_pointer_basics() {
    cout << "=== Pointer Fundamentals ===\n";

    int x = 42;
    int* p = &x;  // p holds address of x

    cout << "x          = " << x           << "\n";     // value of x
    cout << "&x (addr)  = " << &x          << "\n";     // address of x
    cout << "p (ptr)    = " << p           << "\n";     // address stored in p
    cout << "*p (deref) = " << *p          << "\n";     // value at that address
    cout << "sizeof(p)  = " << sizeof(p)   << " bytes\n"; // 8 bytes on 64-bit

    // Modify via pointer
    *p = 100;
    cout << "After *p=100, x = " << x << "\n";  // x is now 100

    // Pointer to pointer
    int** pp = &p;
    cout << "**pp       = " << **pp        << "\n";     // 100

    // Null pointer
    int* nullPtr = nullptr;
    if (nullPtr == nullptr) {
        cout << "nullPtr is null — safe not to dereference\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 2 (BASIC): const Pointers
// ─────────────────────────────────────────────
void program2_const_pointers() {
    cout << "\n=== const Pointers ===\n";

    int a = 10, b = 20;

    // Pointer to const: cannot change *p, can change p
    const int* ptr1 = &a;
    cout << "const int* ptr1 = *" << *ptr1 << "\n";
    // *ptr1 = 99;  // ERROR: cannot modify const data
    ptr1 = &b;      // OK: can move pointer
    cout << "After ptr1=&b:   *ptr1 = " << *ptr1 << "\n";

    // Const pointer: can change *p, cannot change p
    int* const ptr2 = &a;
    *ptr2 = 99;     // OK: can modify data
    cout << "int* const ptr2: a = " << a << "\n";
    // ptr2 = &b;   // ERROR: cannot move const pointer

    // Const pointer to const: neither
    const int* const ptr3 = &a;
    cout << "const int* const: *ptr3 = " << *ptr3 << "\n";
    // *ptr3 = 1;   // ERROR
    // ptr3 = &b;   // ERROR

    // Mnemonic: read right to left
    // const int* p → p is a pointer-to(const int) — data is const
    // int* const p → p is a const pointer-to(int) — pointer is const
}

// ─────────────────────────────────────────────
//  PROGRAM 3 (BASIC): References
// ─────────────────────────────────────────────
void program3_references() {
    cout << "\n=== References ===\n";

    int x = 10;
    int& ref = x;   // ref is an alias for x

    cout << "x    = " << x   << "\n";
    cout << "ref  = " << ref << "\n";

    ref = 99;  // modifies x directly
    cout << "After ref=99: x = " << x << "\n";

    cout << "&x   = " << &x   << "\n";
    cout << "&ref = " << &ref << "\n";  // same address as x!

    // Reference must be initialized at declaration
    // int& badRef;  // ERROR: must bind on declaration

    // Cannot rebind a reference (unlike pointer)
    int y = 200;
    ref = y;  // does NOT rebind; copies y into x
    cout << "After ref=y(200): x=" << x << " y=" << y << " (ref still aliases x)\n";

    // Swap using references
    auto swapRef = [](int& a, int& b) {
        int temp = a; a = b; b = temp;
    };
    int u = 5, v = 8;
    swapRef(u, v);
    cout << "After swap: u=" << u << " v=" << v << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 4 (MEDIUM): Pointer Arithmetic
// ─────────────────────────────────────────────
void program4_pointer_arithmetic() {
    cout << "\n=== Pointer Arithmetic ===\n";

    int arr[] = {10, 20, 30, 40, 50};
    int* p = arr;  // points to arr[0]

    cout << "Array traversal via pointer:\n";
    for (int i = 0; i < 5; i++) {
        cout << "  p+" << i << " = " << *(p + i) << "  (addr: " << (p+i) << ")\n";
    }

    // ++ moves by sizeof(int) = 4 bytes
    cout << "\np++ traversal:\n";
    while (p < arr + 5) {
        cout << *p << " ";
        p++;
    }
    cout << "\n";

    // Pointer subtraction = number of elements between
    int* first = arr;
    int* last  = arr + 4;
    ptrdiff_t dist = last - first;
    cout << "Distance first to last: " << dist << " elements\n";

    // Using pointers with 2D arrays (row-major)
    int matrix[3][4] = {{1,2,3,4},{5,6,7,8},{9,10,11,12}};
    int* mp = &matrix[0][0];
    cout << "Flat traversal of 3×4 matrix:\n";
    for (int i = 0; i < 12; i++) {
        cout << *(mp + i) << " ";
        if ((i + 1) % 4 == 0) cout << "\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 5 (MEDIUM): Pointers & Functions
// ─────────────────────────────────────────────

// Allocate array on heap, caller owns it
int* createArray(int size, int initialValue) {
    int* arr = new int[size];
    fill(arr, arr + size, initialValue);
    return arr;
}

// Takes pointer to modify caller's pointer
void resetPointer(int** pp) {
    delete *pp;
    *pp = nullptr;
}

// Function pointer: pointer that points to a function
using MathFunc = double(*)(double, double);  // type alias

double divFunc(double a, double b) { return (b != 0) ? a / b : 0; }
double modFunc(double a, double b) { return fmod(a, b); }

void program5_pointers_functions() {
    cout << "\n=== Pointers & Functions ===\n";

    // Heap array returned from function
    int* arr = createArray(5, 42);
    cout << "Heap array: ";
    for (int i = 0; i < 5; i++) cout << arr[i] << " ";
    cout << "\n";

    // Double pointer: reset caller's pointer to null
    cout << "Before reset: arr=" << arr << "\n";
    resetPointer(&arr);  // Sets arr = nullptr, deletes memory
    cout << "After reset:  arr=" << arr << " (nullptr)\n";

    // Function pointer array (dispatch table)
    MathFunc ops[] = {divFunc, modFunc};
    string names[] = {"div", "mod"};
    for (int i = 0; i < 2; i++) {
        cout << "ops[\"" << names[i] << "\"](10, 3) = " << ops[i](10, 3) << "\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 6 (MEDIUM): Rvalue References & std::move
// ─────────────────────────────────────────────
/*
   Rvalue reference (&&) catches temporaries.
   std::move() converts an lvalue to an rvalue (allows moving).
   
   Moving is a "steal the resources" operation instead of copying.
   For std::string: moves internal char* buffer in O(1) vs copying O(N).
   
   KEY INSIGHT: After std::move(), source is in "valid but unspecified state"
   (typically empty). Do not use source after moving from it.
*/
void printCategory(int&  x) { cout << "  lvalue ref: " << x << "\n"; }
void printCategory(int&& x) { cout << "  rvalue ref: " << x << " (temporary)\n"; }

void program6_rvalue_refs() {
    cout << "\n=== Rvalue References & std::move ===\n";

    int x = 42;
    printCategory(x);        // lvalue
    printCategory(99);       // rvalue (temporary)
    printCategory(x + 1);    // rvalue (expression result)
    printCategory(move(x));  // x treated as rvalue via std::move

    // Demonstrating move cost vs copy cost with string
    string original = "This is a somewhat long string for demonstration";
    string moved    = move(original);   // O(1): transfers internal buffer
    // string copied = original;        // O(N): copies all characters

    cout << "Original after move: \"" << original << "\" (now empty)\n";
    cout << "Moved string:        \"" << moved    << "\"\n";

    // Move with vector
    vector<int> v1(1000, 99);  // 1000 elements
    cout << "v1 size before move: " << v1.size() << "\n";
    vector<int> v2 = move(v1);  // O(1) — pointer swap, no element copy
    cout << "v1 size after move:  " << v1.size() << "\n";
    cout << "v2 size after move:  " << v2.size() << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 7 (HARD): Smart Pointers Preview (ownership)
// ─────────────────────────────────────────────
/*
   Smart pointers manage ownership of heap-allocated objects.
   Automatically delete when no longer needed (RAII).
   
   unique_ptr: sole ownership — one owner at a time (NOT copyable, moveable)
   shared_ptr: shared ownership — ref-counted
   weak_ptr:   non-owning observer (breaks cycles with shared_ptr)
   
   Full coverage in Memory Management topic (11).
*/
void program7_smart_pointers_preview() {
    cout << "\n=== Smart Pointers (Preview) ===\n";

    // unique_ptr: sole owner, auto-deletes
    {
        auto p = make_unique<int>(42);
        cout << "unique_ptr: " << *p << "\n";
    }   // p goes out of scope → deleted automatically

    // shared_ptr: reference counted
    auto sp1 = make_shared<string>("shared");
    {
        auto sp2 = sp1;  // copy → ref count = 2
        cout << "shared_ptr use_count: " << sp1.use_count() << "\n";
        *sp2 += " resource";
    }   // sp2 goes out of scope → ref count = 1
    cout << "shared_ptr after scope: " << *sp1 << " use_count=" << sp1.use_count() << "\n";

    // Never use raw new/delete in modern C++ — use make_unique / make_shared
    cout << "[Google Rule]: Prefer unique_ptr. shared_ptr only when ownership shared.\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 8 (HARD): this Pointer in Classes
// ─────────────────────────────────────────────
/*
   Inside any non-static member function, 'this' is a pointer
   to the object the method was called on.
   
   Uses:
   - Disambiguate member from parameter with same name
   - Return *this for method chaining (fluent interface)
   - Pass current object to another function
*/
class Builder {
public:
    Builder& setName(const string& name) {
        this->name_ = name;     // 'this->name_' disambiguates
        return *this;            // return current object for chaining
    }
    Builder& setAge(int age) {
        age_ = age;
        return *this;
    }
    Builder& setCity(const string& city) {
        city_ = city;
        return *this;
    }
    void print() const {
        cout << "Name=" << name_ << " Age=" << age_ << " City=" << city_ << "\n";
    }
private:
    string name_, city_;
    int age_ = 0;
};

void program8_this_pointer() {
    cout << "\n=== 'this' Pointer & Method Chaining ===\n";

    Builder b;
    // Fluent interface (builder pattern) via *this return
    b.setName("Alice")
     .setAge(30)
     .setCity("Mountain View");
    b.print();
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: What is the difference between int* const p and const int* p?
      → int* const p: THE POINTER is const (can't change where it points).
        const int* p: THE DATA is const (can't modify *p). Can repoint p.
        Read right-to-left: "p is a const pointer to int" vs
        "p is a pointer to const int".

  Q2: What is nullptr and why is it preferred over NULL or 0?
      → nullptr is type-safe (nullptr_t). NULL is typically #define'd as 0 (int).
        nullptr correctly overloads: f(int*) vs f(int) — NULL could call f(int)!

  Q3: What is the difference between reference and pointer?
      → Reference: always bound, not null, no arithmetic, transparent use.
        Pointer: nullable, rebindable, arithmetic possible, explicit dereference.
        Prefer reference when null semantics not needed.

  Q4: What is an lvalue vs rvalue? What is rvalue reference?
      → lvalue: named, persistent, has an address.
        rvalue: temporary, no persistent address.
        int&&: rvalue reference. Enables move semantics (steal resources in O(1)).

  Q5: What happens after std::move()?
      → The source is left in a "valid but unspecified state" (usually empty).
        NEVER read from a moved-from objects except to reassign or destroy it.

  Q6: What is the 'this' pointer?
      → Implicit parameter to every non-static member function.
        Points to the object the method was called on.
        Used for disambiguation, method chaining, passing self to callbacks.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=========================================\n";
    cout << "  TOPIC 10: POINTERS & REFERENCES        \n";
    cout << "=========================================\n";

    program1_pointer_basics();
    program2_const_pointers();
    program3_references();
    program4_pointer_arithmetic();
    program5_pointers_functions();
    program6_rvalue_refs();
    program7_smart_pointers_preview();
    program8_this_pointer();

    return 0;
}
