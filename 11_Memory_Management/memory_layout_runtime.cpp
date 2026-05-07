/*
===============================================================================
  TOPIC 11 FILE 2: MEMORY LAYOUT, C++ PROGRAM RUNTIME, COMPILATION STEPS
  11_Memory_Management/memory_layout_runtime.cpp
===============================================================================

  COVERS:
  - C++ program memory segments: .text, .data, .bss, .rodata, stack, heap
  - Stack vs Heap: size, growth direction, management
  - How a C++ program compiles and runs (terminal steps)
  - Object layout in memory: vtable, vptr, padding, alignment
  - sizeof pitfalls with struct padding
  - Address Space Layout Randomization (ASLR)
  - Stack frame layout: return address, parameters, locals
  - Memory zones: kernel space, user space
  - Debugging: address printing to verify segment locations

===============================================================================
*/

#include <iostream>
#include <string>
#include <new>        // placement new, bad_alloc
#include <cstdlib>    // malloc, free
#include <cassert>
#include <memory>
#include <vector>
using namespace std;

// ─────────────────────────────────────────────
//  1. C++ Memory Segments — Verified by Address Inspection
// ─────────────────────────────────────────────
/*
  THEORY — C++ Program Memory Layout:
  ┌─────────────────────────────────────────────────────┐
  │            High Address (e.g., 0xFFFFFFFF)          │
  ├─────────────────────────────────────────────────────┤
  │  KERNEL SPACE  (OS, not accessible)                 │
  ├─────────────────────────────────────────────────────┤
  │  STACK         grows ↓ downward                     │
  │  - Local variables                                   │
  │  - Function call frames                              │
  │  - Parameters, return address                        │
  │  - Typically 1-8 MB limit (ulimit -s)               │
  ├──────────────────── (gap: ASLR randomized) ─────────┤
  │  HEAP          grows ↑ upward                       │
  │  - new / malloc allocations                          │
  │  - Managed by allocator (glibc, jemalloc, etc.)     │
  │  - Fragmentation possible                            │
  ├─────────────────────────────────────────────────────┤
  │  .BSS   — uninitialized global/static (zeroed)      │
  │  .DATA  — initialized global/static                 │
  │  .RODATA — string literals, const data              │
  │  .TEXT  — machine code (read+execute)               │
  │            Low Address (e.g., 0x00400000)           │
  └─────────────────────────────────────────────────────┘

  KEY POINTS:
  • Stack is CONTIGUOUS. Functions create "frames" as they're called.
  • Heap is managed by allocator — not necessarily contiguous blocks.
  • .BSS: saves disk space (not physically stored, zeroed by OS at load)
  • ASLR: addresses randomized each run (security feature)
*/

// .DATA segment: initialized global
int gInitialized = 42;

// .BSS segment: zero-initialized global (more space-efficient on disk)
int gZeroInit;         // automatically zero at program start
static int gStatic;    // zero-initialized static

// .RODATA segment: string literals (read-only)
const char* gLiteral = "I live in .RODATA";
const int   gConst   = 100;    // compile-time const → often in .RODATA or inlined

