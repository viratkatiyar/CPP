/*
===============================================================================
  TOPIC 6: SWITCH STATEMENT IN C++
===============================================================================

  THEORY:
  -------
  The switch statement is a multi-way branch that compares one variable/expression
  against multiple constant values (cases).
  
  It is more readable than long if-else if chains when comparing ONE variable
  against CONSTANT values.

  SYNTAX:
  ──────
  switch (expression) {
      case constant1:
          // code
          break;      ← REQUIRED to prevent fall-through
      case constant2:
          // code
          break;
      case constant3:    ← Multiple cases can share a block
      case constant4:
          // code for 3 or 4
          break;
      default:           ← Optional, runs if no case matches
          // code
          break;
  }

  RULES & RESTRICTIONS:
  ✅ Expression must be: int, char, enum, or (C++17) constexpr string
  ❌ Cannot use: float, double, string (pre-C++17), non-const expressions
  ✅ case values must be compile-time constants
  ✅ Multiple cases can share the same code block (fall-through by design)
  ⚠️ Without break, execution FALLS THROUGH to next case!

  FALL-THROUGH:
  Sometimes intentional (sharing code between cases).
  Annotate with [[fallthrough]] in C++17 to suppress compiler warnings.

  switch vs if-else:
  ┌───────────────────────┬──────────────────────────────┐
  │ switch                │ if-else                      │
  ├───────────────────────┼──────────────────────────────┤
  │ One expression tested │ Multiple conditions          │
  │ Constant values only  │ Any boolean expression       │
  │ Uses jump table (fast)│ Linear check (possibly slow) │
  │ Cleaner code for N    │ More flexible                │
  │   discrete values     │                              │
  └───────────────────────┴──────────────────────────────┘

  PERFORMANCE: Compiler can optimize switch into a jump table O(1) lookup,
  making it faster than an equivalent if-else chain for many cases.

===============================================================================
*/

#include <iostream>
#include <string>
using namespace std;

