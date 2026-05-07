/*
===============================================================================
  TOPIC 9: ARRAYS & STRINGS IN C++
  Folder: 09_Arrays_Strings/
===============================================================================

  THEORY — ARRAYS:
  ─────────────────────────────────────────────────────────────────
  An array is a fixed-size, contiguous block of elements of the same type.

  Declaration:
    type name[SIZE];               // uninitialized (stack)
    type name[SIZE] = {};          // zero-initialized
    type name[] = {1, 2, 3};       // size deduced from initializer
    type name[SIZE] = {1, 2, 3};   // rest zero-initialized

  Memory Layout (int arr[5]):
  ┌────┬────┬────┬────┬────┐
  │ 0  │ 1  │ 2  │ 3  │ 4  │  ← indices (0-based)
  ├────┼────┼────┼────┼────┤
  │ a0 │ a1 │ a2 │ a3 │ a4 │  ← values
  └────┴────┴────┴────┴────┘
   ↑ arr (pointer to first element)

  Key Properties:
  - Contiguous memory → cache-friendly, fast iteration
  - Fixed size at compile time (for stack arrays)
  - array[i] = *(array + i)  (pointer arithmetic)
  - sizeof(arr) = sizeof(element) × length
  - Name decays to pointer when passed to function!

  std::array (C++11) vs raw array:
  ┌────────────────────┬───────────────┬──────────────────────────┐
  │ Feature            │ int arr[N]    │ std::array<int, N>       │
  ├────────────────────┼───────────────┼──────────────────────────┤
  │ Size known?        │ No (decays)   │ Yes (.size() always works)│
  │ Copy/assign?       │ No            │ Yes                      │
  │ Bounds checking?   │ No            │ .at(i) throws            │
  │ STL algorithms?    │ With begin/end│ Yes (member begin/end)   │
  │ Stack allocated?   │ Yes           │ Yes (same performance)   │
  └────────────────────┴───────────────┴──────────────────────────┘

  PREFER std::array over raw arrays in modern C++.

  MULTIDIMENSIONAL ARRAYS:
    int matrix[rows][cols];
    Stored in row-major order (row by row in memory).

  THEORY — STRINGS:
  ─────────────────────────────────────────────────────────────────
  3 Kinds of strings in C++:
  1. C-string: char arr[] = "hello"; — null-terminated, from C
  2. std::string (C++): dynamic, safe, rich API
  3. std::string_view (C++17): non-owning, read-only view of string

  std::string:
  - Heap-allocated (unless SSO: Small String Optimization kicks in)
  - SSO: strings ≤ 15 chars usually stored in-object (no heap alloc)
  - Mutable, owned, copyable, movable
  - Member functions: length, size, empty, clear, push_back, pop_back,
    find, rfind, substr, replace, insert, erase, append, compare, +, []

  std::string_view (C++17):
  - Non-owning VIEW into a string (no copy!)
  - Lightweight: just {data_ptr, length}
  - Cannot modify the underlying string
  - Can reference substring without allocation
  - DANGER: must not outlive the string it views!

  CHARACTER CLASSIFICATION (<cctype>):
  isdigit(c)   isalpha(c)  isalnum(c)  islower(c)  isupper(c)
  isspace(c)   toupper(c)  tolower(c)

  STRING CONVERSION:
  to_string(n)          int/double → string
  stoi(s), stod(s)      string → int/double
  stringstream          format, parse, tokenize

===============================================================================
*/

#include <iostream>
#include <string>
#include <string_view>
#include <array>
#include <vector>
#include <algorithm>
#include <sstream>
#include <iomanip>
#include <cctype>
#include <cassert>
using namespace std;