void program1_memory_segments() {
    cout << "=== C++ Memory Segments ===\n\n";

    // Local variable → STACK
    int localVar = 10;
    int localArr[5] = {1, 2, 3, 4, 5};

    // Heap allocation
    int* heapVar = new int(99);
    int* heapArr = new int[5]{10, 20, 30, 40, 50};

    cout << "  ADDRESS COMPARISON (higher address = closer to stack top):\n\n";

    printf("  .TEXT   (function code):    %p (main code)\n",
           (void*)&program1_memory_segments);
    printf("  .RODATA (string literal):   %p \"%s\"\n",
           (void*)gLiteral, gLiteral);
    printf("  .DATA   (gInitialized):     %p = %d\n",
           (void*)&gInitialized, gInitialized);
    printf("  .BSS    (gZeroInit):        %p = %d\n",
           (void*)&gZeroInit, gZeroInit);
    printf("  HEAP    (new int):          %p = %d\n",
           (void*)heapVar, *heapVar);
    printf("  HEAP    (new int[5]):       %p\n",
           (void*)heapArr);
    printf("  STACK   (localVar):         %p = %d\n",
           (void*)&localVar, localVar);
    printf("  STACK   (localArr):         %p\n",
           (void*)localArr);

    cout << "\n  OBSERVATIONS:\n";
    cout << "  - .TEXT/.RODATA/.DATA/.BSS are at LOW addresses\n";
    cout << "  - HEAP is above that (grows upward)\n";
    cout << "  - STACK is at HIGH addresses (grows downward)\n";
    cout << "  - ASLR randomizes these each run (security)\n";

    cout << "\n  STACK PROPERTIES:\n";
    cout << "  - Size: typically 8MB (Linux), 1MB (Windows)\n";
    cout << "  - Overflow: segfault (SIGSEGV) — no warning!\n";
    cout << "  - Fast: just move stack pointer (SP register)\n";
    cout << "  - Auto freed: SP restored when function returns\n";

    cout << "\n  HEAP PROPERTIES:\n";
    cout << "  - Size: up to available RAM (GB)\n";
    cout << "  - Managed by allocator (first-fit, best-fit, buddy)\n";
    cout << "  - Fragmentation over time\n";
    cout << "  - Must be manually freed (or use RAII/smart ptrs)\n";

    delete heapVar;
    delete[] heapArr;
}

// ─────────────────────────────────────────────
//  2. Struct Padding, Alignment & sizeof
// ─────────────────────────────────────────────
/*
  THEORY:
  CPUs access memory most efficiently when data is ALIGNED:
  - int (4B) must be at address divisible by 4
  - double (8B) must be at address divisible by 8
  - char (1B) can be anywhere

  The compiler inserts PADDING bytes to satisfy alignment.
  Struct size = sum of members + padding.

  OPTIMIZATION: arrange members LARGEST FIRST to minimize padding.

  Padding rule: each member aligned to its own size (up to max_align).
  struct size: must be multiple of its largest member's alignment.
*/

// Unoptimized: lots of padding
struct Bad {
    char   a;       // 1B, then 3B padding
    int    b;       // 4B
    char   c;       // 1B, then 7B padding
    double d;       // 8B
    char   e;       // 1B, then 7B padding
};  // Total expected: 1+3+4+1+7+8+1+7 = 32 bytes!

// Optimized: members sorted by size (largest first)
struct Good {
    double d;       // 8B (aligned to 8)
    int    b;       // 4B (aligned to 4)
    char   a;       // 1B
    char   c;       // 1B
    char   e;       // 1B, then 1B padding (total struct multiple of 8)
};  // Total: 8+4+1+1+1+1 = 16 bytes!

#pragma pack(1)  // Force no padding (dangerous — unaligned access!)
struct Packed {
    char   a;
    int    b;       // unaligned — may cause crash on ARM, slow on x86
    double d;
};
#pragma pack()   // Restore default alignment

void program2_padding() {
    cout << "\n=== Struct Padding & Alignment ===\n";

    cout << "  Bad   struct (unoptimized): sizeof = " << sizeof(Bad)  << " bytes\n";
    cout << "  Good  struct (optimized):   sizeof = " << sizeof(Good) << " bytes\n";
    cout << "  Packed struct (#pragma pack): sizeof = " << sizeof(Packed) << " bytes\n";

    cout << "\n  Bad offsets:\n";
    Bad bs{};
    printf("    &a=%zu &b=%zu &c=%zu &d=%zu &e=%zu\n",
           offsetof(Bad, a), offsetof(Bad, b), offsetof(Bad, c),
           offsetof(Bad, d), offsetof(Bad, e));

    cout << "  Good offsets:\n";
    Good gs{};
    printf("    &d=%zu &b=%zu &a=%zu &c=%zu &e=%zu\n",
           offsetof(Good, d), offsetof(Good, b), offsetof(Good, a),
           offsetof(Good, c), offsetof(Good, e));

    cout << "\n  INTERVIEW TIP: Sort struct members: double > long long > int > short > char\n";
    cout << "  This minimizes padding and struct size (cache efficiency)\n";

    // alignof
    cout << "\n  alignof values:\n";
    cout << "    alignof(char):   " << alignof(char)   << "\n";
    cout << "    alignof(int):    " << alignof(int)    << "\n";
    cout << "    alignof(double): " << alignof(double) << "\n";
    cout << "    alignof(void*):  " << alignof(void*) << "\n";
}

