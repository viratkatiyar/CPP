/*
===============================================================================
  TOPIC 8: FUNCTIONS (ADVANCED) IN C++
===============================================================================

  THEORY:
  -------
  A function is a named block of code that performs a specific task.
  It takes optional parameters (input) and optionally returns a value.

  WHY FUNCTIONS?
  - Code reuse (DRY: Don't Repeat Yourself)
  - Modularity & readability
  - Abstraction (hide implementation details)
  - Easier testing and debugging

  FUNCTION COMPONENTS:
  ┌──────────────────────────────────────────────────────────────┐
  │  returnType functionName(paramType param1, paramType param2) │
  │  {                                                           │
  │      // body                                                 │
  │      return value;                                           │
  │  }                                                           │
  └──────────────────────────────────────────────────────────────┘

  PARAMETER PASSING MODES:
  ┌────────────────┬──────────────────────────────────────────────┐
  │ Mode           │ Syntax & Effect                              │
  ├────────────────┼──────────────────────────────────────────────┤
  │ By Value       │ void f(int x)    → copy made, original safe │
  │ By Reference   │ void f(int& x)   → direct access to original│
  │ By Const Ref   │ void f(const T&) → read-only, no copy       │
  │ By Pointer     │ void f(int* p)   → pointer to original      │
  │ By Rvalue Ref  │ void f(int&& x)  → move semantics (C++11)   │
  └────────────────┴──────────────────────────────────────────────┘

  FAANG TIP: Always pass large objects (string, vector) by const reference
  to avoid unnecessary copies. Pass primitives (int, double) by value.

  FUNCTION FEATURES:
  - Overloading:      Same name, different parameter signatures
  - Default args:     Parameters with default values (must be rightmost)
  - Inline:           Hint to compiler to expand at call site (small functions)
  - Recursion:        Function calls itself
  - Lambda (C++11):   Anonymous functions [capture](params){body}
  - std::function:    Wrapper for any callable (function, lambda, functor)
  - Variadic:         Variable number of arguments (printf-style or pack)

  RECURSION:
  Base case  → termination condition (prevents infinite recursion)
  Recursive case → call with smaller/simpler problem
  Time: depends on recursion tree structure
  Space: O(depth) stack space

  TAIL RECURSION:
  When recursive call is the LAST action. Compilers optimize to iteration.
  
  LAMBDA SYNTAX (C++11):
  [capture](params) -> returnType { body }
  
  Captures:
  []       → capture nothing
  [=]      → capture all by value
  [&]      → capture all by reference
  [x, &y]  → x by value, y by reference
  [this]   → capture current object

===============================================================================
*/

#include <iostream>
#include <string>
#include <vector>
#include <functional>   // std::function
#include <algorithm>    // sort, for_each
#include <numeric>      // accumulate
#include <cmath>
using namespace std;

// ─────────────────────────────────────────────
//  PROGRAM 1 (BASIC): Function Basics - Pass by Value vs Reference
// ─────────────────────────────────────────────
// By value: copy is made
void addByValue(int x, int y) {
    x += y;  // modifies the COPY, not original
    cout << "Inside addByValue: x=" << x << "\n";
}

// By reference: direct access
void addByRef(int& x, int y) {
    x += y;  // modifies the ORIGINAL
}

// By const reference (preferred for large objects)
double sumVector(const vector<int>& v) {  // no copy of entire vector!
    double s = 0;
    for (int x : v) s += x;
    return s;
}

