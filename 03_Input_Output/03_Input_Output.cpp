/*
===============================================================================
  TOPIC 3: INPUT & OUTPUT IN C++
===============================================================================

  THEORY:
  -------
  C++ I/O is handled through streams (a sequence of bytes flowing to/from a device).

  STANDARD STREAMS:
  ┌──────────┬──────────────┬─────────────────────────────────────┐
  │ Stream   │ Object       │ Purpose                             │
  ├──────────┼──────────────┼─────────────────────────────────────┤
  │ stdin    │ cin          │ Standard input  (keyboard)          │
  │ stdout   │ cout         │ Standard output (screen)            │
  │ stderr   │ cerr         │ Standard error  (screen, unbuffered)│
  │ -        │ clog         │ Standard log    (screen, buffered)  │
  └──────────┴──────────────┴─────────────────────────────────────┘

  Stream Operators:
  << (insertion operator)  → output (think of >> as arrow toward cout)
  >> (extraction operator) → input  (think of >> as arrow from cin)
  
  cout << "Hello" << " " << "World" << endl;  // chaining works!
  cin  >> a >> b >> c;                         // read multiple values

  Manipulators (from <iomanip>):
  ┌────────────────────┬───────────────────────────────────────────┐
  │ Manipulator        │ Effect                                    │
  ├────────────────────┼───────────────────────────────────────────┤
  │ endl               │ Newline + flush buffer                    │
  │ "\n"               │ Newline only (faster than endl)           │
  │ setw(n)            │ Set minimum field width                   │
  │ setprecision(n)    │ Set number of significant/decimal digits  │
  │ fixed              │ Fixed-point notation for floats           │
  │ scientific         │ Scientific notation for floats            │
  │ left / right       │ Alignment of output                       │
  │ setfill(c)         │ Fill character for padding                │
  │ hex / oct / dec    │ Number base for integers                  │
  │ boolalpha          │ Print bool as "true"/"false"              │
  │ uppercase          │ Uppercase hex digits                      │
  └────────────────────┴───────────────────────────────────────────┘

  cin >> handles whitespace implicitly (skips leading spaces/tabs/newlines).
  getline(cin, str) reads an entire line including spaces.
  
  IMPORTANT: After cin >> x, there is a '\n' left in the buffer.
  Always do cin.ignore() before getline() after cin >>.

  cin.fail() / cin.clear() / cin.ignore() for error handling.
  
  File I/O:
  #include <fstream>
  ifstream in("input.txt");   // read
  ofstream out("output.txt"); // write
  fstream  f("data.txt", ios::in | ios::out);

===============================================================================
*/

#include <iostream>
#include <string>
#include <iomanip>   // setw, setprecision, fixed, left, right, hex
#include <fstream>   // file I/O
#include <sstream>   // stringstream
#include <limits>    // numeric_limits
using namespace std;

