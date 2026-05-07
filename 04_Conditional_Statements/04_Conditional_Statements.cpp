/*
===============================================================================
  TOPIC 4: CONDITIONAL STATEMENTS IN C++
===============================================================================

  THEORY:
  -------
  Conditional statements allow a program to make decisions and execute
  different code based on conditions (boolean expressions).

  TYPES OF CONDITIONAL STATEMENTS:
  1. if statement
  2. if-else statement
  3. if-else if-else (ladder)
  4. Nested if-else
  5. Ternary operator (covered in Topic 7)
  6. switch statement (covered in Topic 6)

  SYNTAX:
  ──────
  // Simple if
  if (condition) {
      // executes if condition is true
  }

  // if-else
  if (condition) {
      // executes if true
  } else {
      // executes if false
  }

  // if-else if ladder
  if (condition1) {
      // ...
  } else if (condition2) {
      // ...
  } else if (condition3) {
      // ...
  } else {
      // none matched
  }

  RELATIONAL OPERATORS:
  ==  (equal to)
  !=  (not equal to)
  <   (less than)
  >   (greater than)
  <=  (less than or equal to)
  >=  (greater than or equal to)

  LOGICAL OPERATORS:
  &&  (AND) – both must be true
  ||  (OR)  – at least one must be true
  !   (NOT) – negates the condition

  SHORT-CIRCUIT EVALUATION:
  - In A && B: if A is false, B is NOT evaluated
  - In A || B: if A is true,  B is NOT evaluated
  This is crucial for avoiding null pointer dereferences:
    if (ptr != nullptr && ptr->value > 0)  // safe due to short-circuit

  IMPORTANT GOTCHAS:
  - = is assignment, == is comparison. if (x = 5) is always true (UB-like)!
  - Prefer: if (5 == x) to catch this at compile time (Yoda condition)
  - Floating point comparison: never use == for doubles!
    Instead use: fabs(a - b) < epsilon

===============================================================================
*/

#include <iostream>
#include <string>
#include <cmath>    // fabs
#include <climits>  // INT_MAX
#include <algorithm>
using namespace std;

