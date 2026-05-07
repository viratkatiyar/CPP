/*
===============================================================================
  TOPIC 7: OPERATORS IN C++ (Ternary, Arithmetic, Relational,
           Logical, Bitwise, Assignment, Misc)
===============================================================================

  THEORY:
  -------
  An operator is a symbol that performs an operation on one or more operands.

  CLASSIFICATION OF OPERATORS:
  ┌────────────────────┬────────────────────────────────────────────────┐
  │ Category           │ Operators                                      │
  ├────────────────────┼────────────────────────────────────────────────┤
  │ Arithmetic         │ +  -  *  /  %  (unary: +  -  ++  --)          │
  │ Relational         │ ==  !=  <  >  <=  >=                           │
  │ Logical            │ &&  ||  !                                      │
  │ Bitwise            │ &  |  ^  ~  <<  >>                             │
  │ Assignment         │ =  +=  -=  *=  /=  %=  &=  |=  ^=  <<=  >>= │
  │ Ternary            │ condition ? value_if_true : value_if_false     │
  │ Comma              │ ,  (evaluates left to right, returns right)   │
  │ Sizeof             │ sizeof(expression)                             │
  │ Address-of         │ &variable (address)                           │
  │ Dereference        │ *pointer (value at address)                   │
  │ Arrow              │ ptr->member                                    │
  │ Scope resolution   │ ClassName::member                              │
  │ Type cast          │ static_cast<T>, dynamic_cast<T>, etc.         │
  │ new / delete       │ Memory allocation / deallocation              │
  └────────────────────┴────────────────────────────────────────────────┘

  OPERATOR PRECEDENCE (High → Low):
  1.  :: (scope)
  2.  ()  []  .  ->  ++/-- (postfix)
  3.  ++/-- (prefix)  ~  !  -  +  &  * (unary)  sizeof  new  delete  cast
  4.  *  /  %
  5.  +  -
  6.  <<  >>
  7.  <  <=  >  >=
  8.  ==  !=
  9.  & (bitwise AND)
  10. ^ (bitwise XOR)
  11. | (bitwise OR)
  12. && (logical AND)
  13. || (logical OR)
  14. ?: (ternary)
  15. =  +=  -=  etc. (assignment)
  16. , (comma)

  TERNARY OPERATOR:
  Syntax: condition ? expr_if_true : expr_if_false
  - Returns one of two values based on condition.
  - Is an EXPRESSION (has a value), unlike if-else (a statement).
  - Can be used inline and chained.
  - Avoid deeply nested ternaries for readability.

  BITWISE OPERATORS (crucial for FAANG!):
  & (AND):  Both bits must be 1 → result 1
  | (OR):   At least one bit 1  → result 1
  ^ (XOR):  Exactly one bit 1   → result 1 (self-inverse: a^a=0, a^0=a)
  ~ (NOT):  Flips all bits (one's complement)
  << (left shift):  n << k = n × 2^k
  >> (right shift): n >> k = n / 2^k (arithmetic for signed ints)

===============================================================================
*/

#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <climits>
#include <numeric>  // accumulate
using namespace std;

// ─────────────────────────────────────────────
//  PROGRAM 1 (BASIC): Arithmetic Operators
// ─────────────────────────────────────────────
void program1_arithmetic() {
    cout << "=== Arithmetic Operators ===\n";
    int a = 17, b = 5;

    cout << "a=" << a << " b=" << b << "\n";
    cout << "a + b = " << a + b << "\n";   // 22
    cout << "a - b = " << a - b << "\n";   // 12
    cout << "a * b = " << a * b << "\n";   // 85
    cout << "a / b = " << a / b << "\n";   // 3 (integer division!)
    cout << "a % b = " << a % b << "\n";   // 2 (remainder)

    // Unary
    int c = 10;
    cout << "++c (prefix)  = " << ++c << "\n";  // 11 (increment then use)
    cout << "c-- (postfix) = " << c-- << "\n";  // 11 (use then decrement)
    cout << "c after c--   = " << c   << "\n";  // 10

    // Floating point
    double x = 7.0, y = 2.0;
    cout << "7.0 / 2.0 = " << x / y << "\n";   // 3.5 (NOT 3!)
}

