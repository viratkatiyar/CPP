/*
===============================================================================
  TOPIC 5: CONTROL FLOW - LOOPS IN C++
===============================================================================

  THEORY:
  -------
  Loops allow repeated execution of a block of code.

  THREE LOOP TYPES IN C++:
  ┌────────────┬──────────────────────────────────────────────────┐
  │ Loop Type  │ When to Use                                      │
  ├────────────┼──────────────────────────────────────────────────┤
  │ for        │ Known number of iterations / index-based        │
  │ while      │ Unknown iterations, condition checked FIRST      │
  │ do-while   │ Unknown iterations, runs AT LEAST ONCE          │
  └────────────┴──────────────────────────────────────────────────┘

  SYNTAX:
  ──────
  // for loop
  for (initialization; condition; update) {
      // body
  }

  // while loop
  while (condition) {
      // body
  }

  // do-while loop
  do {
      // body (executes at least once)
  } while (condition);

  // Range-based for loop (C++11)
  for (auto element : container) {
      // body
  }

  LOOP CONTROL STATEMENTS:
  break      → immediately exits the loop
  continue   → skips rest of body, goes to next iteration
  goto       → jumps to a label (avoid in modern C++)

  NESTED LOOPS:
  Loops can be nested. Time complexity = product of iterations.
  Break/continue affects only the innermost enclosing loop.

  INFINITE LOOP:
  for (;;) { ... }     // same as while(true)
  while (true) { ... }
  Use break to exit.

  LOOP COMPLEXITY PATTERNS (FAANG):
  O(N)     - single loop
  O(N²)    - nested loops (brute force)
  O(N log N) - loop with binary search / divide and conquer
  O(log N) - halving the search space each iteration

  RANGE-BASED FOR (C++11):
  for (const auto& x : vec)  // read-only reference
  for (auto& x : vec)         // mutable reference (can modify)
  for (auto x : vec)          // copy (safe but slower for large types)

===============================================================================
*/

#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <numeric>  // accumulate
using namespace std;