// ─────────────────────────────────────────────
//  PROGRAM 1 (BASIC): Raw Arrays & std::array
// ─────────────────────────────────────────────
void program1_arrays_basics() {
    cout << "=== Arrays Basics ===\n";

    // Raw array
    int raw[5] = {10, 20, 30, 40, 50};
    cout << "Raw array: ";
    for (int i = 0; i < 5; i++) cout << raw[i] << " ";
    cout << "\n";
    cout << "sizeof(raw) = " << sizeof(raw) << " bytes\n";

    // std::array (preferred in modern C++)
    array<int, 5> arr = {10, 20, 30, 40, 50};
    cout << "std::array size: " << arr.size() << "\n";
    cout << "arr.front()=" << arr.front() << " arr.back()=" << arr.back() << "\n";

    // Safe access with bounds checking
    try {
        cout << "arr.at(2) = " << arr.at(2) << "\n";
        // arr.at(10); // throws std::out_of_range
    } catch (const out_of_range& e) {
        cout << "Caught: " << e.what() << "\n";
    }

    // STL algorithms on std::array
    sort(arr.begin(), arr.end(), greater<int>());  // reverse sort
    cout << "Sorted descending: ";
    for (int x : arr) cout << x << " ";
    cout << "\n";

    // Zero-initialize
    array<int, 10> zeros{};
    cout << "Zero array[5] = " << zeros[5] << "\n";  // guaranteed 0
}