// ─────────────────────────────────────────────
//  3. C++ Program Compilation — Step by Step
// ─────────────────────────────────────────────
/*
  HOW A C++ PROGRAM GOES FROM SOURCE TO EXECUTION:

  SOURCE FILE (main.cpp)
       │
       ▼ Step 1: PREPROCESSOR (cpp / g++ -E)
  PREPROCESSED (.i or .ii)
       - #include expanded (literally copies headers)
       - #define replacements done
       - #ifdef/#endif conditionals resolved
       - Comments stripped
       │
       ▼ Step 2: COMPILER (g++ -S)
  ASSEMBLY FILE (.s or .asm)
       - C++ → platform-specific assembly code
       - Syntax/type checking happens HERE
       - Templates instantiated
       - Inlining decisions
       │
       ▼ Step 3: ASSEMBLER (as)
  OBJECT FILE (.o or .obj)
       - Assembly → machine code (binary)
       - Contains: .text, .data, .bss symbols
       - Unresolved external symbols (printf, etc.)
       │
       ▼ Step 4: LINKER (ld / g++ linking stage)
  EXECUTABLE (a.out or ./program)
       - Combines multiple .o files
       - Resolves symbols (printf → libc.so)
       - Static libs: .a (copied in)
       - Dynamic libs: .so / .dll (reference, loaded at runtime)
       │
       ▼ Step 5: LOADER (OS, at run time)
  RUNNING PROCESS
       - OS maps segments: .text → read+exec, .data → read+write
       - Dynamic libs loaded (ld-linux.so / dyld)
       - C++ runtime: global constructors called (__init)
       - main() called
       - At exit: global destructors (__fini), atexit handlers

  TERMINAL COMMANDS:
    g++ main.cpp -o main              # compile + link in one step
    g++ -std=c++17 -O2 -Wall main.cpp # with flags
    g++ -E main.cpp > main.i          # step 1: preprocessor output
    g++ -S main.cpp                   # step 2: generate assembly (.s)
    g++ -c main.cpp                   # step 3: compile to .o (no link)
    g++ main.o -o main                # step 4: link
    ./main                            # step 5: run
    g++ -O0 -g main.cpp -o main       # -g for debug symbols, -O0 no opt
    g++ -O2 main.cpp -o main          # -O2 optimization level 2
    g++ -fsanitize=address main.cpp   # AddressSanitizer (detect OOB, UAF)
    g++ -fsanitize=thread  main.cpp   # ThreadSanitizer (detect races)
    nm main                           # list symbols in executable
    ldd main                          # list dynamic libraries used
    objdump -d main                   # disassemble executable
*/
void program3_compilation_process() {
    cout << "\n=== C++ Compilation Pipeline ===\n";
    cout << "\n  Stage 1: PREPROCESSOR (g++ -E)\n";
    cout << "    Input:  source.cpp\n";
    cout << "    Output: source.i  (expanded, ~50000 lines for #include <iostream>)\n";
    cout << "    Does:   #include expand, #define replace, #ifdef resolve\n";

    cout << "\n  Stage 2: COMPILER (g++ -S)\n";
    cout << "    Input:  source.i\n";
    cout << "    Output: source.s  (x86-64 assembly)\n";
    cout << "    Does:   type checking, template instantiation, code gen\n";

    cout << "\n  Stage 3: ASSEMBLER (as)\n";
    cout << "    Input:  source.s\n";
    cout << "    Output: source.o  (ELF object file, binary)\n";
    cout << "    Does:   assembly → machine code, symbol table\n";

    cout << "\n  Stage 4: LINKER (ld)\n";
    cout << "    Input:  source.o + other.o + libstdc++.a + ...\n";
    cout << "    Output: ./program  (executable ELF)\n";
    cout << "    Does:   resolve symbols, layout sections, set entry point\n";

    cout << "\n  Stage 5: LOADER (OS kernel)\n";
    cout << "    Input:  ./program (execve system call)\n";
    cout << "    Does:   map .text/.data, load .so files, call global ctors, main()\n";

    cout << "\n  KEY TERMINAL COMMANDS:\n";
    cout << "    g++ -std=c++20 -O2 -Wall -Wextra main.cpp -o main\n";
    cout << "    g++ -E main.cpp -o main.i          # see preprocessor output\n";
    cout << "    g++ -S main.cpp                    # generate assembly\n";
    cout << "    g++ -c main.cpp                    # compile only, no link\n";
    cout << "    g++ -g -O0 main.cpp -o main        # debug build\n";
    cout << "    g++ -fsanitize=address,undefined   # find memory bugs\n";
    cout << "    nm main | grep -i ' t '            # list functions\n";
    cout << "    ldd main                           # list .so dependencies\n";

    cout << "\n  RUNTIME ORDER:\n";
    cout << "    OS loads → dynamic linker → global ctors → main() → global dtors\n";
}