void program1_pass_modes() {
    cout << "=== Pass by Value vs Reference ===\n";
    int a = 10;
    cout << "Before addByValue: a=" << a << "\n";
    addByValue(a, 5);
    cout << "After  addByValue: a=" << a << " (unchanged!)\n";

    cout << "Before addByRef:   a=" << a << "\n";
    addByRef(a, 5);
    cout << "After  addByRef:   a=" << a << " (changed!)\n";

    vector<int> v = {1, 2, 3, 4, 5};
    cout << "Sum of vector: " << sumVector(v) << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 2 (BASIC): Function Overloading
// ─────────────────────────────────────────────
/*
   Same function name, different parameter types or count.
   Compiler selects correct version at COMPILE time (static dispatch).
   
   Overloading differs on: number, type, order of parameters.
   NOT distinguished by: return type alone.
*/
int multiply(int a, int b)            { return a * b; }
double multiply(double a, double b)   { return a * b; }
int multiply(int a, int b, int c)     { return a * b * c; }
string multiply(string s, int times)  {
    string result;
    for (int i = 0; i < times; i++) result += s;
    return result;
}

void program2_overloading() {
    cout << "\n=== Function Overloading ===\n";
    cout << "multiply(3, 4)        = " << multiply(3, 4)        << "\n";  // int
    cout << "multiply(2.5, 3.0)    = " << multiply(2.5, 3.0)    << "\n";  // double
    cout << "multiply(2, 3, 4)     = " << multiply(2, 3, 4)     << "\n";  // three ints
    cout << "multiply(\"ab\", 3)   = " << multiply("ab", 3)     << "\n";  // string
}

// ─────────────────────────────────────────────
//  PROGRAM 3 (BASIC): Default Arguments
// ─────────────────────────────────────────────
/*
   Default arguments must be at the RIGHTMOST positions.
   Once a default is given, all to its right must also have defaults.
*/
double power(double base, int exponent = 2, bool absoluteBase = false) {
    if (absoluteBase) base = fabs(base);
    double result = 1.0;
    for (int i = 0; i < abs(exponent); i++) result *= base;
    if (exponent < 0) result = 1.0 / result;
    return result;
}

void program3_default_args() {
    cout << "\n=== Default Arguments ===\n";
    cout << "power(3)          = " << power(3)          << "\n";  // 3^2 = 9
    cout << "power(3, 3)       = " << power(3, 3)       << "\n";  // 27
    cout << "power(-3, 2)      = " << power(-3, 2)      << "\n";  // 9
    cout << "power(-3,2,true)  = " << power(-3,2,true)  << "\n";  // 9 (abs)
    cout << "power(2, -3)      = " << power(2, -3)      << "\n";  // 0.125
}

// ─────────────────────────────────────────────
//  PROGRAM 4 (MEDIUM): Inline Functions
// ─────────────────────────────────────────────
/*
   inline: hint to compiler to replace call with function body.
   Best for: small, frequently-called functions.
   Avoids: function call overhead (stack frame creation, jump).
   
   Modern compilers: auto-inline small functions (inline hint often ignored).
   constexpr functions are always inline if evaluated at compile time.
*/
inline int maxOf(int a, int b) { return (a > b) ? a : b; }
inline bool isEven(int n) { return (n & 1) == 0; }
inline int clamp(int val, int lo, int hi) {
    return (val < lo) ? lo : (val > hi) ? hi : val;
}

void program4_inline() {
    cout << "\n=== Inline Functions ===\n";
    cout << "maxOf(7, 3)         = " << maxOf(7, 3)         << "\n";
    cout << "isEven(10)          = " << boolalpha << isEven(10) << "\n";
    cout << "clamp(150, 0, 100)  = " << clamp(150, 0, 100)  << "\n";
    cout << "clamp(-5,  0, 100)  = " << clamp(-5,  0, 100)  << "\n";
    cout << "clamp(50,  0, 100)  = " << clamp(50,  0, 100)  << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 5 (MEDIUM): Recursion - Basics
// ─────────────────────────────────────────────
// Factorial: n! = n * (n-1)! , 0! = 1
long long factorial(int n) {
    if (n <= 1) return 1;      // base case
    return n * factorial(n-1); // recursive case
}

// Fibonacci (naive recursive - O(2^n))
long long fibRecursive(int n) {
    if (n <= 1) return n;
    return fibRecursive(n-1) + fibRecursive(n-2);
}

// Fibonacci (memoized - O(n))
long long fibMemo(int n, vector<long long>& memo) {
    if (n <= 1) return n;
    if (memo[n] != -1) return memo[n];
    return memo[n] = fibMemo(n-1, memo) + fibMemo(n-2, memo);
}

// Sum of digits
int digitSum(int n) {
    if (n < 10) return n;
    return n % 10 + digitSum(n / 10);
}

void program5_recursion_basics() {
    cout << "\n=== Recursion Basics ===\n";
    for (int i = 0; i <= 10; i++) {
        cout << i << "! = " << factorial(i) << "\n";
    }

    cout << "\nFibonacci (memoized):\n";
    vector<long long> memo(50, -1);
    for (int i = 0; i < 15; i++) {
        cout << "F(" << i << ") = " << fibMemo(i, memo) << "\n";
    }

    cout << "\nDigit sum:\n";
    cout << "digitSum(12345) = " << digitSum(12345) << "\n";
    cout << "digitSum(9999)  = " << digitSum(9999)  << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 6 (MEDIUM): Recursion - Tower of Hanoi
// ─────────────────────────────────────────────
/*
   Tower of Hanoi: Move N disks from src to dst using aux.
   Rule: Never place larger disk on smaller disk.
   Moves: 2^n - 1
   Time: O(2^n)
   
   Classic recursion demonstration. FAANG: understand the recursion tree.
*/
void hanoi(int n, char src, char dst, char aux) {
    if (n == 0) return;
    hanoi(n - 1, src, aux, dst);  // move n-1 disks to aux
    cout << "Move disk " << n << " from " << src << " to " << dst << "\n";
    hanoi(n - 1, aux, dst, src);  // move n-1 disks from aux to dst
}

void program6_hanoi() {
    cout << "\n=== Tower of Hanoi (n=3) ===\n";
    hanoi(3, 'A', 'C', 'B');
    cout << "Total moves for n=3: " << (int)(pow(2, 3) - 1) << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 7 (MEDIUM): Lambda Functions (C++11)
// ─────────────────────────────────────────────
void program7_lambdas() {
    cout << "\n=== Lambda Functions ===\n";

    // Basic lambda
    auto greet = [](const string& name) {
        cout << "Hello, " << name << "!\n";
    };
    greet("World");
    greet("FAANG");

    // Lambda with capture by value
    int threshold = 5;
    auto isAboveThreshold = [threshold](int x) {
        return x > threshold;  // captures threshold by value
    };
    cout << "4 > 5? " << boolalpha << isAboveThreshold(4) << "\n";
    cout << "7 > 5? " << isAboveThreshold(7) << "\n";

    // Lambda with capture by reference (can modify)
    int count = 0;
    auto increment = [&count]() { count++; };
    increment(); increment(); increment();
    cout << "Count after 3 increments: " << count << "\n";

    // Lambda with return type deduction
    auto square = [](double x) { return x * x; };
    cout << "square(3.5) = " << square(3.5) << "\n";

    // Lambda in sort (custom comparator)
    vector<string> words = {"banana", "apple", "cherry", "date", "elderberry"};
    sort(words.begin(), words.end(), [](const string& a, const string& b) {
        return a.size() < b.size();  // sort by length
    });
    cout << "Sorted by length: ";
    for (const auto& w : words) cout << w << " ";
    cout << "\n";

    // Immediately-invoked lambda
    int result = [](int a, int b) { return a + b; }(10, 20);
    cout << "Immediately invoked lambda: 10+20=" << result << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 8 (MEDIUM): std::function & Higher-Order Functions
// ─────────────────────────────────────────────
/*
   std::function<ReturnType(ParamTypes...)>
   Can wrap: lambdas, regular functions, functors, member functions.
   Enables first-class functions (pass functions as parameters).
*/
// Higher-order function: takes a function as parameter
int applyTwice(function<int(int)> f, int x) {
    return f(f(x));
}

vector<int> transform(const vector<int>& v, function<int(int)> f) {
    vector<int> result;
    for (int x : v) result.push_back(f(x));
    return result;
}

void program8_std_function() {
    cout << "\n=== std::function & Higher-Order Functions ===\n";

    auto doubleIt = [](int x) { return x * 2; };
    auto addTen   = [](int x) { return x + 10; };

    cout << "applyTwice(double, 3) = " << applyTwice(doubleIt, 3) << "\n";  // 12
    cout << "applyTwice(add10, 5)  = " << applyTwice(addTen,   5) << "\n";  // 25

    vector<int> v = {1, 2, 3, 4, 5};
    auto doubled = transform(v, doubleIt);
    cout << "Doubled: ";
    for (int x : doubled) cout << x << " ";
    cout << "\n";

    // Function stored in std::function
    function<bool(int)> isOdd = [](int x) { return x % 2 != 0; };
    function<int(int,int)> gcdF = [&gcdF](int a, int b) -> int {
        return b == 0 ? a : gcdF(b, a % b);  // recursive lambda!
    };
    cout << "GCD(48, 18) via recursive lambda = " << gcdF(48, 18) << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 9 (HARD): Variadic Functions (C++11 Parameter Packs)
// ─────────────────────────────────────────────
/*
   Variadic templates: accept any number/type of arguments.
   Uses recursive template instantiation or fold expressions (C++17).
*/
// Base case (empty pack)
template<typename T>
T sum(T x) { return x; }

// Recursive case: peel off first argument
template<typename T, typename... Args>
T sum(T first, Args... rest) {
    return first + sum(rest...);
}

// C++17 fold expression (cleaner)
template<typename... Args>
auto sumFold(Args... args) {
    return (... + args);  // fold expression
}

// Print all args
template<typename... Args>
void printAll(Args... args) {
    ((cout << args << " "), ...);  // fold over comma operator
    cout << "\n";
}

void program9_variadic() {
    cout << "\n=== Variadic Functions (Parameter Packs) ===\n";
    cout << "sum(1,2,3,4,5)      = " << sum(1, 2, 3, 4, 5)          << "\n";
    cout << "sum(1.1,2.2,3.3)    = " << sum(1.1, 2.2, 3.3)          << "\n";
    cout << "sumFold(10,20,30,40)= " << sumFold(10, 20, 30, 40)     << "\n";
    cout << "printAll: "; printAll(1, "hello", 3.14, true, 'X');
}

// ─────────────────────────────────────────────
//  PROGRAM 10 (HARD): Recursion - Divide & Conquer
// ─────────────────────────────────────────────
/*
   Merge Sort: O(N log N) - divide array, sort halves, merge.
   Classic divide and conquer, FAANG must-know.
*/
void merge(vector<int>& arr, int left, int mid, int right) {
    vector<int> temp(right - left + 1);
    int i = left, j = mid + 1, k = 0;

    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) temp[k++] = arr[i++];
        else                  temp[k++] = arr[j++];
    }
    while (i <= mid)   temp[k++] = arr[i++];
    while (j <= right) temp[k++] = arr[j++];
    for (int x = 0; x < k; x++) arr[left + x] = temp[x];
}

void mergeSort(vector<int>& arr, int left, int right) {
    if (left >= right) return;  // base case
    int mid = left + (right - left) / 2;
    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);
    merge(arr, left, mid, right);
}

// Quick Sort
int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high];  // last element as pivot
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            swap(arr[++i], arr[j]);
        }
    }
    swap(arr[i+1], arr[high]);
    return i + 1;
}