// ─────────────────────────────────────────────
//  PROGRAM 2 (BASIC): Relational & Logical Operators
// ─────────────────────────────────────────────
void program2_relational_logical() {
    cout << "\n=== Relational & Logical Operators ===\n";
    int a = 5, b = 10;
    cout << boolalpha;  // print true/false instead of 1/0

    cout << "a=" << a << " b=" << b << "\n";
    cout << "a == b : " << (a == b) << "\n";  // false
    cout << "a != b : " << (a != b) << "\n";  // true
    cout << "a <  b : " << (a < b)  << "\n";  // true
    cout << "a >  b : " << (a > b)  << "\n";  // false
    cout << "a <= b : " << (a <= b) << "\n";  // true
    cout << "a >= b : " << (a >= b) << "\n";  // false

    cout << "\n--- Logical Operators ---\n";
    bool p = true, q = false;
    cout << "p=" << p << " q=" << q << "\n";
    cout << "p && q : " << (p && q) << "\n";  // false
    cout << "p || q : " << (p || q) << "\n";  // true
    cout << "!p     : " << (!p)     << "\n";  // false
    cout << "!q     : " << (!q)     << "\n";  // true

    // Short-circuit examples
    int x = 0;
    bool safe = (x != 0) && (100 / x > 5);  // safe: right side not evaluated
    cout << "Safe division check: " << safe << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 3 (BASIC): Assignment Operators
// ─────────────────────────────────────────────
void program3_assignment() {
    cout << "\n=== Assignment Operators ===\n";
    int x = 10;
    cout << "Initial x = " << x << "\n";

    x += 5;   cout << "x += 5  → " << x << "\n";   // 15
    x -= 3;   cout << "x -= 3  → " << x << "\n";   // 12
    x *= 2;   cout << "x *= 2  → " << x << "\n";   // 24
    x /= 4;   cout << "x /= 4  → " << x << "\n";   // 6
    x %= 4;   cout << "x %= 4  → " << x << "\n";   // 2

    // Bitwise assignment
    int y = 0b1010;  // binary literal (C++14)
    cout << "\n--- Bitwise Assignment ---\n";
    cout << "y = 0b1010 = " << y << "\n";
    y &= 0b1100; cout << "y &= 1100 → " << y << " (binary AND)\n";    // 0b1000 = 8
    y |= 0b0011; cout << "y |= 0011 → " << y << " (binary OR)\n";     // 0b1011 = 11
    y ^= 0b0101; cout << "y ^= 0101 → " << y << " (binary XOR)\n";    // 0b1110 = 14
    y <<= 1;     cout << "y <<= 1   → " << y << " (left shift *2)\n"; // 28
    y >>= 2;     cout << "y >>= 2   → " << y << " (right shift /4)\n";// 7
}

// ─────────────────────────────────────────────
//  PROGRAM 4 (BASIC → MEDIUM): Ternary Operator
// ─────────────────────────────────────────────
void program4_ternary() {
    cout << "\n=== Ternary Operator ( ? : ) ===\n";

    // Basic usage: shorthand for if-else
    int a = 5, b = 10;
    int larger = (a > b) ? a : b;
    cout << "Larger of " << a << " and " << b << " = " << larger << "\n";

    // In print statement
    int n = 7;
    cout << n << " is " << (n % 2 == 0 ? "even" : "odd") << "\n";

    // Absolute value
    int x = -15;
    int absX = (x < 0) ? -x : x;
    cout << "abs(" << x << ") = " << absX << "\n";

    // Chained ternary (readable up to 2 levels)
    int score = 75;
    string grade = (score >= 90) ? "A" :
                   (score >= 80) ? "B" :
                   (score >= 70) ? "C" :
                   (score >= 60) ? "D" : "F";
    cout << "Score " << score << " → Grade: " << grade << "\n";

    // Ternary in array initialization
    vector<int> arr = {1, -2, 3, -4, 5};
    cout << "Absolute values: ";
    for (int v : arr) cout << ((v < 0) ? -v : v) << " ";
    cout << "\n";

    // Ternary is an EXPRESSION - can be used in return
    // int sign(int x) { return (x > 0) ? 1 : (x < 0) ? -1 : 0; }
}

// ─────────────────────────────────────────────
//  PROGRAM 5 (MEDIUM): Bitwise Operators
// ─────────────────────────────────────────────
void printBits(int n, int bits = 8) {
    for (int i = bits - 1; i >= 0; i--) {
        cout << ((n >> i) & 1);
        if (i % 4 == 0 && i != 0) cout << "_";
    }
}

void program5_bitwise() {
    cout << "\n=== Bitwise Operators ===\n";
    int a = 12, b = 10;  // 1100 and 1010

    cout << "a = " << a << " → "; printBits(a); cout << "\n";
    cout << "b = " << b << " → "; printBits(b); cout << "\n\n";

    cout << "a & b = " << (a & b) << " → "; printBits(a & b); cout << " (AND)\n";
    cout << "a | b = " << (a | b) << " → "; printBits(a | b); cout << " (OR)\n";
    cout << "a ^ b = " << (a ^ b) << " → "; printBits(a ^ b); cout << " (XOR)\n";
    cout << "~a    = " << (~a)    << " → "; printBits(~a);    cout << " (NOT)\n";
    cout << "a << 2= " << (a << 2) << " → "; printBits(a<<2,8); cout << " (*4)\n";
    cout << "a >> 1= " << (a >> 1) << " → "; printBits(a>>1,8); cout << " (/2)\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 6 (MEDIUM): Bitwise Tricks (FAANG Gold!)
// ─────────────────────────────────────────────
void program6_bitwise_tricks() {
    cout << "\n=== Bitwise Tricks (FAANG Essential) ===\n";

    int n = 42;
    cout << "n = " << n << "\n";

    // 1. Check if even/odd
    cout << "Is even: " << ((n & 1) == 0 ? "Yes" : "No") << "\n";

    // 2. Check if power of 2
    cout << "Power of 2: " << ((n > 0 && (n & (n-1)) == 0) ? "Yes" : "No") << "\n";

    // 3. Get k-th bit (0-indexed from right)
    int k = 3;
    cout << "Bit " << k << " of " << n << ": " << ((n >> k) & 1) << "\n";

    // 4. Set k-th bit
    cout << "Set bit " << k << ":   " << (n | (1 << k)) << "\n";

    // 5. Clear k-th bit
    cout << "Clear bit " << k << ": " << (n & ~(1 << k)) << "\n";

    // 6. Toggle k-th bit
    cout << "Toggle bit " << k << ": " << (n ^ (1 << k)) << "\n";

    // 7. Count set bits (Brian Kernighan's algorithm)
    {
        int x = n, count = 0;
        while (x) { x &= (x - 1); count++; }
        cout << "Set bits in " << n << ": " << count << "\n";
    }

    // 8. Multiply/divide by power of 2
    cout << n << " * 8 = " << (n << 3) << " (n << 3)\n";
    cout << n << " / 4 = " << (n >> 2) << " (n >> 2)\n";

    // 9. Swap two numbers without temp
    int x = 15, y = 27;
    x ^= y; y ^= x; x ^= y;
    cout << "After XOR swap: x=" << x << " y=" << y << "\n";

    // 10. Find the lowest set bit
    int m = 12;  // 1100 → lowest set bit is 0100 = 4
    cout << "Lowest set bit of " << m << ": " << (m & (-m)) << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 7 (HARD): sizeof Operator
// ─────────────────────────────────────────────
void program7_sizeof() {
    cout << "\n=== sizeof Operator ===\n";

    cout << "sizeof(bool)       = " << sizeof(bool)       << " bytes\n";
    cout << "sizeof(char)       = " << sizeof(char)       << " bytes\n";
    cout << "sizeof(short)      = " << sizeof(short)      << " bytes\n";
    cout << "sizeof(int)        = " << sizeof(int)        << " bytes\n";
    cout << "sizeof(long)       = " << sizeof(long)       << " bytes\n";
    cout << "sizeof(long long)  = " << sizeof(long long)  << " bytes\n";
    cout << "sizeof(float)      = " << sizeof(float)      << " bytes\n";
    cout << "sizeof(double)     = " << sizeof(double)     << " bytes\n";
    cout << "sizeof(int*)       = " << sizeof(int*)       << " bytes (pointer)\n";

    // sizeof array vs pointer
    int arr[10];
    int* ptr = arr;
    cout << "sizeof(arr[10])    = " << sizeof(arr) << " bytes (whole array!)\n";
    cout << "sizeof(ptr)        = " << sizeof(ptr) << " bytes (just pointer)\n";
    cout << "Array length       = " << sizeof(arr)/sizeof(arr[0]) << " elements\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 8 (HARD): Comma Operator (rare but real)
// ─────────────────────────────────────────────
void program8_comma_operator() {
    cout << "\n=== Comma Operator ===\n";
    // Note: comma operator evaluates left to right, returns rightmost value
    // Compiler may warn - this is intentional demonstration
    int x = (true ? 5 : (1, 2, 3, 4));  // simplified demo: x = 5
    (void)x;  // suppress unused warning
    cout << "x = (comma demo)  → 5" << "\n" << "(Comma evaluates sequentially, returns rightmost)\n";

    // Common in for loops
    cout << "Comma in for loop: ";
    for (int i = 0, j = 10; i < j; i++, j--) {
        cout << "(" << i << "," << j << ") ";
    }
    cout << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 9 (HARD): FAANG - XOR Properties
// ─────────────────────────────────────────────
/*
   XOR Properties (FAANG Interview Arsenal):
   1. a ^ a = 0      (self-inverse)
   2. a ^ 0 = a      (identity)
   3. Commutative: a ^ b = b ^ a
   4. Associative:  a ^ (b ^ c) = (a ^ b) ^ c
   
   Classic Problems:
   - Find single number in array where every other appears twice → XOR all
   - Find missing number in [1..N] → XOR [1..N] ^ XOR[array]
   - Find two non-repeating numbers in array (harder)
*/
int findSingleNumber(const vector<int>& nums) {
    int result = 0;
    for (int x : nums) result ^= x;
    return result;
}

int findMissingNumber(const vector<int>& nums, int n) {
    int xorN = 0, xorArr = 0;
    for (int i = 1; i <= n; i++) xorN ^= i;
    for (int x : nums) xorArr ^= x;
    return xorN ^ xorArr;
}

void program9_xor_faang() {
    cout << "\n=== FAANG: XOR Applications ===\n";

    // LeetCode 136: Single Number
    vector<int> nums = {4, 1, 2, 1, 2, 4, 7, 7, 3};
    cout << "Array: ";
    for (int x : nums) cout << x << " ";
    cout << "\nSingle number: " << findSingleNumber(nums) << "\n";  // 3

    // Missing number [0..N]
    vector<int> arr = {3, 0, 1};  // missing 2 in range [0,3]
    int n = 3;
    // XOR approach
    int res = n;
    for (int i = 0; i < n; i++) res ^= i ^ arr[i];
    cout << "Missing in [0..3] from {3,0,1}: " << res << "\n";  // 2
}

// ─────────────────────────────────────────────
//  PROGRAM 10 (FAANG): Bitmask DP Concepts
// ─────────────────────────────────────────────
/*
   Bitmask: Use an integer where each bit represents a boolean state.
   Used in: subset enumeration, bitmask DP (Travel Salesman, graph coloring).
   
   Example: Enumerate all subsets of {1, 2, 3, 4}
   Each subset corresponds to a bitmask 0000..1111 (0..15).
*/
void program10_bitmask() {
    cout << "\n=== Bitmask Subset Enumeration ===\n";
    vector<int> set = {1, 2, 3, 4};
    int n = set.size();

    cout << "All subsets of {1,2,3,4}:\n";
    for (int mask = 0; mask < (1 << n); mask++) {
        cout << "{ ";
        for (int i = 0; i < n; i++) {
            if (mask & (1 << i)) {  // if i-th bit is set
                cout << set[i] << " ";
            }
        }
        cout << "} (mask=" << mask << ")\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 11 (FAANG): Operator Overloading (brief preview)
// ─────────────────────────────────────────────
/*
   C++ allows user-defined classes to overload operators.
   FAANG: Implement complex numbers, matrices, fractions.
*/
class Fraction {
public:
    int num, den;
    Fraction(int n, int d) : num(n), den(d) { reduce(); }

    void reduce() {
        // Use local gcd to avoid __gcd unsigned-only restriction on clang
        auto localGcd = [](int a, int b) -> int {
            while (b) { int t = b; b = a % b; a = t; } return a;
        };
        int g = localGcd(abs(num), abs(den));
        num /= g; den /= g;
        if (den < 0) { num = -num; den = -den; }
    }

    Fraction operator+(const Fraction& other) const {
        return Fraction(num * other.den + other.num * den, den * other.den);
    }
    Fraction operator*(const Fraction& other) const {
        return Fraction(num * other.num, den * other.den);
    }
    bool operator==(const Fraction& other) const {
        return num == other.num && den == other.den;
    }

    void print() const { cout << num << "/" << den; }
};

void program11_operator_overloading() {
    cout << "\n=== Operator Overloading (Fraction) ===\n";
    Fraction a(1, 2), b(1, 3);
    cout << "1/2 + 1/3 = "; (a + b).print(); cout << "\n";
    cout << "1/2 * 1/3 = "; (a * b).print(); cout << "\n";
    cout << "1/2 == 2/4: " << boolalpha << (a == Fraction(2, 4)) << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 12 (FAANG): Bit Manipulation - Count Set Bits (popcount)
// ─────────────────────────────────────────────
/*
   Counting set bits efficiently:
   1. Naive: shift and check - O(log n)
   2. Brian Kernighan: n & (n-1) clears lowest bit - O(popcount)
   3. Lookup table / __builtin_popcount() - O(1)
*/
int countBitsNaive(int n) {
    int count = 0;
    while (n) { count += (n & 1); n >>= 1; }
    return count;
}

int countBitsBK(int n) {  // Brian Kernighan
    int count = 0;
    while (n) { n &= (n - 1); count++; }
    return count;
}

void program12_popcount() {
    cout << "\n=== Popcount (Set Bits) ===\n";
    vector<int> tests = {0, 1, 7, 255, 1023, 12345};
    cout << "Number | Naive | BK | __builtin\n";
    for (int n : tests) {
        cout << n << "      | " << countBitsNaive(n)
             << "     | " << countBitsBK(n)
             << "  | " << __builtin_popcount(n) << "\n";
    }
}

// ─────────────────────────────────────────────
//  FAANG INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1 (Easy):   What is the ternary operator? When should you NOT use it?
               → Condition ? val_true : val_false.
                  Avoid when: deeply nested (hurts readability), or when side effects
                  differ between branches (use if-else for clarity).

  Q2 (Easy):   What is the difference between prefix and postfix ++?
               → Prefix (++x): increment first, then use value. Returns new value.
                  Postfix (x++): use value first, then increment. Returns old value.
                  Prefer prefix in loops (no temp copy needed): for(auto it=beg; it!=end; ++it)

  Q3 (Medium): What does n & (n-1) do?
               → Clears the lowest set bit of n. If result is 0, n is a power of 2.
                  Used in Brian Kernighan's bit counting algorithm.

  Q4 (Medium): How do you check if the k-th bit is set?
               → (n >> k) & 1  — shift n right by k positions, check LSB.

  Q5 (Hard):   How does XOR help find the single non-repeating element?
               → XOR all elements. Pairs cancel (a^a=0), leaving the single element.
                  Time O(N), Space O(1). LeetCode 136.

  Q6 (Hard):   Enumerate all subsets of size N using bitmask.
               → Iterate mask from 0 to 2^N - 1.
                  For each mask, if bit i is set, element i is in the subset.
                  Total 2^N subsets.

  Q7 (FAANG):  What is __builtin_popcount() in GCC?
               → Built-in function to count set bits in an integer.
                  Very fast (uses hardware POPCNT instruction on modern CPUs).
                  Use in competitive programming. In C++20 use std::popcount().

  Q8 (FAANG):  Explain operator overloading in C++.
               → C++ allows redefining built-in operators for user-defined types.
                  Enables intuitive usage: frac1 + frac2, vec1 == vec2, etc.
                  Cannot overload: . :: ?: sizeof alignof typeid.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "========================================\n";
    cout << "  TOPIC 7: OPERATORS IN C++             \n";
    cout << "  (Ternary, Bitwise, All Types)          \n";
    cout << "========================================\n";

    program1_arithmetic();
    program2_relational_logical();
    program3_assignment();
    program4_ternary();
    program5_bitwise();
    program6_bitwise_tricks();
    program7_sizeof();
    program8_comma_operator();
    program9_xor_faang();
    program10_bitmask();
    program11_operator_overloading();
    program12_popcount();

    return 0;
}