// ─────────────────────────────────────────────
//  4. Stack Frame Layout
// ─────────────────────────────────────────────
/*
  THEORY:
  Each function call creates a STACK FRAME:

  ┌──────────────────────────── (higher address = older frame)
  │  Caller's stack frame
  │  [saved rsp / frame pointer]
  ├──────────────────────────── ← rbp (frame base pointer)
  │  Local variables of callee
  │  [padding for alignment]
  ├────────────────────────────
  │  Saved registers (callee-saved: rbx, r12-r15, rbp)
  ├────────────────────────────
  │  Return address (where to jump after ret)
  ├──────────────────────────── ← rsp (stack pointer, grows DOWN)

  When function returns: SP restored to frame base, return addr popped.

  BUFFER OVERFLOW ATTACK:
  If local char buf[16] overflows past saved return address,
  attacker changes return address → arbitrary code execution.
  Mitigations: stack canaries, ASLR, NX bit (no-execute stack).
*/

// Demonstrates nested stack frames (addresses decrease going deeper)
int stackDeep3(int* outer, int* mid) {
    int local = 300;
    printf("    stackDeep3: local=%p (deepest)\n", (void*)&local);
    // local has SMALLER address than outer (stack grows down)
    return *outer + *mid + local;
}

int stackDeep2(int* outer) {
    int local = 200;
    printf("    stackDeep2: local=%p\n", (void*)&local);
    return stackDeep3(outer, &local);
}

void program4_stack_frames() {
    cout << "\n=== Stack Frame Layout ===\n";
    cout << "  Stack grows DOWNWARD (higher addr = earlier, lower = later)\n\n";

    int local = 100;
    printf("  program4_stack_frames: local=%p (shallowest)\n", (void*)&local);
    int result = stackDeep2(&local);
    cout << "  Sum from nested frames: " << result << "\n";

    cout << "\n  Stack Frame anatomy (x86-64):\n";
    cout << "    [caller rbp]  ← base pointer (optionl with -fno-omit-frame-ptr)\n";
    cout << "    [local vars]  ← decreasing addresses\n";
    cout << "    [return addr] ← saved by 'call' instruction\n";
    cout << "    [args (if spilled)] ← passed in registers rdi,rsi,rdx,rcx,r8,r9\n";

    cout << "\n  Stack overflow detection:\n";
    cout << "    ulimit -s        # show stack size limit (Linux)\n";
    cout << "    ulimit -s 65536  # set to 64MB\n";
    cout << "    // Recursive function without base case → stack overflow\n";
}

// ─────────────────────────────────────────────
//  5. Placement new & Memory Reuse
// ─────────────────────────────────────────────
/*
  THEORY:
  Placement new: construct object at ALREADY ALLOCATED memory.
  Syntax: new(ptr) Type(args...)
  
  WHY:
  • Custom allocators: pre-allocate a pool, avoid malloc overhead
  • Embedded systems: construct objects in specific memory regions
  • Serialization: re-interpret raw bytes as objects

  RULES:
  • Must call destructor MANUALLY (no delete for placement new)
  • Never use delete on placement new (double-free / UB)
  • Memory must be properly aligned (use std::aligned_storage)
*/