void quickSort(vector<int>& arr, int low, int high) {
    if (low >= high) return;
    int pi = partition(arr, low, high);
    quickSort(arr, low, pi - 1);
    quickSort(arr, pi + 1, high);
}

void program10_divide_conquer() {
    cout << "\n=== Divide & Conquer: MergeSort & QuickSort ===\n";

    vector<int> arr1 = {64, 25, 12, 22, 11, 90, 3, 45};
    cout << "Original: ";
    for (int x : arr1) cout << x << " ";
    mergeSort(arr1, 0, arr1.size() - 1);
    cout << "\nMerge Sorted: ";
    for (int x : arr1) cout << x << " ";
    cout << "\n";

    vector<int> arr2 = {64, 25, 12, 22, 11, 90, 3, 45};
    quickSort(arr2, 0, arr2.size() - 1);
    cout << "Quick Sorted: ";
    for (int x : arr2) cout << x << " ";
    cout << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 11 (FAANG): Memoization & Dynamic Programming
// ─────────────────────────────────────────────
/*
   Classic DP problems implemented as recursive functions with memoization.
   LeetCode Gold: Coin Change, Climbing Stairs, Longest Common Subsequence.
*/

// Climbing Stairs (LeetCode 70): N steps, climb 1 or 2 at a time.
// dp[i] = dp[i-1] + dp[i-2]
int climbStairs(int n, vector<int>& dp) {
    if (n <= 2) return n;
    if (dp[n] != -1) return dp[n];
    return dp[n] = climbStairs(n-1, dp) + climbStairs(n-2, dp);
}

// Coin Change (LeetCode 322): min coins to make amount
int coinChange(vector<int>& coins, int amount, vector<int>& dp) {
    if (amount == 0) return 0;
    if (amount < 0)  return -1;
    if (dp[amount] != -2) return dp[amount];

    int minCoins = INT_MAX;
    for (int c : coins) {
        int sub = coinChange(coins, amount - c, dp);
        if (sub != -1) minCoins = min(minCoins, sub + 1);
    }
    return dp[amount] = (minCoins == INT_MAX) ? -1 : minCoins;
}

void program11_memoization() {
    cout << "\n=== FAANG: Memoization (DP) ===\n";

    // Climbing Stairs
    cout << "Climbing Stairs:\n";
    for (int n = 1; n <= 8; n++) {
        vector<int> dp(n + 1, -1);
        cout << "  n=" << n << " → " << climbStairs(n, dp) << " ways\n";
    }

    // Coin Change
    cout << "\nCoin Change (coins=[1,5,10,25]):\n";
    vector<int> coins = {1, 5, 10, 25};
    for (int amount : {11, 30, 41, 100}) {
        vector<int> dp(amount + 1, -2);
        cout << "  amount=" << amount << " → " << coinChange(coins, amount, dp) << " coins\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 12 (FAANG): Function Pointers & Callbacks
// ─────────────────────────────────────────────
/*
   Function pointers: pointer to a function.
   Syntax: ReturnType (*ptr)(ParamTypes...)
   
   Modern C++: prefer std::function or auto for type safety.
   But function pointers appear in C APIs and legacy code.
*/
int addF(int a, int b)  { return a + b; }
int subF(int a, int b)  { return a - b; }
int mulF(int a, int b)  { return a * b; }

void applyOperation(int a, int b, int (*op)(int, int), const string& name) {
    cout << a << " " << name << " " << b << " = " << op(a, b) << "\n";
}

void program12_function_pointers() {
    cout << "\n=== Function Pointers & Callbacks ===\n";

    // Function pointer variable
    int (*operation)(int, int) = addF;
    cout << "addF(10, 3) via pointer: " << operation(10, 3) << "\n";

    operation = mulF;
    cout << "mulF(10, 3) via pointer: " << operation(10, 3) << "\n";

    // Array of function pointers
    int (*ops[])(int, int) = {addF, subF, mulF};
    string opNames[] = {"+", "-", "*"};
    for (int i = 0; i < 3; i++) {
        applyOperation(10, 3, ops[i], opNames[i]);
    }
}

// ─────────────────────────────────────────────
//  FAANG INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1 (Easy):   What is function overloading? Is it resolved at compile or runtime?
               → Same name, different signatures. Resolved at COMPILE time (static dispatch).
                  NOT the same as function overriding (which is runtime/virtual).

  Q2 (Easy):   What is the difference between pass by value and pass by reference?
               → Value: copy made, original unchanged. Ref: direct access, can modify.
                  For large objects, pass by const reference: void f(const T& obj).

  Q3 (Medium): What are lambda captures? Explain [=], [&], [x, &y].
               → [=]: capture all local variables by value (copies made at lambda creation).
                  [&]: capture all by reference (can modify, but must outlive lambda!).
                  [x, &y]: x by value, y by reference.

  Q4 (Medium): What is tail recursion and why does it matter?
               → Recursive call is the very last action of the function.
                  Compiler can optimize to a loop (no new stack frame needed).
                  C++ doesn't guarantee TCO, but GCC/Clang optimize -O2.

  Q5 (Hard):   What is the difference between std::function and a function pointer?
               → Function pointer: C-style, only points to free functions (not lambdas with state).
                  std::function: type-erased wrapper, handles any callable (lambda, functor, function).
                  Cost: std::function has ~virtual call overhead; function pointer has none.

  Q6 (FAANG):  Implement Merge Sort with its time and space complexity.
               → Time: O(N log N) all cases. Space: O(N) auxiliary array.
                  Stable sort (preserves order of equal elements).

  Q7 (FAANG):  What is memoization and how does it relate to dynamic programming?
               → Memoization: cache results of recursive calls to avoid recomputation.
                  Top-down DP = recursion + memoization.
                  Bottom-up DP = iterative + tabulation.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "========================================\n";
    cout << "  TOPIC 8: FUNCTIONS (ADVANCED)         \n";
    cout << "========================================\n";

    program1_pass_modes();
    program2_overloading();
    program3_default_args();
    program4_inline();
    program5_recursion_basics();
    program6_hanoi();
    program7_lambdas();
    program8_std_function();
    program9_variadic();
    program10_divide_conquer();
    program11_memoization();
    program12_function_pointers();

    return 0;
}