// ─────────────────────────────────────────────
//  PROGRAM 1 (BASIC): Day of Week
// ─────────────────────────────────────────────
void program1_day_of_week(int day) {
    cout << "Day " << day << ": ";
    switch (day) {
        case 1: cout << "Monday\n";    break;
        case 2: cout << "Tuesday\n";   break;
        case 3: cout << "Wednesday\n"; break;
        case 4: cout << "Thursday\n";  break;
        case 5: cout << "Friday\n";    break;
        case 6: cout << "Saturday\n";  break;
        case 7: cout << "Sunday\n";    break;
        default: cout << "Invalid day (1-7)\n"; break;
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 2 (BASIC): Simple Calculator
// ─────────────────────────────────────────────
void program2_calculator(double a, char op, double b) {
    cout << a << " " << op << " " << b << " = ";
    switch (op) {
        case '+': cout << a + b << "\n"; break;
        case '-': cout << a - b << "\n"; break;
        case '*': cout << a * b << "\n"; break;
        case '/':
            if (b == 0) {
                cout << "Error: Division by zero!\n";
            } else {
                cout << a / b << "\n";
            }
            break;
        case '%':
            if ((int)b == 0) {
                cout << "Error: Modulo by zero!\n";
            } else {
                cout << (int)a % (int)b << "\n";
            }
            break;
        default:
            cout << "Unknown operator '" << op << "'\n";
            break;
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 3 (BASIC): Month Name from Number
// ─────────────────────────────────────────────
void program3_month_name(int month) {
    cout << "Month " << month << ": ";
    switch (month) {
        case  1: cout << "January\n";   break;
        case  2: cout << "February\n";  break;
        case  3: cout << "March\n";     break;
        case  4: cout << "April\n";     break;
        case  5: cout << "May\n";       break;
        case  6: cout << "June\n";      break;
        case  7: cout << "July\n";      break;
        case  8: cout << "August\n";    break;
        case  9: cout << "September\n"; break;
        case 10: cout << "October\n";   break;
        case 11: cout << "November\n";  break;
        case 12: cout << "December\n";  break;
        default: cout << "Invalid month\n"; break;
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 4 (BASIC): Vowel or Consonant
// ─────────────────────────────────────────────
void program4_vowel_consonant(char c) {
    char lower = tolower(c);  // convert to lowercase for easier comparison
    cout << "'" << c << "' is ";
    switch (lower) {
        case 'a':
        case 'e':
        case 'i':
        case 'o':
        case 'u':
            cout << "a Vowel\n";
            break;
        default:
            if (isalpha(lower)) {
                cout << "a Consonant\n";
            } else {
                cout << "neither a vowel nor a consonant\n";
            }
            break;
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 5 (MEDIUM): Fall-Through (intentional)
// ─────────────────────────────────────────────
/*
   Intentional fall-through: group multiple cases.
   In C++17, use [[fallthrough]] to suppress compiler warnings.
*/
void program5_fallthrough(int n) {
    cout << "Number " << n << " properties: ";
    switch (n) {
        case 1:
            cout << "one, ";
            [[fallthrough]];    // C++17: intentional fall-through
        case 2:
            cout << "small number (≤2), ";
            [[fallthrough]];
        case 3:
        case 4:
        case 5:
            cout << "single digit\n";
            break;
        default:
            cout << "other\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 6 (MEDIUM): Season from Month
// ─────────────────────────────────────────────
void program6_season(int month) {
    cout << "Month " << month << " season: ";
    switch (month) {
        case 12:
        case 1:
        case 2:
            cout << "Winter\n";
            break;
        case 3:
        case 4:
        case 5:
            cout << "Spring\n";
            break;
        case 6:
        case 7:
        case 8:
            cout << "Summer\n";
            break;
        case 9:
        case 10:
        case 11:
            cout << "Autumn / Fall\n";
            break;
        default:
            cout << "Invalid month\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 7 (MEDIUM): Days in Month
// ─────────────────────────────────────────────
void program7_days_in_month(int month, int year) {
    int days;
    switch (month) {
        case 1: case 3: case 5: case 7:
        case 8: case 10: case 12:
            days = 31;
            break;
        case 4: case 6: case 9: case 11:
            days = 30;
            break;
        case 2:
            // Leap year check
            days = ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) ? 29 : 28;
            break;
        default:
            cout << "Invalid month\n";
            return;
    }
    cout << "Month " << month << "/" << year << " has " << days << " days\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 8 (MEDIUM): Nested Switch
// ─────────────────────────────────────────────
void program8_nested_switch(char type, int subtype) {
    cout << "Type=" << type << " Sub=" << subtype << ": ";
    switch (type) {
        case 'A':
            switch (subtype) {
                case 1: cout << "A1 - Alpha Primary\n";   break;
                case 2: cout << "A2 - Alpha Secondary\n"; break;
                default: cout << "A - Unknown subtype\n"; break;
            }
            break;
        case 'B':
            switch (subtype) {
                case 1: cout << "B1 - Beta Primary\n";   break;
                case 2: cout << "B2 - Beta Secondary\n"; break;
                default: cout << "B - Unknown subtype\n"; break;
            }
            break;
        default:
            cout << "Unknown type\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 9 (HARD): Enum with Switch (FAANG pattern)
// ─────────────────────────────────────────────
/*
   Using enum class (C++11) with switch is the FAANG recommended pattern.
   enum class is strongly typed (no implicit int conversion).
*/
enum class Direction { NORTH, SOUTH, EAST, WEST };
enum class Color { RED, GREEN, BLUE, YELLOW };

void move(Direction dir) {
    switch (dir) {
        case Direction::NORTH: cout << "Moving North (y+1)\n"; break;
        case Direction::SOUTH: cout << "Moving South (y-1)\n"; break;
        case Direction::EAST:  cout << "Moving East  (x+1)\n"; break;
        case Direction::WEST:  cout << "Moving West  (x-1)\n"; break;
        // No default: compiler warns if any enum case is missing (good practice!)
    }
}

string colorToHex(Color c) {
    switch (c) {
        case Color::RED:    return "#FF0000";
        case Color::GREEN:  return "#00FF00";
        case Color::BLUE:   return "#0000FF";
        case Color::YELLOW: return "#FFFF00";
    }
    return "#000000";  // fallback (should never reach)
}

void program9_enum_switch() {
    cout << "\n--- Enum Class + Switch ---\n";
    move(Direction::NORTH);
    move(Direction::EAST);
    move(Direction::SOUTH);

    cout << "RED → "    << colorToHex(Color::RED)    << "\n";
    cout << "BLUE → "   << colorToHex(Color::BLUE)   << "\n";
    cout << "YELLOW → " << colorToHex(Color::YELLOW) << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 10 (HARD): State Machine using Switch (FAANG)
// ─────────────────────────────────────────────
/*
   State machines are a classic FAANG design pattern.
   Switch is perfect for state machine implementation.
   
   Example: Simple string parser for valid integers.
   States: START → SIGN → DIGITS → END
*/
enum class ParseState { START, SIGN, DIGITS, ERROR };

bool isValidInteger(const string& s) {
    ParseState state = ParseState::START;

    for (int i = 0; i < (int)s.size(); i++) {
        char c = s[i];
        switch (state) {
            case ParseState::START:
                if (c == '+' || c == '-') {
                    state = ParseState::SIGN;
                } else if (isdigit(c)) {
                    state = ParseState::DIGITS;
                } else {
                    state = ParseState::ERROR;
                }
                break;

            case ParseState::SIGN:
                if (isdigit(c)) {
                    state = ParseState::DIGITS;
                } else {
                    state = ParseState::ERROR;
                }
                break;

            case ParseState::DIGITS:
                if (!isdigit(c)) {
                    state = ParseState::ERROR;
                }
                break;

            case ParseState::ERROR:
                return false;
        }
    }
    return (state == ParseState::DIGITS);
}

void program10_state_machine() {
    cout << "\n--- FAANG: State Machine (Integer Validator) ---\n";
    vector<string> tests = {"123", "-456", "+789", "12a3", "", "+", "-0", "00123"};
    for (const auto& s : tests) {
        cout << "\"" << s << "\" → " << (isValidInteger(s) ? "Valid" : "Invalid") << "\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 11 (FAANG): Token Lexer (Switch + State)
// ─────────────────────────────────────────────
/*
   Real-world use: Compiler lexers use switch on characters.
   This mini-lexer tokenizes a simple expression.
*/
enum class TokenType { NUMBER, PLUS, MINUS, MULTIPLY, DIVIDE, UNKNOWN };

struct Token {
    TokenType type;
    string value;
};

vector<Token> tokenize(const string& expr) {
    vector<Token> tokens;
    int i = 0;
    while (i < (int)expr.size()) {
        char c = expr[i];
        if (isspace(c)) { i++; continue; }

        Token tok;
        switch (c) {
            case '+': tok = {TokenType::PLUS, "+"}; break;
            case '-': tok = {TokenType::MINUS, "-"}; break;
            case '*': tok = {TokenType::MULTIPLY, "*"}; break;
            case '/': tok = {TokenType::DIVIDE, "/"}; break;
            default:
                if (isdigit(c)) {
                    string num;
                    while (i < (int)expr.size() && isdigit(expr[i])) {
                        num += expr[i++];
                    }
                    tokens.push_back({TokenType::NUMBER, num});
                    continue;
                } else {
                    tok = {TokenType::UNKNOWN, string(1, c)};
                }
        }
        tokens.push_back(tok);
        i++;
    }
    return tokens;
}

void program11_lexer() {
    cout << "\n--- FAANG: Mini Lexer (Tokenizer) ---\n";
    string expr = "123 + 456 * 78 - 9 / 3";
    cout << "Expression: " << expr << "\n";
    auto tokens = tokenize(expr);
    cout << "Tokens: ";
    for (const auto& t : tokens) {
        cout << "[" << t.value << "] ";
    }
    cout << "\n";
}

// ─────────────────────────────────────────────
//  FAANG INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1 (Easy):   What happens without a break statement in switch?
               → Execution falls through to the next case.
                  All subsequent cases execute until a break or end of switch.

  Q2 (Easy):   What types can be used in a switch expression?
               → int, char, enum, (C++17) string_view.
                  NOT: float, double, string (without workaround).

  Q3 (Medium): What is [[fallthrough]] in C++17?
               → An attribute that tells the compiler the fall-through is intentional,
                  suppressing the -Wimplicit-fallthrough warning.

  Q4 (Medium): Why might switch be faster than if-else?
               → The compiler can generate a jump table for dense integer cases,
                  turning O(N) comparisons into O(1) direct jumps.

  Q5 (Hard):   How do you use switch with enum class?
               → switch(myEnum) { case EnumClass::VALUE1: ... break; }
                  Do NOT use default if you want the compiler to warn you
                  about unhandled enum cases (powerful safety check!).

  Q6 (FAANG):  Implement a state machine for a simple parser.
               → Define states as enum, use switch on current state and input.
                  Each case handles transitions. Classic use in compilers/lexers.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "========================================\n";
    cout << "  TOPIC 6: SWITCH STATEMENT             \n";
    cout << "========================================\n";

    cout << "\n--- Prog 1: Day of Week ---\n";
    for (int d = 1; d <= 7; d++) program1_day_of_week(d);
    program1_day_of_week(8);

    cout << "\n--- Prog 2: Calculator ---\n";
    program2_calculator(15, '+', 7);
    program2_calculator(15, '-', 7);
    program2_calculator(15, '*', 7);
    program2_calculator(15, '/', 7);
    program2_calculator(15, '/', 0);
    program2_calculator(15, '%', 7);

    cout << "\n--- Prog 3: Month Names ---\n";
    for (int m : {1, 6, 12, 13}) program3_month_name(m);

    cout << "\n--- Prog 4: Vowel/Consonant ---\n";
    for (char c : {'A', 'e', 'z', 'X', '3'}) program4_vowel_consonant(c);

    cout << "\n--- Prog 5: Fall-Through ---\n";
    for (int n : {1, 2, 5, 10}) program5_fallthrough(n);

    cout << "\n--- Prog 6: Seasons ---\n";
    for (int m : {1, 4, 7, 10}) program6_season(m);

    cout << "\n--- Prog 7: Days in Month ---\n";
    program7_days_in_month(2, 2024);
    program7_days_in_month(2, 1900);
    program7_days_in_month(2, 2000);
    program7_days_in_month(12, 2024);

    cout << "\n--- Prog 8: Nested Switch ---\n";
    program8_nested_switch('A', 1);
    program8_nested_switch('B', 2);

    program9_enum_switch();
    program10_state_machine();
    program11_lexer();

    return 0;
}