// ─────────────────────────────────────────────
//  PROGRAM 1 (BASIC): if-else (Even/Odd)
// ─────────────────────────────────────────────
void program1_even_odd(int n) {
    if (n % 2 == 0) {
        cout << n << " is Even.\n";
    } else {
        cout << n << " is Odd.\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 2 (BASIC): if-else (Positive/Negative/Zero)
// ─────────────────────────────────────────────
void program2_sign_check(int n) {
    if (n > 0) {
        cout << n << " is Positive.\n";
    } else if (n < 0) {
        cout << n << " is Negative.\n";
    } else {
        cout << "The number is Zero.\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 3 (BASIC): Largest of Three Numbers
// ─────────────────────────────────────────────
void program3_largest_of_three(int a, int b, int c) {
    int largest;
    if (a >= b && a >= c) {
        largest = a;
    } else if (b >= a && b >= c) {
        largest = b;
    } else {
        largest = c;
    }
    cout << "Largest of " << a << ", " << b << ", " << c << " = " << largest << "\n";

    // Cleaner using max()
    cout << "Using std::max: " << max({a, b, c}) << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 4 (BASIC): Grade Calculator
// ─────────────────────────────────────────────
void program4_grade(int marks) {
    string grade;
    if (marks >= 90) {
        grade = "A+";
    } else if (marks >= 80) {
        grade = "A";
    } else if (marks >= 70) {
        grade = "B";
    } else if (marks >= 60) {
        grade = "C";
    } else if (marks >= 50) {
        grade = "D";
    } else {
        grade = "F (Fail)";
    }
    cout << "Marks " << marks << " → Grade: " << grade << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 5 (BASIC): Leap Year Check
// ─────────────────────────────────────────────
/*
   Leap Year Rules:
   1. Divisible by 4 → leap year
   2. UNLESS divisible by 100 → NOT leap year
   3. UNLESS divisible by 400 → IS leap year
   
   Combined: (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)
*/
void program5_leap_year(int year) {
    bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    cout << year << " is " << (isLeap ? "a Leap Year" : "NOT a Leap Year") << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 6 (MEDIUM): Nested if-else (Triangle Type)
// ─────────────────────────────────────────────
/*
   Triangle classification:
   1. Valid triangle: sum of any two sides > third side
   2. Equilateral: all sides equal
   3. Isosceles: exactly two sides equal
   4. Scalene: all sides different
   5. Right-angled: a² + b² = c² (sort first!)
*/
void program6_triangle_type(int a, int b, int c) {
    // Validity check
    if (a <= 0 || b <= 0 || c <= 0) {
        cout << "Invalid: sides must be positive\n";
        return;
    }
    if (a + b <= c || b + c <= a || a + c <= b) {
        cout << "Not a valid triangle (triangle inequality failed)\n";
        return;
    }

    // Type
    if (a == b && b == c) {
        cout << "Equilateral triangle\n";
    } else if (a == b || b == c || a == c) {
        cout << "Isosceles triangle\n";
    } else {
        cout << "Scalene triangle\n";
    }

    // Right-angled check: sort sides first
    int sides[3] = {a, b, c};
    sort(sides, sides + 3);
    long long sq = (long long)sides[2] * sides[2];
    long long sumSq = (long long)sides[0] * sides[0] + (long long)sides[1] * sides[1];
    if (sq == sumSq) {
        cout << "Also: Right-angled triangle\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 7 (MEDIUM): Floating Point Comparison (FAANG Gotcha!)
// ─────────────────────────────────────────────
/*
   NEVER use == to compare floating point numbers!
   0.1 + 0.2 ≠ 0.3 in binary floating point!
   
   Instead, check if |a - b| < epsilon
*/
void program7_float_comparison() {
    double a = 0.1 + 0.2;
    double b = 0.3;

    cout << "\n=== Floating Point Comparison ===" << "\n";
    cout << "0.1 + 0.2       = " << a << "\n";
    cout << "0.3             = " << b << "\n";
    cout << "Direct == check: " << (a == b ? "Equal" : "NOT equal") << " (WRONG!)\n";

    // Correct way: epsilon comparison
    const double EPSILON = 1e-9;  // tolerance
    if (fabs(a - b) < EPSILON) {
        cout << "Epsilon check:   Equal (CORRECT!)" << "\n";
    } else {
        cout << "Epsilon check:   Not equal" << "\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 8 (MEDIUM): Short-Circuit Evaluation
// ─────────────────────────────────────────────
void program8_short_circuit() {
    cout << "\n=== Short-Circuit Evaluation ===" << "\n";

    int* ptr = nullptr;
    int arr[] = {1, 2, 3};
    int index = 5;
    int n = 3;

    // Safe null pointer check using short-circuit
    // If ptr == nullptr, the right side is NOT evaluated → no crash!
    if (ptr != nullptr && *ptr > 0) {
        cout << "Value: " << *ptr << "\n";
    } else {
        cout << "Pointer is null (short-circuit saved us!)\n";
    }

    // Safe array bounds check
    if (index >= 0 && index < n && arr[index] > 0) {
        cout << "arr[" << index << "] = " << arr[index] << "\n";
    } else {
        cout << "Index out of bounds (short-circuit saved us!)\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 9 (HARD): if constexpr (C++17 - Compile-Time Conditions)
// ─────────────────────────────────────────────
/*
   if constexpr evaluates condition at COMPILE TIME.
   Used in template metaprogramming.
   The non-taken branch is NOT compiled at all (no syntax errors in dead code!).
*/
template <typename T>
void program9_if_constexpr(T value) {
    if constexpr (is_integral_v<T>) {
        cout << "Integer type: " << value << " | doubled = " << value * 2 << "\n";
    } else if constexpr (is_floating_point_v<T>) {
        cout << "Float type:   " << value << " | sqrt = " << sqrt(value) << "\n";
    } else {
        cout << "Other type:   " << value << "\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 10 (HARD): FizzBuzz (Classic FAANG Interview)
// ─────────────────────────────────────────────
/*
   FizzBuzz: Print 1 to N.
   - If divisible by 3: print "Fizz"
   - If divisible by 5: print "Buzz"
   - If divisible by 15: print "FizzBuzz"
   - Else: print the number
   
   Google/FAANG: Often asked as a sanity test.
   Trick: Check 15 FIRST (or combined), then 3, then 5.
*/
void program10_fizzbuzz(int n) {
    cout << "\n=== FizzBuzz (1 to " << n << ") ===" << "\n";
    for (int i = 1; i <= n; i++) {
        if (i % 15 == 0) {         // check 15 first!
            cout << "FizzBuzz";
        } else if (i % 3 == 0) {
            cout << "Fizz";
        } else if (i % 5 == 0) {
            cout << "Buzz";
        } else {
            cout << i;
        }
        cout << " ";
    }
    cout << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 11 (FAANG): Find if a number is power of 2
// ─────────────────────────────────────────────
/*
   Approach 1 (if-else): n > 0 && (n & (n-1)) == 0
   
   WHY? Powers of 2 in binary have exactly ONE bit set:
   1  = 0001
   2  = 0010
   4  = 0100
   8  = 1000
   n-1 flips all bits at and below the lowest set bit.
   n & (n-1) clears the lowest set bit.
   If result is 0, only one bit was set → power of 2.
*/
bool isPowerOfTwo(int n) {
    return n > 0 && (n & (n - 1)) == 0;
}

void program11_power_of_two() {
    cout << "\n=== FAANG: Power of Two ===" << "\n";
    for (int x : {1, 2, 3, 4, 5, 8, 10, 16, 100, 1024}) {
        cout << x << " is" << (isPowerOfTwo(x) ? "" : " NOT") << " a power of 2\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 12 (FAANG): Valid Parentheses Check (conditional logic)
// ─────────────────────────────────────────────
/*
   Given a string of just one type of bracket '(' and ')',
   check if it's balanced.
   (Full version with stacks is in Stacks topic)
   
   Simple count approach: track open count.
   If count < 0 at any point, or count != 0 at end → invalid.
*/
bool isBalanced(const string& s) {
    int count = 0;
    for (char c : s) {
        if (c == '(') {
            count++;
        } else if (c == ')') {
            count--;
            if (count < 0) return false;  // more close than open
        }
    }
    return count == 0;
}

void program12_balanced_parens() {
    cout << "\n=== FAANG: Balanced Parentheses ===" << "\n";
    vector<string> tests = {"(())", "()()", "(()", "((()))(", "()"};
    for (auto& s : tests) {
        cout << "\"" << s << "\" → " << (isBalanced(s) ? "Balanced" : "NOT balanced") << "\n";
    }
}

// ─────────────────────────────────────────────
//  FAANG INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1 (Easy):   What is the difference between = and ==?
               → = is the assignment operator. == is the equality comparison.
                  if(x = 5) assigns 5 to x and evaluates x == 0 ? Do NOT do this.

  Q2 (Easy):   What is short-circuit evaluation?
               → In &&, if left side is false, right is skipped.
                  In ||, if left side is true, right is skipped.
                  Used to avoid null pointer dereference and division by zero.

  Q3 (Medium): How do you correctly compare two floating point numbers?
               → Use fabs(a - b) < epsilon where epsilon is a small tolerance (1e-9).
                  Direct == comparison is unreliable due to binary representation errors.

  Q4 (Medium): What is a common mistake in the FizzBuzz problem?
               → Checking % 3 or % 5 before % 15.
                  Since 15%3==0 and 15%5==0, you must check % 15 FIRST.

  Q5 (Hard):   Implement isPowerOfTwo() with a single line.
               → return n > 0 && (n & (n-1)) == 0;
                  Powers of 2 have exactly one bit set; n-1 flips all lower bits.

  Q6 (FAANG):  What is if constexpr and how does it differ from regular if?
               → if constexpr is evaluated at compile time. The non-taken branch
                  is completely eliminated and not compiled. Used in templates to
                  handle different types without runtime overhead.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "========================================\n";
    cout << "  TOPIC 4: CONDITIONAL STATEMENTS      \n";
    cout << "========================================\n";

    cout << "\n--- Prog 1: Even/Odd ---\n";
    program1_even_odd(13);
    program1_even_odd(20);

    cout << "\n--- Prog 2: Sign Check ---\n";
    program2_sign_check(-5);
    program2_sign_check(7);
    program2_sign_check(0);

    cout << "\n--- Prog 3: Largest of Three ---\n";
    program3_largest_of_three(10, 25, 17);

    cout << "\n--- Prog 4: Grade Calculator ---\n";
    for (int m : {95, 83, 72, 61, 50, 30}) {
        program4_grade(m);
    }

    cout << "\n--- Prog 5: Leap Year ---\n";
    for (int y : {2000, 1900, 2024, 2023, 1600}) {
        program5_leap_year(y);
    }

    cout << "\n--- Prog 6: Triangle Type ---\n";
    program6_triangle_type(5, 5, 5);
    program6_triangle_type(3, 4, 5);
    program6_triangle_type(5, 5, 3);
    program6_triangle_type(3, 4, 6);

    program7_float_comparison();
    program8_short_circuit();

    cout << "\n--- Prog 9: if constexpr ---\n";
    program9_if_constexpr(42);
    program9_if_constexpr(3.14);
    program9_if_constexpr(string("hello"));

    program10_fizzbuzz(20);
    program11_power_of_two();
    program12_balanced_parens();

    return 0;
}