// ─────────────────────────────────────────────
//  PROGRAM 1 (BASIC): for loop - Print 1 to N
// ─────────────────────────────────────────────
void program1_basic_for(int n) {
    cout << "Numbers 1 to " << n << ": ";
    for (int i = 1; i <= n; i++) {
        cout << i;
        if (i < n) cout << " ";
    }
    cout << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 2 (BASIC): Sum of N numbers
// ─────────────────────────────────────────────
void program2_sum(int n) {
    long long sum = 0;
    for (int i = 1; i <= n; i++) {
        sum += i;
    }
    cout << "Sum(1.." << n << ") = " << sum << "\n";
    // Formula: n*(n+1)/2
    cout << "Formula: " << (long long)n * (n + 1) / 2 << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 3 (BASIC): while loop - Digit Count
// ─────────────────────────────────────────────
void program3_digit_count(int n) {
    if (n == 0) { cout << "0 has 1 digit\n"; return; }
    int count = 0;
    int temp = abs(n);  // handle negatives
    while (temp > 0) {
        temp /= 10;
        count++;
    }
    cout << n << " has " << count << " digits\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 4 (BASIC): do-while - Menu Simulation
// ─────────────────────────────────────────────
void program4_do_while_demo() {
    // Simulates a menu that runs at least once
    cout << "\n--- do-while menu demo ---\n";
    int choice = 3;  // simulate user choosing 3 (Exit)
    do {
        cout << "1. Add  2. Delete  3. Exit\n";
        cout << "Simulated choice: " << choice << "\n";
        if (choice == 1) cout << "Adding...\n";
        else if (choice == 2) cout << "Deleting...\n";
    } while (choice != 3);
    cout << "Exited menu.\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 5 (BASIC): Multiplication Table
// ─────────────────────────────────────────────
void program5_multiplication_table(int n) {
    cout << "\n--- Multiplication Table of " << n << " ---\n";
    for (int i = 1; i <= 10; i++) {
        cout << n << " x " << i << " = " << n * i << "\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 6 (MEDIUM): Nested Loops - Star Patterns
// ─────────────────────────────────────────────
void program6_star_patterns(int rows) {
    cout << "\n--- Right Triangle ---\n";
    for (int i = 1; i <= rows; i++) {
        for (int j = 1; j <= i; j++) {
            cout << "* ";
        }
        cout << "\n";
    }

    cout << "--- Pyramid ---\n";
    for (int i = 1; i <= rows; i++) {
        // Leading spaces
        for (int j = i; j < rows; j++) cout << " ";
        // Stars
        for (int j = 1; j <= 2 * i - 1; j++) cout << "*";
        cout << "\n";
    }

    cout << "--- Number Pattern ---\n";
    for (int i = 1; i <= rows; i++) {
        for (int j = 1; j <= i; j++) {
            cout << j << " ";
        }
        cout << "\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 7 (MEDIUM): break & continue
// ─────────────────────────────────────────────
void program7_break_continue() {
    cout << "\n--- break: stop at first multiple of 7 ---\n";
    for (int i = 1; i <= 50; i++) {
        if (i % 7 == 0) {
            cout << "First multiple of 7: " << i << "\n";
            break;
        }
    }

    cout << "--- continue: skip multiples of 3 (1-20) ---\n";
    for (int i = 1; i <= 20; i++) {
        if (i % 3 == 0) continue;  // skip
        cout << i << " ";
    }
    cout << "\n";

    // Labeled break simulation (C++ doesn't have labeled break)
    // Use goto or a flag to break outer loop
    cout << "--- Breaking outer loop using flag ---\n";
    bool found = false;
    for (int i = 0; i < 5 && !found; i++) {
        for (int j = 0; j < 5 && !found; j++) {
            if (i + j == 6) {
                cout << "Found i=" << i << " j=" << j << " where i+j=6\n";
                found = true;
            }
        }
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 8 (MEDIUM): GCD using while loop (Euclidean Algorithm)
// ─────────────────────────────────────────────
/*
   Euclidean Algorithm: GCD(a, b) = GCD(b, a % b) until b = 0.
   Time Complexity: O(log(min(a,b)))
   
   FAANG: Used in fraction reduction, LCM computation, etc.
*/
int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

int lcm(int a, int b) {
    return (long long)a / gcd(a, b) * b;  // avoid overflow: divide first
}

void program8_gcd_lcm() {
    cout << "\n--- GCD & LCM ---\n";
    cout << "GCD(48, 18) = " << gcd(48, 18) << "\n";   // 6
    cout << "LCM(48, 18) = " << lcm(48, 18) << "\n";   // 144
    cout << "GCD(100, 75) = " << gcd(100, 75) << "\n"; // 25
}

// ─────────────────────────────────────────────
//  PROGRAM 9 (MEDIUM): Fibonacci Sequence
// ─────────────────────────────────────────────
void program9_fibonacci(int n) {
    cout << "\n--- Fibonacci (first " << n << " terms) ---\n";
    long long a = 0, b = 1;
    for (int i = 0; i < n; i++) {
        cout << a;
        if (i < n - 1) cout << " ";
        long long next = a + b;
        a = b;
        b = next;
    }
    cout << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 10 (MEDIUM): Prime Numbers (Sieve of Eratosthenes)
// ─────────────────────────────────────────────
/*
   Sieve of Eratosthenes: Find all primes up to N.
   Time: O(N log log N), Space: O(N)
   
   Algorithm:
   1. Create bool array isPrime[0..N], all true initially
   2. Set isPrime[0] = isPrime[1] = false
   3. For i from 2 to sqrt(N):
      If isPrime[i]: mark all multiples of i (starting i*i) as false
   4. Remaining true indices are prime
*/
void program10_sieve(int n) {
    cout << "\n--- Sieve of Eratosthenes (primes ≤ " << n << ") ---\n";
    vector<bool> isPrime(n + 1, true);
    isPrime[0] = isPrime[1] = false;

    for (int i = 2; (long long)i * i <= n; i++) {
        if (isPrime[i]) {
            for (int j = i * i; j <= n; j += i) {
                isPrime[j] = false;
            }
        }
    }

    cout << "Primes: ";
    for (int i = 2; i <= n; i++) {
        if (isPrime[i]) cout << i << " ";
    }
    cout << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 11 (HARD): Range-based for + algorithms
// ─────────────────────────────────────────────
void program11_range_based_for() {
    cout << "\n--- Range-Based for Loop (C++11) ---\n";
    vector<int> v = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Sum all elements
    long long sum = 0;
    for (const auto& x : v) sum += x;
    cout << "Sum = " << sum << "\n";

    // Modify elements (needs reference)
    for (auto& x : v) x *= 2;
    cout << "Doubled: ";
    for (const auto& x : v) cout << x << " ";
    cout << "\n";

    // With index (C++20: ranges, or workaround)
    int idx = 0;
    cout << "With index: ";
    for (const auto& x : v) {
        cout << "[" << idx++ << "]=" << x << " ";
    }
    cout << "\n";

    // Looping over 2D vector
    vector<vector<int>> matrix = {{1,2,3},{4,5,6},{7,8,9}};
    cout << "Matrix:\n";
    for (const auto& row : matrix) {
        for (const auto& val : row) {
            cout << val << " ";
        }
        cout << "\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 12 (HARD): Binary Search (O(log N) loop)
// ─────────────────────────────────────────────
/*
   Binary Search: Find target in sorted array.
   Classic FAANG interview algorithm.
   Time: O(log N), Space: O(1)
   
   Key insights:
   - mid = left + (right - left) / 2  (avoids overflow vs (left+right)/2)
   - After loop: left == right (insertion position)
*/
int binarySearch(const vector<int>& arr, int target) {
    int left = 0, right = (int)arr.size() - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;  // overflow-safe!
        if (arr[mid] == target) return mid;
        if (arr[mid] <  target) left  = mid + 1;
        else                    right = mid - 1;
    }
    return -1;  // not found
}

void program12_binary_search() {
    cout << "\n--- Binary Search ---\n";
    vector<int> arr = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    cout << "Array: ";
    for (int x : arr) cout << x << " ";
    cout << "\n";

    cout << "Search 23: index " << binarySearch(arr, 23)  << "\n";  // 5
    cout << "Search 72: index " << binarySearch(arr, 72)  << "\n";  // 8
    cout << "Search 99: index " << binarySearch(arr, 99)  << "\n";  // -1
}

// ─────────────────────────────────────────────
//  PROGRAM 13 (FAANG): Two Pointers Technique
// ─────────────────────────────────────────────
/*
   Two Pointers: Use two indices moving toward each other.
   Time: O(N), Space: O(1)
   
   Classic problems: Two Sum (sorted), Reverse array, Palindrome
*/
bool isPalindrome(const string& s) {
    int left = 0, right = (int)s.size() - 1;
    while (left < right) {
        if (s[left] != s[right]) return false;
        left++;
        right--;
    }
    return true;
}

// Find pair with target sum in sorted array
pair<int,int> twoSum(const vector<int>& arr, int target) {
    int left = 0, right = (int)arr.size() - 1;
    while (left < right) {
        int sum = arr[left] + arr[right];
        if (sum == target) return {left, right};
        if (sum <  target) left++;
        else               right--;
    }
    return {-1, -1};
}

void program13_two_pointers() {
    cout << "\n--- FAANG: Two Pointers ---\n";

    // Palindrome
    vector<string> words = {"racecar", "hello", "madam", "level", "world"};
    for (const auto& w : words) {
        cout << "\"" << w << "\" is" << (isPalindrome(w) ? "" : " NOT") << " palindrome\n";
    }

    // Two Sum
    vector<int> sorted = {1, 3, 5, 7, 9, 11, 13};
    auto [i, j] = twoSum(sorted, 14);
    if (i != -1) cout << "Two sum 14: arr[" << i << "]=" << sorted[i] << " + arr[" << j << "]=" << sorted[j] << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 14 (FAANG): Sliding Window Technique
// ─────────────────────────────────────────────
/*
   Sliding Window: Move a fixed/variable-size window across array.
   Time: O(N), Space: O(1) or O(K)
   
   Example: Max sum subarray of size K
*/
int maxSumSubarray(const vector<int>& arr, int k) {
    int n = arr.size();
    if (n < k) return -1;

    // Compute first window
    int windowSum = 0;
    for (int i = 0; i < k; i++) windowSum += arr[i];

    int maxSum = windowSum;

    // Slide the window
    for (int i = k; i < n; i++) {
        windowSum += arr[i] - arr[i - k];  // add new, remove old
        maxSum = max(maxSum, windowSum);
    }
    return maxSum;
}

void program14_sliding_window() {
    cout << "\n--- FAANG: Sliding Window (Max Sum of K=3) ---\n";
    vector<int> arr = {2, 1, 5, 1, 3, 2};
    cout << "Array: ";
    for (int x : arr) cout << x << " ";
    cout << "\n";
    cout << "Max sum of 3 consecutive: " << maxSumSubarray(arr, 3) << "\n";  // 9
}

// ─────────────────────────────────────────────
//  FAANG INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1 (Easy):   What is the difference between while and do-while?
               → while checks condition BEFORE executing body.
                  do-while executes body first, then checks → runs at least once.

  Q2 (Easy):   What does break do inside a loop?
               → Immediately exits the innermost enclosing loop.

  Q3 (Medium): What does continue do?
               → Skips the rest of the loop body and goes to the next iteration.

  Q4 (Medium): How do you break out of a nested loop in C++?
               → Use a flag variable, goto (controversial), or restructure into a function.

  Q5 (Hard):   What is the Sieve of Eratosthenes and its complexity?
               → Algorithm to find all primes ≤ N.
                  Time: O(N log log N), Space: O(N).

  Q6 (Hard):   Why is mid = left + (right-left)/2 better than (left+right)/2?
               → (left+right)/2 can overflow if both are large positive ints.
                  left + (right-left)/2 never overflows (right-left ≤ INT_MAX always).

  Q7 (FAANG):  Explain Two Pointers technique with example.
               → Use two indices from start & end moving inward.
                  Solves: palindrome check, two-sum in sorted array, etc.
                  Time: O(N), vs O(N²) brute force.

  Q8 (FAANG):  Explain Sliding Window with example.
               → Maintain a window of size k, slide from left to right.
                  Instead of recomputing whole window: add new, remove old element.
                  Reduces O(N*K) to O(N).
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "========================================\n";
    cout << "  TOPIC 5: CONTROL FLOW - LOOPS        \n";
    cout << "========================================\n";

    cout << "\n--- Prog 1: for loop ---\n";
    program1_basic_for(15);

    cout << "\n--- Prog 2: Sum 1 to N ---\n";
    program2_sum(100);

    cout << "\n--- Prog 3: Digit Count ---\n";
    program3_digit_count(123456789);
    program3_digit_count(-42);
    program3_digit_count(0);

    program4_do_while_demo();

    cout << "\n--- Prog 5: Multiplication Table ---\n";
    program5_multiplication_table(7);

    cout << "\n--- Prog 6: Patterns ---\n";
    program6_star_patterns(5);

    program7_break_continue();
    program8_gcd_lcm();

    cout << "\n--- Prog 9: Fibonacci ---\n";
    program9_fibonacci(12);

    program10_sieve(50);
    program11_range_based_for();
    program12_binary_search();
    program13_two_pointers();
    program14_sliding_window();

    return 0;
}
