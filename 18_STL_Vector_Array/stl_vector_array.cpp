/*
===============================================================================
  TOPIC 18: STL — VECTOR, ARRAY & DEQUE
  Folder: 18_STL_Vector_Array/
===============================================================================

  THEORY:
  ─────────────────────────────────────────────────────────────────
  SEQUENCE CONTAINERS store elements in a linear order.
  Access by position. Memory layout matters for performance.

  STD::VECTOR<T>    — Dynamic array (most commonly used container)
  ┌──────────────────────────────────────────────────────────────┐
  │  Internals: pointer to heap array + size + capacity          │
  │  Layout: [d0][d1][d2][d3]...[dN]  ← contiguous memory!     │
  │                                                              │
  │  When capacity exceeded: allocate 2× memory, move all.      │
  │  Amortized O(1) push_back.                                   │
  └──────────────────────────────────────────────────────────────┘
  
  Operations:
  push_back(x)      — O(1) amortized
  pop_back()        — O(1)
  insert(it, x)     — O(N)  ← expensive! shifts elements
  erase(it)         — O(N)  ← expensive! shifts elements
  operator[](i)     — O(1) no bounds check
  at(i)             — O(1) with bounds check (throws out_of_range)
  front() / back()  — O(1)
  size() / capacity() / empty() / reserve() / shrink_to_fit()
  emplace_back(args) — construct in-place (more efficient than push_back)

  STD::ARRAY<T, N>  — Fixed-size stack array (C++11)
  - Size is compile-time constant (template parameter)
  - Zero overhead vs raw array
  - Has begin()/end(), size(), at() — STL compatible!
  - Prefer over raw arrays in ALL new code

  STD::DEQUE<T>     — Double-ended queue
  - Efficient push/pop at BOTH ends: O(1)
  - Random access: O(1) but slower than vector (chunked allocation)
  - Internal: segmented memory (array of small arrays)
  - Use when: need push_front frequently AND random access

  Complexity Comparison:
  ┌────────────────┬──────────┬──────────┬──────────┐
  │ Operation      │ vector   │ array    │ deque    │
  ├────────────────┼──────────┼──────────┼──────────┤
  │ push_back      │ O(1)*    │ N/A      │ O(1)*    │
  │ push_front     │ O(N)     │ N/A      │ O(1)*    │
  │ random access[]│ O(1)     │ O(1)     │ O(1)     │
  │ insert middle  │ O(N)     │ N/A      │ O(N)     │
  │ Memory         │ contiguous│ contiguous│ segmented│
  └────────────────┴──────────┴──────────┴──────────┘
  * = amortized

  CACHE PERFORMANCE:
  vector > deque (contiguous memory → better cache locality)
  First choice: vector. Use deque only when push_front is frequent.

===============================================================================
*/

#include <iostream>
#include <vector>
#include <array>
#include <deque>
#include <algorithm>
#include <numeric>
#include <string>
#include <utility>
using namespace std;

