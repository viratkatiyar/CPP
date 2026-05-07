/*
===============================================================================
  TOPIC 11: MEMORY MANAGEMENT IN C++
  Folder: 11_Memory_Management/
===============================================================================

  THEORY:
  ─────────────────────────────────────────────────────────────────
  C++ gives full control over memory. Understanding memory layout
  and management is essential for writing high-performance, safe code.

  MEMORY LAYOUT OF A C++ PROGRAM:
  ┌────────────────────────────────────────────────┐
  │  Text / Code Segment    — compiled instructions │
  ├────────────────────────────────────────────────┤
  │  Data Segment           — global/static vars    │
  │    .data  → initialized globals                 │
  │    .bss   → zero-initialized (uninitialized)    │
  ├────────────────────────────────────────────────┤
  │  Heap ↓                 — dynamic allocation    │
  │       (grows downward)                          │
  │  ...                                            │
  │       (grows upward)                            │
  │  Stack ↑                — local vars, functions │
  └────────────────────────────────────────────────┘

  STACK vs HEAP:
  ┌─────────────────┬────────────────┬──────────────────────────┐
  │ Property        │ Stack          │ Heap                     │
  ├─────────────────┼────────────────┼──────────────────────────┤
  │ Allocation      │ Automatic      │ Manual (new/delete)       │
  │ Deallocation    │ Automatic (LIFO)│ Manual or smart ptr      │
  │ Speed           │ Very fast      │ Slower (OS call)         │
  │ Size            │ Limited (~8MB) │ Large (GBs)              │
  │ Lifetime        │ Scope-based    │ Until explicitly freed   │
  │ Usage           │ Local vars     │ Large/dynamic objects    │
  └─────────────────┴────────────────┴──────────────────────────┘

  DYNAMIC ALLOCATION:
  Type* p = new Type(args);      // allocate one object
  Type* arr = new Type[N];       // allocate array
  delete p;                      // free one object
  delete[] arr;                  // free array (different!)

  MEMORY ERRORS TO AVOID:
  ❌ Memory leak:     allocate with new, never delete
  ❌ Dangling pointer: use pointer after delete
  ❌ Double free:     call delete twice on same pointer
  ❌ Buffer overrun:  write past end of allocated buffer
  ❌ Stack overflow:  infinite recursion / huge stack objects

  RAII (Resource Acquisition Is Initialization):
  - Resource (memory, file, mutex) acquired in constructor
  - Released in destructor (automatic, even on exception)
  - Fundamental C++ idiom: prevents leaks by definition
  - ALL standard library resources use RAII

  SMART POINTERS (C++11) — RAII for heap memory:
  ┌──────────────────┬─────────────────────────────────────────┐
  │ Type             │ Semantics                               │
  ├──────────────────┼─────────────────────────────────────────┤
  │ unique_ptr<T>    │ Sole ownership. Not copyable. Movable.  │
  │                  │ Deleted when unique_ptr goes out of scope│
  ├──────────────────┼─────────────────────────────────────────┤
  │ shared_ptr<T>    │ Shared ownership via reference counting. │
  │                  │ Deleted when last shared_ptr destroyed.  │
  ├──────────────────┼─────────────────────────────────────────┤
  │ weak_ptr<T>      │ Non-owning observer of shared_ptr.      │
  │                  │ Breaks circular references.              │
  └──────────────────┴─────────────────────────────────────────┘

  GOOGLE RULE: NEVER use raw new/delete in new code.
  Use make_unique<T>() and make_shared<T>().
  Prefer unique_ptr (no overhead). Use shared_ptr when shared ownership needed.

  PLACEMENT NEW:
  new (ptr) Type(args);  — construct object at specific address
  Used in: memory pools, custom allocators, embedded systems.

  CUSTOM ALLOCATORS:
  std::allocator (default), jemalloc, tcmalloc (used by Google/Chrome)
  std::pmr (polymorphic memory resources, C++17)

===============================================================================
*/

#include <iostream>
#include <string>
#include <memory>         // unique_ptr, shared_ptr, weak_ptr, make_unique, make_shared
#include <vector>
#include <functional>
#include <cassert>
using namespace std;