// ─────────────────────────────────────────────
//  PROGRAM 1 (BASIC): Basic Output with cout
// ─────────────────────────────────────────────
void program1_basic_output() {
    cout << "=== Basic Output ===" << endl;

    // Different ways to print
    cout << "Hello, World!" << endl;            // endl = '\n' + flush
    cout << "Line 1\nLine 2\nLine 3\n";         // \n escape
    cout << "Sum: " << 3 + 4 << "\n";          // expressions inline
    cout << "PI ≈ " << 3.14159 << "\n";
    cout << "Char: " << 'A' << "\n";
    cout << "Bool: " << true << "\n";           // prints 1
    cout << boolalpha << "Bool: " << true << "\n";  // prints true

    // Escape sequences
    cout << "Tab:\tafter tab\n";
    cout << "Quote: \"hello\"\n";
    cout << "Backslash: \\\n";
    cout << "Bell: \a (may beep)\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 2 (BASIC): Basic Input with cin
// ─────────────────────────────────────────────
/*
   NOTE: This program requires user input. Run separately in terminal.
   Example:
   Enter name: Alice
   Enter age: 20
   Hello Alice! You are 20 years old.
*/
void program2_basic_input_DEMO() {
    // ⚠️ This is a demonstration - skipped in main() to avoid blocking
    string name;
    int age;

    cout << "Enter your name: ";
    cin >> name;                    // reads until whitespace

    cout << "Enter your age: ";
    cin >> age;

    cout << "Hello, " << name << "! You are " << age << " years old." << endl;
}

// ─────────────────────────────────────────────
//  PROGRAM 3 (BASIC): Reading Multiple Inputs
// ─────────────────────────────────────────────
void program3_multiple_inputs_DEMO() {
    int a, b, c;
    cout << "Enter three integers: ";
    cin >> a >> b >> c;  // reads space-separated values

    cout << "Sum = " << a + b + c << endl;
    cout << "Max = " << max({a, b, c}) << endl;

    // Reading a full line
    cin.ignore();  // clear leftover '\n' from previous cin
    string sentence;
    cout << "Enter a sentence: ";
    getline(cin, sentence);  // reads entire line including spaces
    cout << "You entered: " << sentence << endl;
}

// ─────────────────────────────────────────────
//  PROGRAM 4 (MEDIUM): Output Formatting with iomanip
// ─────────────────────────────────────────────
void program4_formatting() {
    cout << "\n=== Output Formatting ===" << endl;

    double pi = 3.14159265358979;
    double money = 12345.6789;

    // Floating point precision
    cout << "Default:    " << pi         << "\n";       // default (6 sig figs)
    cout << "Precision 2:" << setprecision(2) << pi << "\n";
    cout << "Precision 5:" << setprecision(5) << pi << "\n";
    cout << "Fixed 2dp:  " << fixed << setprecision(2) << money << "\n";
    cout << "Scientific: " << scientific << setprecision(3) << money << "\n";

    // Reset to default
    cout << defaultfloat << setprecision(6);

    // Field width & alignment
    cout << "\n--- Table Formatting ---" << endl;
    cout << left  << setw(15) << "Name"  << setw(5) << "Age" << setw(10) << "Score" << "\n";
    cout << string(30, '-') << "\n";
    cout << left  << setw(15) << "Alice" << setw(5) << 20    << setw(10) << 95.5   << "\n";
    cout << left  << setw(15) << "Bob"   << setw(5) << 22    << setw(10) << 87.3   << "\n";
    cout << left  << setw(15) << "Carol" << setw(5) << 19    << setw(10) << 91.0   << "\n";

    // Fill character
    cout << "\n--- Fill Character ---" << endl;
    cout << setfill('0') << setw(8) << 42 << "\n";      // 00000042
    cout << setfill('-') << setw(20) << right << "end" << "\n";

    // Number bases
    cout << "\n--- Number Bases ---" << endl;
    int n = 255;
    cout << "Decimal: " << dec << n << "\n";
    cout << "Hex:     " << hex << n << "\n";             // ff
    cout << "Hex(up): " << uppercase << hex << n << "\n"; // FF
    cout << "Octal:   " << oct << n << "\n";             // 377
    cout << dec << nouppercase;  // reset
}

// ─────────────────────────────────────────────
//  PROGRAM 5 (MEDIUM): String Stream (sstream)
// ─────────────────────────────────────────────
/*
   stringstream: treat a string as a stream
   - Parse data from strings (istringstream)
   - Build formatted strings (ostringstream)
   - Very common in FAANG interviews for parsing input
*/
void program5_stringstream() {
    cout << "\n=== StringStream ===" << endl;

    // ostringstream: build a string
    ostringstream oss;
    oss << "Value: " << 42 << ", PI: " << fixed << setprecision(2) << 3.14159;
    string result = oss.str();  // get the string
    cout << result << "\n";

    // istringstream: parse a string
    string data = "10 20.5 hello 30";
    istringstream iss(data);

    int a;
    double b;
    string word;
    int c;
    iss >> a >> b >> word >> c;
    cout << "Parsed: " << a << " | " << b << " | " << word << " | " << c << "\n";

    // Parse CSV-like data (comma-separated)
    string csv = "Alice,23,95.5";
    istringstream csvStream(csv);
    string name, ageStr, scoreStr;
    getline(csvStream, name,     ',');
    getline(csvStream, ageStr,   ',');
    getline(csvStream, scoreStr, ',');
    cout << "CSV parsed: Name=" << name << " Age=" << ageStr << " Score=" << scoreStr << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 6 (MEDIUM): File I/O
// ─────────────────────────────────────────────
void program6_file_io() {
    cout << "\n=== File I/O ===" << endl;

    // Write to file
    ofstream outFile("output_demo.txt");
    if (!outFile.is_open()) {
        cerr << "ERROR: Could not open file for writing!\n";
        return;
    }
    outFile << "Line 1: Hello from C++!\n";
    outFile << "Line 2: File I/O example.\n";
    outFile << "Line 3: Score = " << fixed << setprecision(2) << 98.75 << "\n";
    outFile.close();  // Always close! (RAII: auto-closes when goes out of scope)
    cout << "Wrote to output_demo.txt\n";

    // Read from file
    ifstream inFile("output_demo.txt");
    if (!inFile.is_open()) {
        cerr << "ERROR: Could not open file for reading!\n";
        return;
    }

    string line;
    int lineNum = 0;
    while (getline(inFile, line)) {
        lineNum++;
        cout << "Read line " << lineNum << ": " << line << "\n";
    }
    inFile.close();
}

// ─────────────────────────────────────────────
//  PROGRAM 7 (MEDIUM): cin Error Handling
// ─────────────────────────────────────────────
void program7_cin_error_handling_DEMO() {
    int x;
    cout << "Enter an integer: ";
    
    while (!(cin >> x)) {
        // cin failed (user entered non-integer like "abc")
        cin.clear();  // clear error flag
        cin.ignore(numeric_limits<streamsize>::max(), '\n');  // discard bad input
        cout << "Invalid input! Enter an integer: ";
    }
    cout << "You entered: " << x << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 8 (HARD): Fast I/O for Competitive Programming
// ─────────────────────────────────────────────
/*
   FAANG/Competitive Setup:
   
   1. ios_base::sync_with_stdio(false)
      → Unties C and C++ I/O streams (no sync overhead)
      
   2. cin.tie(NULL)
      → Unties cin from cout (no automatic flush before cin)
      
   These two lines can make I/O 10x–100x faster.
   
   After this, DO NOT mix printf/scanf with cin/cout.
   
   Reading large input example:
   - T test cases
   - For each: N numbers
   Process: O(N) per test case
*/
void program8_fast_io_example() {
    cout << "\n=== Fast I/O Demonstration ===" << endl;

    // In competitive/FAANG code, this goes at START of main:
    // ios_base::sync_with_stdio(false);
    // cin.tie(NULL);

    // Example of bulk reading pattern
    cout << "Fast I/O pattern for competitive programming:\n";
    cout << "  ios_base::sync_with_stdio(false);\n";
    cout << "  cin.tie(NULL);\n";
    cout << "  // DO NOT use printf/scanf after this!\n";

    // Reading until EOF (common in competitive programming)
    // while (cin >> x) { process x; }
    cout << "Reading until EOF: while(cin >> x) { ... }\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 9 (HARD): printf & scanf (C-style I/O)
// ─────────────────────────────────────────────
/*
   printf/scanf are C functions but work in C++.
   They are faster than cout/cin (with sync enabled) but less safe.
   FAANG interviewers sometimes use these. Know both!
   
   Format specifiers:
   %d   → int
   %ld  → long
   %lld → long long
   %f   → float
   %lf  → double
   %c   → char
   %s   → C-string (char array)
   %p   → pointer address
   %%   → literal %
*/
#include <cstdio>

void program9_printf_scanf() {
    cout << "\n=== printf / scanf (C-style) ===" << endl;

    int a = 42;
    double b = 3.14159;
    char c = 'X';

    printf("int: %d\n",     a);
    printf("long long: %lld\n", (long long)9999999999LL);
    printf("double: %.4lf\n", b);      // 4 decimal places
    printf("char: %c\n",    c);
    printf("width padded: %10d\n", a); // right-aligned in width 10
    printf("zero-padded:  %010d\n", a);// zero-padded

    // scanf example (from stdin - DEMO only)
    // int x;
    // scanf("%d", &x);  // note: &x (address of x)
    printf("scanf syntax: scanf(\"%%d\", &x);\n");
}

// ─────────────────────────────────────────────
//  PROGRAM 10 (FAANG): Parsing Integer from String (without stoi)
// ─────────────────────────────────────────────
/*
   FAANG Interview Pattern: Implement atoi()
   LeetCode 8 - String to Integer (atoi)
   
   Handle: leading whitespace, sign (+/-), digits, non-digit termination,
   overflow to INT_MAX/INT_MIN
*/
int myAtoi(const string& s) {
    int i = 0, n = s.size();
    int sign = 1;
    long long result = 0;

    // Skip leading whitespace
    while (i < n && s[i] == ' ') i++;

    // Handle sign
    if (i < n && (s[i] == '+' || s[i] == '-')) {
        sign = (s[i] == '-') ? -1 : 1;
        i++;
    }

    // Read digits
    while (i < n && isdigit(s[i])) {
        int digit = s[i] - '0';
        result = result * 10 + digit;

        // Clamp to INT range
        if (result * sign > INT_MAX) return INT_MAX;
        if (result * sign < INT_MIN) return INT_MIN;
        i++;
    }

    return (int)(sign * result);
}

void program10_faang_atoi() {
    cout << "\n=== FAANG: myAtoi() Implementation ===" << endl;
    cout << "\"42\"      → " << myAtoi("42")         << "\n";   // 42
    cout << "\"  -42\"   → " << myAtoi("  -42")      << "\n";   // -42
    cout << "\"4193abc\" → " << myAtoi("4193abc")    << "\n";   // 4193
    cout << "\"words 9\" → " << myAtoi("words 9")    << "\n";   // 0
    cout << "\"-91283..\"→ " << myAtoi("-91283472332") << "\n"; // -2147483648 (INT_MIN)
}

// ─────────────────────────────────────────────
//  FAANG INTERVIEW QUESTIONS ON I/O
// ─────────────────────────────────────────────
/*
  Q1 (Easy):   What is the difference between cout and printf?
               → cout: C++ stream, type-safe, slower without sync_with_stdio(false).
                  printf: C function, format-string based, slightly faster by default.

  Q2 (Easy):   What is the difference between endl and "\n"?
               → endl outputs '\n' AND flushes the buffer (slow).
                  "\n" outputs only the newline (fast).
                  In performance-critical code, always use "\n".

  Q3 (Medium): Why should you call cin.ignore() before getline()?
               → cin >> leaves '\n' in the buffer. getline() reads until '\n', so
                  it immediately returns empty string without cin.ignore().

  Q4 (Medium): What is a stringstream and when is it useful?
               → Acts as a string-based I/O stream. Used to:
                  1. Parse data from a string token-by-token.
                  2. Build formatted strings efficiently.
                  Common in FAANG interviews for parsing complex input.

  Q5 (Hard):   What does ios_base::sync_with_stdio(false) do?
               → Unties C (printf/scanf) and C++ (cout/cin) I/O streams.
                  By default, they are synchronized (one thread-safe, one buffered).
                  Disabling sync makes C++ I/O significantly faster.
                  WARNING: After this, do not mix printf/scanf with cin/cout.

  Q6 (FAANG):  Implement atoi(). (LeetCode 8)
               → Handle: leading spaces, optional sign, digits only,
                  stop at first non-digit, clamp to INT_MAX/INT_MIN on overflow.

  Q7 (FAANG):  How do you read until EOF in C++?
               → while (cin >> x) { process x; }
                  cin >> returns false when EOF or error is encountered.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "========================================" << endl;
    cout << "  TOPIC 3: INPUT & OUTPUT IN C++        " << endl;
    cout << "========================================" << endl;

    program1_basic_output();
    program4_formatting();
    program5_stringstream();
    program6_file_io();
    program8_fast_io_example();
    program9_printf_scanf();
    program10_faang_atoi();

    // NOTE: program2, 3, 7 are interactive (require user input)
    // Run them separately in terminal for full experience

    return 0;
}