// ─────────────────────────────────────────────
//  PROGRAM 1 (BASIC): vector — Core API
// ─────────────────────────────────────────────
void program1_vector_basics() {
    cout << "=== vector Core API ===\n";

    // Construction
    vector<int> v1;                       // empty
    vector<int> v2(5);                    // 5 zeros
    vector<int> v3(5, 42);               // 5 × 42
    vector<int> v4 = {10, 20, 30, 40, 50};
    vector<int> v5(v4.begin(), v4.end()); // copy from iterators

    // Size & capacity
    cout << "v4: size=" << v4.size() << " capacity=" << v4.capacity() << "\n";

    // Access
    cout << "v4[0]=" << v4[0] << " v4.at(4)=" << v4.at(4) << "\n";
    cout << "front=" << v4.front() << " back=" << v4.back() << "\n";

    // Modify
    v4.push_back(60);
    v4.push_back(70);
    v4.pop_back();
    cout << "After push/pop: ";
    for (int x : v4) cout << x << " ";
    cout << "\n";

    // emplace_back — constructs in-place (no copy)
    vector<string> words;
    words.emplace_back("hello");
    words.emplace_back(5, 'x');  // constructs string(5,'x') in-place
    for (auto& w : words) cout << "\"" << w << "\" ";
    cout << "\n";

    // insert / erase
    vector<int> v = {1, 2, 3, 4, 5};
    v.insert(v.begin() + 2, 99);    // insert 99 at index 2
    v.erase(v.begin() + 4);         // erase element at index 4
    cout << "After insert/erase: ";
    for (int x : v) cout << x << " ";
    cout << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 2 (MEDIUM): vector Growth & reserve()
// ─────────────────────────────────────────────
void program2_vector_growth() {
    cout << "\n=== vector Memory Growth & reserve ===\n";

    // Without reserve: multiple reallocations
    vector<int> v1;
    cout << "Without reserve:\n";
    int lastCap = 0;
    for (int i = 0; i < 32; i++) {
        v1.push_back(i);
        if ((int)v1.capacity() != lastCap) {
            cout << "  size=" << v1.size() << " capacity=" << v1.capacity() << " (realloc!)\n";
            lastCap = v1.capacity();
        }
    }

    // With reserve: ONE allocation
    vector<int> v2;
    v2.reserve(100);   // pre-allocate for 100 elements
    cout << "With reserve(100): capacity before push=" << v2.capacity() << "\n";
    for (int i = 0; i < 100; i++) v2.push_back(i);
    cout << "After 100 push_backs: capacity=" << v2.capacity() << " (no realloc)\n";

    // shrink_to_fit — release excess capacity
    v2.shrink_to_fit();
    cout << "After shrink_to_fit: capacity=" << v2.capacity() << "\n";

    // clear vs resize
    vector<int> v3 = {1, 2, 3, 4, 5};
    v3.clear();
    cout << "After clear: size=" << v3.size() << " capacity=" << v3.capacity() << "\n";

    v3.resize(10, 0);
    cout << "After resize(10,0): size=" << v3.size() << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 3 (MEDIUM): vector of Objects (move optimization)
// ─────────────────────────────────────────────
struct Employee {
    string name;
    int    id;
    double salary;

    Employee(string n, int i, double s) : name(std::move(n)), id(i), salary(s) {}
    Employee(const Employee&) = default;
    Employee& operator=(const Employee&) = default;
    Employee(Employee&&) noexcept = default;
    Employee& operator=(Employee&&) noexcept = default;

    bool operator<(const Employee& o) const { return salary < o.salary; }
};

void program3_vector_objects() {
    cout << "\n=== vector of Objects ===\n";

    vector<Employee> employees;
    employees.reserve(5);  // avoid reallocations + moves

    // emplace_back constructs in-place — no temporary!
    employees.emplace_back("Alice", 101, 120000.0);
    employees.emplace_back("Bob",   102,  85000.0);
    employees.emplace_back("Carol", 103, 150000.0);
    employees.emplace_back("Dave",  104,  95000.0);

    cout << "Before sort:\n";
    for (auto& e : employees) {
        cout << "  " << e.id << " " << e.name << " $" << e.salary << "\n";
    }

    sort(employees.begin(), employees.end());  // sort by salary (operator<)

    cout << "After sort by salary:\n";
    for (auto& e : employees) {
        cout << "  $" << e.salary << " " << e.name << "\n";
    }

    // max element
    auto top = max_element(employees.begin(), employees.end());
    cout << "Highest paid: " << top->name << " $" << top->salary << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 4 (MEDIUM): std::array
// ─────────────────────────────────────────────
void program4_array() {
    cout << "\n=== std::array<T, N> ===\n";

    // Fixed-size, stack-allocated, no decay when passed to functions
    array<int, 5> arr = {5, 3, 1, 4, 2};
    cout << "array: ";
    for (int x : arr) cout << x << " ";
    cout << "\n";

    sort(arr.begin(), arr.end());
    cout << "sorted: ";
    for (int x : arr) cout << x << " ";
    cout << "\n";

    cout << "size=" << arr.size() << " front=" << arr.front() << " back=" << arr.back() << "\n";

    // Multidimensional: array of arrays
    array<array<int,3>, 3> matrix = {{{1,2,3},{4,5,6},{7,8,9}}};
    cout << "3×3 matrix:\n";
    for (auto& row : matrix) {
        cout << "  ";
        for (int x : row) cout << x << " ";
        cout << "\n";
    }

    // aggregate initialization, fill, swap
    array<string, 3> names = {"Alice", "Bob", "Carol"};
    names.fill("unknown");
    cout << "After fill: ";
    for (auto& n : names) cout << "\"" << n << "\" ";
    cout << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 5 (HARD): std::deque
// ─────────────────────────────────────────────
void program5_deque() {
    cout << "\n=== std::deque (Double-Ended Queue) ===\n";

    deque<int> dq;

    // Both ends O(1)
    dq.push_back(3);
    dq.push_back(4);
    dq.push_back(5);
    dq.push_front(2);
    dq.push_front(1);   // push_front is O(1) — unlike vector!
    dq.push_front(0);

    cout << "deque: ";
    for (int x : dq) cout << x << " ";
    cout << "\n";

    cout << "front=" << dq.front() << " back=" << dq.back() << "\n";
    dq.pop_front();
    dq.pop_back();
    cout << "After pop_front/pop_back: ";
    for (int x : dq) cout << x << " ";
    cout << "\n";

    // Random access like vector
    cout << "dq[2] = " << dq[2] << "\n";

    // Use case: sliding window buffer
    deque<int> window;
    vector<int> stream = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    const int K = 3;
    cout << "Sliding window of size " << K << ":\n";
    for (int x : stream) {
        window.push_back(x);
        if ((int)window.size() > K) window.pop_front();
        if ((int)window.size() == K) {
            int sum = 0; for (int v : window) sum += v;
            cout << "  window=[";
            for (int v : window) cout << v << " ";
            cout << "] sum=" << sum << "\n";
        }
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 6 (GOOGLE LEVEL): 2D vector & Structured Usage
// ─────────────────────────────────────────────
void program6_2d_vector() {
    cout << "\n=== 2D vector & Advanced Usage ===\n";

    // 2D vector (dynamic matrix)
    int rows = 4, cols = 5;
    vector<vector<int>> grid(rows, vector<int>(cols, 0));

    // Fill with row * cols + col
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            grid[r][c] = r * cols + c;

    cout << "Grid " << rows << "×" << cols << ":\n";
    for (auto& row : grid) {
        cout << "  ";
        for (int v : row) cout << v << "\t";
        cout << "\n";
    }

    // Column-wise sum
    cout << "Column sums: ";
    for (int c = 0; c < cols; c++) {
        int sum = 0;
        for (int r = 0; r < rows; r++) sum += grid[r][c];
        cout << sum << " ";
    }
    cout << "\n";

    // vector of vectors with different sizes (jagged)
    vector<vector<int>> triangle(5);
    for (int i = 0; i < 5; i++) {
        triangle[i].resize(i + 1);
        for (int j = 0; j <= i; j++) triangle[i][j] = i + j;
    }
    cout << "Jagged triangle:\n";
    for (auto& row : triangle) {
        cout << "  ";
        for (int v : row) cout << v << " ";
        cout << "\n";
    }
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: What is the difference between vector and array?
      → vector: dynamic size, heap-allocated, expensive insert/erase middle.
        std::array: fixed compile-time size, stack-allocated, no overhead.
        Use array when size is known at compile time.

  Q2: What is the difference between push_back and emplace_back?
      → push_back: copies/moves an already-constructed object.
        emplace_back: constructs the object in-place from args — no temp copy.
        emplace_back is always at least as efficient; prefer it.

  Q3: Why does vector::insert/erase have O(N) complexity?
      → Elements must shift to maintain contiguity.
        Inserting at position i: shifts elements i..N right by one.
        For frequent middle inserts, prefer std::list.

  Q4: When would you use deque instead of vector?
      → When you need efficient push_front (O(1) vs O(N) for vector).
        Also used for BFS queue (pop_front + push_back frequent).
        Tradeoff: slightly slower random access, less cache-friendly.

  Q5: What is the difference between reserve and resize?
      → reserve(n): pre-allocates memory for n elements BUT doesn't create them.
           (size unchanged, capacity >= n)
        resize(n): changes both size AND capacity. Creates/destroys elements.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=========================================\n";
    cout << "  TOPIC 18: STL — VECTOR, ARRAY, DEQUE   \n";
    cout << "=========================================\n";

    program1_vector_basics();
    program2_vector_growth();
    program3_vector_objects();
    program4_array();
    program5_deque();
    program6_2d_vector();

    return 0;
}