// ─────────────────────────────────────────────
//  PROGRAM 1 (BASIC): new / delete — Manual Heap Allocation
// ─────────────────────────────────────────────
void program1_new_delete() {
    cout << "=== new / delete (manual) ===\n";

    // Single object
    int* p = new int(42);
    cout << "Heap int: " << *p << " at " << p << "\n";
    delete p;
    p = nullptr;  // always set to nullptr after delete!

    // Array allocation
    int size = 5;
    int* arr = new int[size]{1, 2, 3, 4, 5};
    cout << "Heap array: ";
    for (int i = 0; i < size; i++) cout << arr[i] << " ";
    cout << "\n";
    delete[] arr;  // MUST use delete[] for arrays!
    arr = nullptr;

    // Dynamic struct
    struct Point { double x, y; };
    Point* pt = new Point{3.14, 2.71};
    cout << "Heap Point: (" << pt->x << ", " << pt->y << ")\n";
    delete pt;

    cout << "[Manual new/delete is error-prone — use smart pointers instead]\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 2 (MEDIUM): RAII Pattern
// ─────────────────────────────────────────────
/*
   RAII example: a simple file handle wrapper.
   Constructor opens → Destructor closes (always, even on exception).
*/
#include <fstream>

class FileHandle {
public:
    explicit FileHandle(const string& filename, ios::openmode mode = ios::in)
        : filename_(filename) {
        file_.open(filename, mode);
        if (file_.is_open()) {
            cout << "  [RAII] Opened: " << filename << "\n";
        }
    }

    ~FileHandle() {
        if (file_.is_open()) {
            file_.close();
            cout << "  [RAII] Auto-closed: " << filename_ << "\n";
        }
    }

    bool isOpen() const { return file_.is_open(); }
    ofstream& stream()  { return file_; }

    // Non-copyable (file handles shouldn't be copied)
    FileHandle(const FileHandle&)            = delete;
    FileHandle& operator=(const FileHandle&) = delete;

private:
    string   filename_;
    ofstream file_;
};

void program2_raii() {
    cout << "\n=== RAII Demonstration ===\n";

    {
        FileHandle fh("demo_raii.txt", ios::out);
        if (fh.isOpen()) {
            fh.stream() << "RAII auto-manages this file\n";
        }
    }   // ← destructor called here automatically — file closed!
    cout << "After scope: file is closed (no manual close needed)\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 3 (MEDIUM): unique_ptr — Exclusive Ownership
// ─────────────────────────────────────────────
struct Resource {
    int id;
    string name;

    Resource(int id, const string& name) : id(id), name(name) {
        cout << "  [Construct] Resource " << id << " (" << name << ")\n";
    }
    ~Resource() {
        cout << "  [Destruct]  Resource " << id << " (" << name << ")\n";
    }
    void use() const {
        cout << "  Using Resource " << id << " (" << name << ")\n";
    }
};

void program3_unique_ptr() {
    cout << "\n=== unique_ptr (Exclusive Ownership) ===\n";

    // make_unique is preferred over new (no raw new, exception-safe)
    auto r1 = make_unique<Resource>(1, "Camera");
    r1->use();
    cout << "r1 owns resource: " << (r1 != nullptr) << "\n";

    // Transfer ownership (move, NOT copy)
    auto r2 = move(r1);  // r1 is now null, r2 owns it
    cout << "After move: r1 is " << (r1 == nullptr ? "null" : "not null") << "\n";
    r2->use();

    // Release: relinquish ownership (returns raw pointer)
    Resource* raw = r2.release();  // r2 is null now, you own raw
    cout << "After release: r2 is " << (r2 == nullptr ? "null" : "not null") << "\n";
    delete raw;  // must manually delete after release()

    // Reset: delete current and optionally take new
    auto r3 = make_unique<Resource>(3, "Speaker");
    r3.reset(new Resource(4, "Microphone"));  // r3 deleted, replaced
    r3.reset();  // just delete

    // unique_ptr array
    auto arr = make_unique<int[]>(5);
    for (int i = 0; i < 5; i++) arr[i] = i * i;
    cout << "unique_ptr<int[]>: ";
    for (int i = 0; i < 5; i++) cout << arr[i] << " ";
    cout << "\n";

    cout << "[At scope end, remaining resources auto-deleted]\n";
}   // r1 (moved), r2 (released) — nothing to delete here

// ─────────────────────────────────────────────
//  PROGRAM 4 (MEDIUM): shared_ptr — Reference Counted Ownership
// ─────────────────────────────────────────────
void program4_shared_ptr() {
    cout << "\n=== shared_ptr (Reference Counted) ===\n";

    auto sp1 = make_shared<Resource>(10, "SharedDB");
    cout << "sp1 use_count: " << sp1.use_count() << "\n"; // 1

    {
        auto sp2 = sp1;   // COPY — both share ownership, ref=2
        auto sp3 = sp1;   // ref = 3
        cout << "Inside scope: use_count = " << sp1.use_count() << "\n"; // 3
        sp2->use();
        sp3->use();
    }   // sp2, sp3 destroyed → ref = 1

    cout << "After scope: use_count = " << sp1.use_count() << "\n"; // 1

    // Passing shared_ptr without incrementing count (borrow)
    auto observe = [](const shared_ptr<Resource>& r) {
        cout << "  Observing (use_count=" << r.use_count() << "): ";
        r->use();
    };
    observe(sp1);  // const ref: count stays 1

    // Check empty
    shared_ptr<Resource> empty;
    cout << "Empty shared_ptr: " << (empty == nullptr ? "null" : "not null") << "\n";
}   // sp1 destroyed → use_count=0 → Resource destructor called

// ─────────────────────────────────────────────
//  PROGRAM 5 (HARD): weak_ptr — Breaking Circular References
// ─────────────────────────────────────────────
/*
   CIRCULAR REFERENCE PROBLEM:
   A → shared_ptr → B → shared_ptr → A
   Neither A nor B can be deleted (ref counts never reach 0).
   
   SOLUTION: One direction uses weak_ptr (non-owning).
   weak_ptr doesn't increment use_count.
   Must call .lock() to get a temporary shared_ptr (may be null if expired).
*/
struct Node {
    int value;
    shared_ptr<Node> next;    // strong reference forward
    weak_ptr<Node>   prev;    // weak reference backward (no cycle!)

    Node(int v) : value(v) { cout << "  Node(" << v << ") created\n"; }
    ~Node()                  { cout << "  Node(" << value << ") destroyed\n"; }
};

void program5_weak_ptr() {
    cout << "\n=== weak_ptr (Cycle Prevention) ===\n";

    auto n1 = make_shared<Node>(1);
    auto n2 = make_shared<Node>(2);
    auto n3 = make_shared<Node>(3);

    n1->next = n2;  // n1 → n2 (strong)
    n2->next = n3;  // n2 → n3 (strong)
    n2->prev = n1;  // n2 ⟵ n1 (WEAK — no cycle!)
    n3->prev = n2;  // n3 ⟵ n2 (WEAK — no cycle!)

    // Traverse forward
    cout << "Forward: ";
    auto cur = n1;
    while (cur) { cout << cur->value << " "; cur = cur->next; }
    cout << "\n";

    // Traverse backward via weak_ptr
    cout << "Backward from n3: ";
    auto wcur = n3->prev;
    while (!wcur.expired()) {
        auto locked = wcur.lock();  // get shared_ptr (or null if expired)
        if (!locked) break;
        cout << locked->value << " ";
        wcur = locked->prev;
    }
    cout << n3->value << "\n";

    cout << "[All nodes will be properly destroyed — no leak]\n";
}   // n1, n2, n3 all destroyed correctly

// ─────────────────────────────────────────────
//  PROGRAM 6 (HARD): Custom Deleter with unique_ptr
// ─────────────────────────────────────────────
/*
   unique_ptr supports custom deleters to handle non-standard resources:
   - File descriptors (close vs delete)
   - OS handles, sockets
   - Memory from malloc (free vs delete)
*/
#include <cstdlib>  // malloc/free

struct FreeDeleter {
    void operator()(void* ptr) const {
        cout << "  [FreeDeleter] calling free()\n";
        free(ptr);
    }
};

struct FileDeleter {
    void operator()(FILE* f) const {
        if (f) {
            fclose(f);
            cout << "  [FileDeleter] fclose() called\n";
        }
    }
};

void program6_custom_deleter() {
    cout << "\n=== Custom Deleters ===\n";

    // malloc-allocated memory with custom free deleter
    using MallocPtr = unique_ptr<int, FreeDeleter>;
    MallocPtr mp(static_cast<int*>(malloc(sizeof(int) * 5)));
    mp.get()[0] = 99;
    cout << "malloc ptr[0] = " << mp.get()[0] << "\n";
    // mp auto-deleted via FreeDeleter at end of scope

    // FILE* with custom fclose deleter
    {
        unique_ptr<FILE, FileDeleter> fp(fopen("demo_raii.txt", "r"));
        if (fp) {
            cout << "FILE* opened and managed by unique_ptr\n";
        }
    }   // FileDeleter::operator() called → fclose()
}

// ─────────────────────────────────────────────
//  PROGRAM 7 (GOOGLE LEVEL): Memory Pool Pattern
// ─────────────────────────────────────────────
/*
   Memory pools pre-allocate a large chunk and serve sub-allocations from it.
   Used in: game engines, network servers, databases (Google's LevelDB uses this).
   Benefits: O(1) allocation, cache-friendly, no fragmentation.
*/
class MemoryPool {
public:
    explicit MemoryPool(size_t blockSize, size_t blockCount)
        : blockSize_(blockSize), blockCount_(blockCount),
          pool_(blockSize * blockCount),
          freeBlocks_(blockCount) {
        // Initialize free block list (freelist)
        for (size_t i = 0; i < blockCount; i++) {
            freeBlocks_[i] = pool_.data() + i * blockSize;
        }
        cout << "  Pool: " << blockCount << " blocks × " << blockSize << " bytes\n";
    }

    void* allocate() {
        if (freeBlocks_.empty()) return nullptr;  // pool exhausted
        void* block = freeBlocks_.back();
        freeBlocks_.pop_back();
        return block;
    }

    void deallocate(void* block) {
        freeBlocks_.push_back(static_cast<char*>(block));
    }

    size_t available() const { return freeBlocks_.size(); }

private:
    size_t              blockSize_, blockCount_;
    vector<char>        pool_;
    vector<char*>       freeBlocks_;
};

void program7_memory_pool() {
    cout << "\n=== Memory Pool ===\n";
    MemoryPool pool(64, 8);  // 8 blocks of 64 bytes each

    cout << "Available blocks: " << pool.available() << "\n";

    // Allocate several blocks
    void* b1 = pool.allocate();
    void* b2 = pool.allocate();
    void* b3 = pool.allocate();
    snprintf((char*)b1, 64, "Block1: Hello from pool!");
    snprintf((char*)b2, 64, "Block2: Fast allocation!");
    cout << "Allocated 3 blocks. Available: " << pool.available() << "\n";
    cout << (char*)b1 << "\n";
    cout << (char*)b2 << "\n";

    // Return blocks
    pool.deallocate(b1);
    pool.deallocate(b2);
    pool.deallocate(b3);
    cout << "After dealloc. Available: " << pool.available() << "\n";
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: What is the difference between stack and heap allocation?
      → Stack: automatic, fast, limited size, LIFO lifetime.
        Heap: manual (or via smart ptr), slow(er), large, flexible lifetime.

  Q2: What is a memory leak? How do smart pointers prevent it?
      → Heap memory allocated but never freed (object is unreachable).
        Smart pointers: RAII-based. unique_ptr/shared_ptr auto-delete in
        destructor, guaranteed even on exception paths.

  Q3: When would you use weak_ptr?
      → When you need to OBSERVE a shared_ptr-managed object but don't want
        to extend its lifetime. Critical for breaking circular references.
        Example: parent-child tree where children hold weak_ptr to parent.

  Q4: What is the difference between unique_ptr and shared_ptr?
      → unique_ptr: single owner, zero overhead (no control block), movable only.
        shared_ptr: multiple owners, atomic reference count (small overhead),
        copyable AND movable.
        Performance: unique_ptr ≈ raw pointer. shared_ptr has ~20ns overhead.

  Q5: What is placement new?
      → new (ptr) T(args): construct a T at a specific address (no allocation).
        Used in memory pools, fixed-size buffers, embedded systems.
        Must manually call destructor: ptr->~T();

  Q6: Why must you use delete[] for arrays allocated with new[]?
      → delete calls destructor for one element.
        delete[] calls destructors for ALL elements, then frees the block.
        Using delete on new[] is UNDEFINED BEHAVIOR.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=========================================\n";
    cout << "  TOPIC 11: MEMORY MANAGEMENT            \n";
    cout << "=========================================\n";

    program1_new_delete();
    program2_raii();
    program3_unique_ptr();
    program4_shared_ptr();
    program5_weak_ptr();
    program6_custom_deleter();
    program7_memory_pool();

    return 0;
}