// ─────────────────────────────────────────────
//  PROGRAM 2 (BASIC): 2D Arrays & Matrices
// ─────────────────────────────────────────────
void program2_2d_array() {
    cout << "\n=== 2D Arrays ===\n";

    // 3×4 matrix
    int matrix[3][4] = {
        {1,  2,  3,  4},
        {5,  6,  7,  8},
        {9, 10, 11, 12}
    };

    cout << "Matrix (row-major):\n";
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            cout << matrix[i][j];
            if (j < 3) cout << "\t";
        }
        cout << "\n";
    }

    // Matrix transpose
    int transposed[4][3] = {};
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 4; j++)
            transposed[j][i] = matrix[i][j];

    cout << "Transposed (4×3):\n";
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) cout << transposed[i][j] << "\t";
        cout << "\n";
    }

    // Identity matrix using std::array
    array<array<int, 3>, 3> identity = {{{1,0,0},{0,1,0},{0,0,1}}};
    cout << "Identity (3×3):\n";
    for (auto& row : identity) {
        for (int x : row) cout << x << " ";
        cout << "\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 3 (BASIC): std::string Fundamentals
// ─────────────────────────────────────────────
void program3_string_basics() {
    cout << "\n=== std::string Basics ===\n";

    string s = "Hello, World!";
    cout << "String:      " << s           << "\n";
    cout << "Length:      " << s.length()  << "\n";
    cout << "Empty?       " << boolalpha << s.empty() << "\n";
    cout << "s[0]:        " << s[0]        << "\n";  // 'H'
    cout << "s.front():   " << s.front()   << "\n";  // 'H'
    cout << "s.back():    " << s.back()    << "\n";  // '!'

    // Concatenation
    string a = "Hello", b = " World";
    string c = a + b;         // creates new string
    a += "!";                 // modifies in-place
    cout << "concat: " << c << "\n";
    cout << "append: " << a << "\n";

    // Comparison
    cout << "\"abc\" == \"abc\": " << ("abc" == string("abc")) << "\n";
    cout << "\"abc\" <  \"abd\": " << (string("abc") < "abd") << "\n";

    // Searching
    string text = "The quick brown fox jumps over the lazy dog";
    size_t pos = text.find("fox");
    if (pos != string::npos) {
        cout << "Found \"fox\" at index: " << pos << "\n";
    }
    cout << "rfind \"the\": " << text.rfind("the") << "\n";  // last occurrence

    // Substring
    string sub = text.substr(4, 5);  // start=4, length=5
    cout << "substr(4,5): \"" << sub << "\"\n";

    // Contains check (C++23 has .contains(), use find for C++17)
    bool hasJumps = text.find("jumps") != string::npos;
    cout << "Has 'jumps': " << hasJumps << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 4 (MEDIUM): String Manipulation
// ─────────────────────────────────────────────
void program4_string_manipulation() {
    cout << "\n=== String Manipulation ===\n";

    // Replace
    string s = "I love cats. Cats are great. I love cats.";
    size_t pos;
    while ((pos = s.find("cat")) != string::npos) {
        s.replace(pos, 3, "dog");
    }
    cout << "After replace: " << s << "\n";

    // Insert & Erase
    string msg = "Hello World";
    msg.insert(5, ",");          // insert "," at position 5
    cout << "After insert: " << msg << "\n";  // "Hello, World"
    msg.erase(0, 6);             // erase 6 chars starting at 0
    cout << "After erase:  " << msg << "\n";  // "World"

    // Case conversion
    string mixed = "hElLo WoRLd";
    string upper_s = mixed, lower_s = mixed;
    transform(upper_s.begin(), upper_s.end(), upper_s.begin(), ::toupper);
    transform(lower_s.begin(), lower_s.end(), lower_s.begin(), ::tolower);
    cout << "Upper: " << upper_s << "\n";
    cout << "Lower: " << lower_s << "\n";

    // Reverse
    string rev = "abcdef";
    reverse(rev.begin(), rev.end());
    cout << "Reversed: " << rev << "\n";

    // Trim (no built-in — manual with find_first/last_not_of)
    string padded = "   hello world   ";
    size_t start = padded.find_first_not_of(" \t\n");
    size_t end   = padded.find_last_not_of(" \t\n");
    string trimmed = (start == string::npos) ? "" : padded.substr(start, end - start + 1);
    cout << "Trimmed: \"" << trimmed << "\"\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 5 (MEDIUM): String Parsing & Tokenization
// ─────────────────────────────────────────────
vector<string> split(const string& s, char delim) {
    vector<string> tokens;
    istringstream stream(s);
    string token;
    while (getline(stream, token, delim)) {
        if (!token.empty()) tokens.push_back(token);
    }
    return tokens;
}

string join(const vector<string>& tokens, const string& delim) {
    string result;
    for (size_t i = 0; i < tokens.size(); i++) {
        result += tokens[i];
        if (i + 1 < tokens.size()) result += delim;
    }
    return result;
}

void program5_tokenization() {
    cout << "\n=== String Parsing & Tokenization ===\n";

    // Split
    string csv = "Alice,23,Engineer,Google,Mountain View";
    auto fields = split(csv, ',');
    cout << "CSV fields:\n";
    for (size_t i = 0; i < fields.size(); i++) {
        cout << "  [" << i << "] " << fields[i] << "\n";
    }

    // Join
    cout << "Joined with \" | \": " << join(fields, " | ") << "\n";

    // Parse numbers from string
    string numbers = "10 20 30 40 50";
    istringstream iss(numbers);
    int n;
    long long total = 0;
    cout << "Parsing numbers: ";
    while (iss >> n) { cout << n << " "; total += n; }
    cout << "\nSum = " << total << "\n";

    // Convert types
    string pi_str = "3.14159";
    double pi_val = stod(pi_str);
    cout << "stod(\"" << pi_str << "\") = " << pi_val << "\n";

    int num = 42;
    cout << "to_string(" << num << ") = \"" << to_string(num) << "\"\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 6 (MEDIUM): string_view (C++17)
// ─────────────────────────────────────────────
/*
   string_view is a non-owning, lightweight view into a string.
   Use it for read-only string parameters:
   - No heap allocation
   - Works with string literals, std::string, char arrays
   - DANGER: must not outlive the string it views!
*/

// Best practice: use string_view for read-only string params
size_t countVowels(string_view text) {
    size_t count = 0;
    for (char c : text) {
        char lc = tolower(c);
        if (lc == 'a' || lc == 'e' || lc == 'i' || lc == 'o' || lc == 'u') count++;
    }
    return count;
}

bool startsWith(string_view s, string_view prefix) {
    return s.size() >= prefix.size() && s.substr(0, prefix.size()) == prefix;
}

bool endsWith(string_view s, string_view suffix) {
    return s.size() >= suffix.size() && s.substr(s.size() - suffix.size()) == suffix;
}

void program6_string_view() {
    cout << "\n=== string_view (C++17) ===\n";

    // Works with string literals (no allocation!)
    cout << "Vowels in \"Hello World\": " << countVowels("Hello World") << "\n";

    // Works with std::string too
    string s = "OpenAI and Google";
    cout << "Vowels in std::string: " << countVowels(s) << "\n";

    // Viewing substrings without allocation
    string url = "https://www.google.com/search?q=cpp";
    string_view view = url;
    cout << "Full URL:     " << view << "\n";
    cout << "Protocol:     " << view.substr(0, 8)  << "\n";  // "https://"
    cout << "Has https?    " << boolalpha << startsWith(view, "https") << "\n";
    cout << "Ends with q=cpp? " << endsWith(view, "q=cpp") << "\n";

    // Compared to using string (which would copy!)
    cout << "\n[No heap allocation for string_view operations]\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 7 (MEDIUM): Character Classification & Processing
// ─────────────────────────────────────────────
void program7_char_processing() {
    cout << "\n=== Character Classification ===\n";

    string text = "Hello World 123! @#$";
    cout << "Text: \"" << text << "\"\n";

    int digits = 0, letters = 0, spaces = 0, special = 0;
    for (char c : text) {
        if (isdigit(c))      digits++;
        else if (isalpha(c)) letters++;
        else if (isspace(c)) spaces++;
        else                 special++;
    }
    cout << "Letters: " << letters << " Digits: " << digits
         << " Spaces: " << spaces  << " Special: " << special << "\n";

    // Caesar cipher (rotate characters by n)
    auto caesar = [](const string& input, int shift) {
        string result = input;
        for (char& c : result) {
            if (isalpha(c)) {
                char base = islower(c) ? 'a' : 'A';
                c = static_cast<char>((c - base + shift) % 26 + base);
            }
        }
        return result;
    };

    string msg = "Hello World";
    string encrypted = caesar(msg, 13);  // ROT13
    string decrypted = caesar(encrypted, 13);  // ROT13 twice = original
    cout << "Original:  " << msg       << "\n";
    cout << "ROT13:     " << encrypted << "\n";
    cout << "Decrypted: " << decrypted << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 8 (HARD): StringBuilder Pattern (std::ostringstream)
// ─────────────────────────────────────────────
/*
   String concatenation in a loop with + is O(N²) in worst case
   because each + may allocate a new string.
   
   Solutions:
   1. reserve() + += for known size
   2. ostringstream (flexible formatting)
   3. string::append()
*/
string buildTable(const vector<pair<string, int>>& data) {
    ostringstream oss;
    oss << "+--------------------+--------+\n";
    oss << "| Name               | Score  |\n";
    oss << "+--------------------+--------+\n";
    for (auto& [name, score] : data) {
        oss << "| " << left << setw(18) << name
            << " | " << right << setw(6) << score << " |\n";
    }
    oss << "+--------------------+--------+\n";
    return oss.str();
}

void program8_string_builder() {
    cout << "\n=== StringBuilder Pattern ===\n";

    // Efficient string building with reserve
    string result;
    result.reserve(1000);  // pre-allocate
    for (int i = 1; i <= 10; i++) {
        result += "Item " + to_string(i) + ", ";
    }
    cout << result << "\n";

    // Formatted table using ostringstream
    vector<pair<string, int>> scores = {
        {"Alice", 98}, {"Bob", 87}, {"Carol", 92}, {"Dave", 75}
    };
    cout << buildTable(scores) << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 9 (HARD): Array as Function Parameter — Decay & Workarounds
// ─────────────────────────────────────────────
/*
   CRITICAL CONCEPT: Arrays decay to pointers when passed to functions!
   Size information is LOST.
   
   Solutions:
   1. Pass size as separate parameter (C style)
   2. Use std::array<T, N> (size in type, no decay)
   3. Use template <size_t N> with raw array (size in template)
   4. Use std::vector (dynamic size)
*/

// BAD: sizeof doesn't work once arr decays to pointer
void printArrayBad(int arr[], size_t size) {
    for (size_t i = 0; i < size; i++) cout << arr[i] << " ";
    cout << "\n";
}

// GOOD: std::array preserves size
template<size_t N>
void printArrayGood(const array<int, N>& arr) {
    cout << "size=" << arr.size() << ": ";
    for (int x : arr) cout << x << " ";
    cout << "\n";
}

// GOOD: Template parameter captures raw array size
template<typename T, size_t N>
size_t arrayLength(const T (&arr)[N]) {
    return N;
}

void program9_array_decay() {
    cout << "\n=== Array Decay & Solutions ===\n";

    int raw[] = {1, 2, 3, 4, 5};
    cout << "Length of raw[5]: " << arrayLength(raw) << "\n";
    printArrayBad(raw, sizeof(raw)/sizeof(raw[0]));

    array<int, 5> modern = {10, 20, 30, 40, 50};
    printArrayGood(modern);
    printArrayGood<3>(array<int,3>{1, 2, 3});
}

// ─────────────────────────────────────────────
//  PROGRAM 10 (GOOGLE LEVEL): std::string internal reference counting & COW
// ─────────────────────────────────────────────
/*
   GOOGLE INTERVIEW TOPIC: string memory model.
   
   SSO (Small String Optimization):
   - Strings ≤ ~15 chars stored INSIDE the string object (no heap alloc!)
   - Bigger strings go to heap
   - This makes typical short strings MUCH faster
   
   string_view avoids any allocation — just a pointer + length.
*/
void program10_string_memory() {
    cout << "\n=== String Memory Model ===\n";

    // SSO threshold (implementation-specific, typically 15 chars on 64-bit)
    for (size_t len : {5, 15, 16, 32}) {
        string s(len, 'x');
        cout << "string of " << len << " chars, sizeof(string)=" << sizeof(s) << "\n";
    }

    // string::capacity() vs size()
    string s;
    cout << "\nString growth:\n";
    for (int i = 0; i < 20; i++) {
        s += 'x';
        if (s.size() == s.capacity() || i < 5)
            cout << "  size=" << s.size() << " capacity=" << s.capacity() << "\n";
    }

    // reserve() prevents repeated reallocations
    string efficient;
    efficient.reserve(100);
    cout << "After reserve(100): capacity=" << efficient.capacity() << "\n";
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: What is array decay? When does it happen?
      → Array name converts to pointer to first element automatically.
        Happens when passed to a function, used in most expressions.
        Size info is LOST. sizeof(ptr) gives pointer size, not array size.

  Q2: When should you use std::array vs std::vector?
      → std::array: size known at compile time, stack allocated, no overhead.
        std::vector: dynamic size, heap allocated, growable.
        Prefer std::array for fixed-size data (e.g., config values, pixel buffers).

  Q3: What is string_view and when is it safe to use?
      → Non-owning read-only view. Safe when the underlying string outlives it.
        DANGEROUS to return a string_view of a local string — it dangles!

  Q4: What is SSO (Small String Optimization)?
      → Strings ≤ ~15 chars stored inline in the string object itself.
        No heap allocation needed → huge performance win for short strings.
        This is why sizeof(std::string) is typically 24 or 32 bytes.

  Q5: How do you efficiently build a long string?
      → reserve() + +=  for known final size.
        ostringstream for formatted assembly.
        Avoid: repeated + operator in loops (O(N²) allocations).
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=========================================\n";
    cout << "  TOPIC 9: ARRAYS & STRINGS              \n";
    cout << "=========================================\n";

    program1_arrays_basics();
    program2_2d_array();
    program3_string_basics();
    program4_string_manipulation();
    program5_tokenization();
    program6_string_view();
    program7_char_processing();
    program8_string_builder();
    program9_array_decay();
    program10_string_memory();

    return 0;
}