struct Widget {
    int id;
    string name;
    Widget(int i, string n) : id(i), name(move(n)) {
        cout << "  Widget(" << id << ", " << name << ") constructed\n";
    }
    ~Widget() {
        cout << "  Widget(" << id << ", " << name << ") destroyed\n";
    }
};

void program5_placement_new() {
    cout << "\n=== Placement new & Memory Pools ===\n";

    // Aligned storage for Widget (no heap allocation for the widget itself)
    alignas(Widget) unsigned char buf[sizeof(Widget)];

    cout << "  Buffer at: " << (void*)buf << "\n";

    // Construct Widget in our buffer
    Widget* w = new(buf) Widget(1, "button");
    cout << "  w->id=" << w->id << " name=" << w->name << "\n";

    // MUST explicitly destroy (no delete — we didn't allocate with new!)
    w->~Widget();   // explicit destructor call

    // Reuse same memory for a new Widget
    Widget* w2 = new(buf) Widget(2, "slider");
    cout << "  REUSED MEMORY: w2->id=" << w2->id << " name=" << w2->name << "\n";
    w2->~Widget();

    // Simple object pool
    cout << "\n  Simple Pool (3 pre-allocated slots):\n";
    const int POOL_SIZE = 3;
    alignas(Widget) unsigned char pool[POOL_SIZE][sizeof(Widget)];
    Widget* pool_ptrs[POOL_SIZE];

    for (int i = 0; i < POOL_SIZE; i++) {
        pool_ptrs[i] = new(pool[i]) Widget(i+10, "item_" + to_string(i));
    }
    // Use them
    for (int i = 0; i < POOL_SIZE; i++)
        cout << "  pool[" << i << "]: " << pool_ptrs[i]->name << "\n";
    // Destroy in reverse order
    for (int i = POOL_SIZE-1; i >= 0; i--)
        pool_ptrs[i]->~Widget();
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: What are the 5 memory segments of a C++ program?
      → .text   (machine code),
        .rodata (read-only data: string literals, const),
        .data   (initialized globals/statics),
        .bss    (zero-initialized globals/statics — no disk space),
        stack + heap (runtime).

  Q2: Where are local variables stored? Global variables?
      → Local: STACK (automatic, freed on return).
        Global/static: .DATA (if initialized) or .BSS (if zero-initialized).
        Both segments live for the entire program lifetime.

  Q3: Why does stack overflow not give a nice error?
      → Stack has no bounds checking — once SP goes past the guard page,
        the OS detects it (SIGSEGV). No C++ exception is thrown.
        Use tools: AddressSanitizer, Valgrind, or -fsanitize=address.

  Q4: What is the difference between -O0 and -O2?
      → -O0: no optimization. Debug-friendly, every variable has an address,
             code matches source exactly.
        -O2: aggressive optimization. Variables may live in registers (no address),
             functions may be inlined, dead code eliminated.
             NEVER use -O0 for released code; NEVER use -O2 for debugging.

  Q5: What is placement new and when do you use it?
      → Construct an object at a pre-allocated memory location.
        Use: custom allocators, memory pools, embedded systems.
        NEVER delete[] the placement-new pointer. Call destructor manually.

  Q6: Why is struct member ordering important?
      → Padding: compiler inserts bytes to align members.
        Largest-first ordering minimizes padding bytes, reducing struct size.
        Smaller structs = more fit in a cache line = better performance.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=====================================================\n";
    cout << "  TOPIC 11 FILE 2: MEMORY LAYOUT & C++ RUNTIME      \n";
    cout << "  Memory Segments, Stack Frame, Compilation Steps,  \n";
    cout << "  Struct Padding, Placement new, ASLR               \n";
    cout << "=====================================================\n\n";

    program1_memory_segments();
    program2_padding();
    program3_compilation_process();
    program4_stack_frames();
    program5_placement_new();

    return 0;
}
