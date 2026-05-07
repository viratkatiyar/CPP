/*
===============================================================================
  TOPIC 28: C++17 MODERN TYPES
  Folder: 28_CPP17_Modern_Types/
===============================================================================

  THEORY:
  ─────────────────────────────────────────────────────────────────
  C++17 introduced several new vocabulary types that replace common
  patterns (null returns, type-safe unions, type-erased values):

  std::optional<T>    — T or nothing (replaces null/sentinel patterns)
  std::variant<Ts...> — type-safe union (replaces void* / union)
  std::any            — type-erased value (replaces void* with type safety)
  std::string_view    — non-owning string reference (replaces const string&)
  std::tuple<Ts...>   — heterogeneous fixed collection (advanced usage)
  std::pair<T,U>      — two values (extended usage)

  STD::OPTIONAL<T>:
  optional<T> has value or is empty (nullopt).
  Access: *opt (UB if empty), opt.value() (throws), opt.value_or(default)
  Test:   if (opt), opt.has_value()
  Create: opt = 42; opt = nullopt; make_optional(42);
  Monadic (C++23): opt.transform(f), opt.and_then(f), opt.or_else(f)

  STD::VARIANT<Ts...>:
  Exactly ONE of the listed types at a time.
  std::get<T>(v)      — access by type (throws bad_variant_access if wrong)
  std::get<I>(v)      — access by index
  std::holds_alternative<T>(v) — check stored type
  std::visit(visitor, v) — pattern matching / dispatch
  Monostate: variant<monostate, T, U> for default-constructible variant.

  STD::ANY:
  Holds any copyable type, type-erased.
  any_cast<T>(a)      — throws bad_any_cast if wrong type
  a.has_value()       — check if holds value
  a.type()            — returns typeid of stored type
  a.reset()           — clear value

  STD::STRING_VIEW (C++17):
  Non-owning, non-null-terminated reference to string data.
  Cheap O(1) copy. NO allocation. Points to existing data.
  Cannot outlive the string it references!
  Operations: substr, find, starts_with, ends_with (C++20), remove_prefix

  STD::TUPLE:
  std::tuple<int, string, double> t{1, "two", 3.0};
  get<0>(t), get<string>(t)  — access by index or type
  tie(a, b, c) = t;          — unpack
  make_tuple(1, "two", 3.0)  — create
  tuple_size<T>, tuple_element<I, T>

  STRUCTURED BINDINGS (C++17):
  auto [a, b] = pair;
  auto [key, val] = map_entry;
  auto [x, y, z] = tuple;
  → Works with arrays, pairs, tuples, aggregates, and custom types.

===============================================================================
*/

#include <iostream>
#include <optional>
#include <variant>
#include <any>
#include <string_view>
#include <tuple>
#include <vector>
#include <map>
#include <string>
#include <stdexcept>
#include <cassert>
#include <functional>
using namespace std;

// ─────────────────────────────────────────────
//  PROGRAM 1 (BASIC): std::optional<T>
// ─────────────────────────────────────────────

// Before optional: return -1 as sentinel (error-prone!)
int findUnsafe(const vector<int>& v, int target) {
    for (int i = 0; i < (int)v.size(); i++)
        if (v[i] == target) return i;
    return -1;  // What if -1 is a valid index? Ambiguous.
}

// With optional: unambiguous, self-documenting
optional<int> findSafe(const vector<int>& v, int target) {
    for (int i = 0; i < (int)v.size(); i++)
        if (v[i] == target) return i;
    return nullopt;  // no result — explicit
}

struct Config {
    string host;
    optional<int>    port;     // may not be set
    optional<string> proxy;   // may not be set
};

Config parseConfig(bool withProxy) {
    Config c;
    c.host = "localhost";
    c.port = 8080;
    if (withProxy) c.proxy = "proxy.example.com";
    return c;
}

void program1_optional() {
    cout << "=== std::optional<T> ===\n";

    vector<int> v = {10, 20, 30, 40, 50};

    // find
    if (auto idx = findSafe(v, 30)) {
        cout << "  Found 30 at index: " << *idx << "\n";
    }
    if (!findSafe(v, 99)) {
        cout << "  99 not found\n";
    }

    // value_or: safe fallback
    optional<string> name;
    cout << "  name.value_or(\"anonymous\"): " << name.value_or("anonymous") << "\n";
    name = "Alice";
    cout << "  name.value_or(\"anonymous\"): " << name.value_or("anonymous") << "\n";

    // Config with optional fields
    for (bool wp : {false, true}) {
        Config cfg = parseConfig(wp);
        cout << "  Config[host=" << cfg.host;
        if (cfg.port)  cout << " port=" << *cfg.port;
        if (cfg.proxy) cout << " proxy=" << *cfg.proxy;
        cout << "]\n";
    }

    // optional with throwing access
    optional<double> empty;
    try {
        [[maybe_unused]] double x = empty.value();  // throws
    } catch (const bad_optional_access& e) {
        cout << "  bad_optional_access: " << e.what() << "\n";
    }

    // Chaining with && (safe short-circuit)
    optional<int> a{5}, b = nullopt;
    auto doubleIfExists = [](optional<int> o) -> optional<int> {
        return o ? optional<int>(*o * 2) : nullopt;
    };
    cout << "  doubleIfExists(5):      " << doubleIfExists(a).value_or(-1) << "\n";
    cout << "  doubleIfExists(nullopt): " << doubleIfExists(b).value_or(-1) << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 2 (MEDIUM): std::variant<Ts...> & std::visit
// ─────────────────────────────────────────────

// Visitor using overloaded lambdas (common C++17 pattern)
template<typename... Fs>
struct Overload : Fs... { using Fs::operator()...; };
template<typename... Fs>
Overload(Fs...) -> Overload<Fs...>;  // deduction guide

using JsonValue = variant<monostate, bool, int, double, string, vector<int>>;

string jsonToString(const JsonValue& jv) {
    return visit(Overload{
        [](monostate)           { return string("null"); },
        [](bool b)              { return b ? string("true") : string("false"); },
        [](int i)               { return to_string(i); },
        [](double d)            { return to_string(d); },
        [](const string& s)     { return "\"" + s + "\""; },
        [](const vector<int>& v){ 
            string r = "[";
            for (size_t i = 0; i < v.size(); i++) {
                if (i) r += ",";
                r += to_string(v[i]);
            }
            return r + "]";
        }
    }, jv);
}

void program2_variant() {
    cout << "\n=== std::variant & std::visit ===\n";

    JsonValue jv;
    for (auto& v : {JsonValue{}, JsonValue{true}, JsonValue{42},
                    JsonValue{3.14}, JsonValue{string("hello")},
                    JsonValue{vector<int>{1,2,3}}}) {
        cout << "  " << jsonToString(v) << "\n";
    }

    // holds_alternative and get
    variant<int, string, double> var = 42;
    cout << "\n  holds int: " << boolalpha << holds_alternative<int>(var) << "\n";
    cout << "  get<int>: " << get<int>(var) << "\n";

    var = string("hello");
    cout << "  holds string: " << holds_alternative<string>(var) << "\n";
    cout << "  get<string>: " << get<string>(var) << "\n";

    // bad_variant_access
    try {
        get<double>(var);  // holds string, not double
    } catch (const bad_variant_access& e) {
        cout << "  bad_variant_access: " << e.what() << "\n";
    }

    // get_if: safe pointer access
    if (auto* s = get_if<string>(&var))
        cout << "  get_if<string>: " << *s << "\n";
    if (!get_if<int>(&var))
        cout << "  get_if<int>: null (not an int)\n";

    // variant.index()
    cout << "  variant.index(): " << var.index() << " (1=string)\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 3 (MEDIUM): std::any
// ─────────────────────────────────────────────
void program3_any() {
    cout << "\n=== std::any ===\n";

    any a;
    cout << "  empty has_value: " << boolalpha << a.has_value() << "\n";

    a = 42;
    cout << "  assigned int: type=" << a.type().name()
         << " value=" << any_cast<int>(a) << "\n";

    a = string("hello world");
    cout << "  assigned string: " << any_cast<string>(a) << "\n";

    a = vector<double>{1.1, 2.2, 3.3};
    auto& vec = any_cast<vector<double>&>(a);
    cout << "  vector[0]=" << vec[0] << "\n";

    // bad_any_cast
    a = 42;
    try {
        any_cast<string>(a);
    } catch (const bad_any_cast& e) {
        cout << "  bad_any_cast: " << e.what() << "\n";
    }

    a.reset();
    cout << "  after reset, has_value: " << a.has_value() << "\n";

    // Heterogeneous container (common use case)
    vector<any> bag = {42, 3.14, string("hi"), true, vector<int>{1,2,3}};
    for (auto& item : bag) {
        if (item.type() == typeid(int))         cout << "  int: " << any_cast<int>(item) << "\n";
        else if (item.type() == typeid(double))  cout << "  dbl: " << any_cast<double>(item) << "\n";
        else if (item.type() == typeid(string))  cout << "  str: " << any_cast<string>(item) << "\n";
        else if (item.type() == typeid(bool))    cout << "  bool: " << boolalpha << any_cast<bool>(item) << "\n";
        else                                     cout << "  other: " << item.type().name() << "\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 4 (MEDIUM): std::string_view
// ─────────────────────────────────────────────

// With const string&: always owns / copies if rvalue passed
void processStrRef(const string& s) {
    (void)s;  // might copy if called with string literal
}

// With string_view: no copy, no allocation, works with string/literal/char*
void processView(string_view sv) {
    cout << "  processView: len=" << sv.size()
         << " first=" << sv.front()
         << " last=" << sv.back() << "\n";
}

string_view firstWord(string_view text) {
    auto pos = text.find(' ');
    return pos == string_view::npos ? text : text.substr(0, pos);
}

void program4_string_view() {
    cout << "\n=== std::string_view ===\n";

    // Works with all string types — no copy!
    processView("hello world");          // string literal
    processView(string("hello world"));  // std::string
    const char* cstr = "cstring";
    processView(cstr);                   // char*

    // substr — O(1), just a pointer + length
    string_view sv = "Hello, World!";
    cout << "  full: " << sv << "\n";
    cout << "  substr(0,5): " << sv.substr(0, 5) << "\n";
    cout << "  find(','): " << sv.find(',') << "\n";

    // remove_prefix / remove_suffix
    string_view path = "/home/user/docs/file.txt";
    path.remove_prefix(1);  // strip leading '/'
    cout << "  remove_prefix('/'): " << path << "\n";

    // First word extraction — O(1)
    string text = "The quick brown fox";
    cout << "  first word: " << firstWord(text) << "\n";

    // DANGER: string_view must not outlive the string!
    // string_view dangling() {
    //     string s = "temp";
    //     return s;   // UB: returns view to destroyed local string
    // }

    // starts_with / ends_with (C++20 but widely available — shown with manual check for C++17)
    string_view url = "https://www.google.com";
    cout << "  starts_with(https): " << (url.substr(0,5) == "https") << "\n";
    cout << "  ends_with(.com): "    << (url.size()>=4 && url.substr(url.size()-4) == ".com") << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 5 (HARD): Structured Bindings
// ─────────────────────────────────────────────
struct Point3D { double x, y, z; };

void program5_structured_bindings() {
    cout << "\n=== Structured Bindings (C++17) ===\n";

    // Pair
    pair<string, int> p = {"Alice", 30};
    auto [name, age] = p;
    cout << "  pair: name=" << name << " age=" << age << "\n";

    // Tuple
    auto t = make_tuple(1, "hello", 3.14);
    auto [i, s, d] = t;
    cout << "  tuple: " << i << " " << s << " " << d << "\n";

    // Array
    int arr[3] = {10, 20, 30};
    auto [a, b, c] = arr;
    cout << "  array: " << a << " " << b << " " << c << "\n";

    // Aggregate (no getters needed!)
    Point3D pt{1.0, 2.5, -3.7};
    auto [x, y, z] = pt;
    cout << "  Point3D: (" << x << "," << y << "," << z << ")\n";

    // In range-for with map
    map<string, int> scores = {{"Alice",95},{"Bob",87},{"Carol",91}};
    cout << "  Scores:\n";
    for (auto& [student, score] : scores)
        cout << "    " << student << ": " << score << "\n";

    // Decompose return value from function
    auto divmod = [](int a, int b) -> pair<int,int> {
        return {a/b, a%b};
    };
    auto [quot, rem] = divmod(17, 5);
    cout << "  17 / 5 = " << quot << " rem " << rem << "\n";

    // const ref bindings (avoid copies)
    const auto& [k, v] = *scores.begin();
    cout << "  first entry (by const ref): " << k << "=" << v << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 6 (HARD): std::tuple — Advanced
// ─────────────────────────────────────────────
// Generic function returning multiple values via tuple
tuple<bool, string, int> parseNumber(const string& s) {
    try {
        size_t pos;
        int val = stoi(s, &pos);
        if (pos != s.size()) return {false, "Not a pure integer: " + s, 0};
        return {true, "", val};
    } catch (...) {
        return {false, "Parse failed: " + s, 0};
    }
}

void program6_tuple() {
    cout << "\n=== std::tuple — Advanced ===\n";

    // Multiple return values
    for (auto& s : {"42", "-17", "abc", "99x"}) {
        auto [ok, msg, val] = parseNumber(s);
        if (ok) cout << "  \"" << s << "\" -> " << val << "\n";
        else    cout << "  \"" << s << "\" -> ERROR: " << msg << "\n";
    }

    // tuple_cat: concatenate tuples
    auto t1 = make_tuple(1, 2.0);
    auto t2 = make_tuple(string("three"), true);
    auto t3 = tuple_cat(t1, t2);
    cout << "  tuple_cat: " << get<0>(t3) << " " << get<1>(t3)
         << " " << get<2>(t3) << " " << boolalpha << get<3>(t3) << "\n";

    // Tuple comparison (lexicographic)
    auto ta = make_tuple(1, "a");
    auto tb = make_tuple(1, "b");
    cout << "  (1,\"a\") < (1,\"b\"): " << (ta < tb) << "\n";

    // Using tie for selective unpacking (ignoring some values)
    string label; int count;
    tie(ignore, label, count) = make_tuple(3.14, string("items"), 100);
    cout << "  tie(ignore, label, count): " << label << " " << count << "\n";

    // tuple_size, tuple_element
    using T = tuple<int, string, double>;
    cout << "  tuple_size: " << tuple_size<T>::value << "\n";
    static_assert(is_same_v<tuple_element<1, T>::type, string>, "2nd element is string");
    cout << "  tuple_element<1>: string (verified at compile time)\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 7 (GOOGLE LEVEL): Event System with variant & visit
// ─────────────────────────────────────────────
struct UserCreated  { string name; string email; };
struct OrderPlaced  { int orderId; double amount; };
struct PaymentReceived { int orderId; string method; };
struct SystemShutdown{};

using Event = variant<UserCreated, OrderPlaced, PaymentReceived, SystemShutdown>;

class EventBus {
public:
    void publish(Event e) { events_.push_back(move(e)); }

    void processAll() {
        for (auto& e : events_) {
            visit(Overload{
                [](const UserCreated& ev) {
                    cout << "  [USER]    Created: " << ev.name << " <" << ev.email << ">\n";
                },
                [](const OrderPlaced& ev) {
                    cout << "  [ORDER]   Placed #" << ev.orderId
                         << " amount=$" << fixed << defaultfloat << ev.amount << "\n";
                },
                [](const PaymentReceived& ev) {
                    cout << "  [PAYMENT] Order #" << ev.orderId
                         << " via " << ev.method << "\n";
                },
                [](const SystemShutdown&) {
                    cout << "  [SYSTEM]  Shutdown event received\n";
                }
            }, e);
        }
        events_.clear();
    }

    int pending() const { return events_.size(); }

private:
    vector<Event> events_;
};

void program7_event_system() {
    cout << "\n=== Event System: variant + visit ===\n";

    EventBus bus;
    bus.publish(UserCreated{"Alice", "alice@google.com"});
    bus.publish(OrderPlaced{1001, 149.99});
    bus.publish(UserCreated{"Bob", "bob@google.com"});
    bus.publish(PaymentReceived{1001, "credit_card"});
    bus.publish(OrderPlaced{1002, 29.99});
    bus.publish(PaymentReceived{1002, "paypal"});
    bus.publish(SystemShutdown{});

    cout << "  Pending events: " << bus.pending() << "\n";
    cout << "  Processing...\n";
    bus.processAll();
    cout << "  After processing: " << bus.pending() << " events\n";
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: When to use optional vs pair<bool, T> vs pointer?
      → optional: semantically clearest. T is optional, not an error.
        pair<bool, T>: older idiom, more verbose, T always constructed.
        pointer (T*): raw ptr has ownership issues; can point elsewhere.
        optional is the modern C++17 preferred approach.

  Q2: What is std::variant and how does it differ from union?
      → Both store one of multiple types. But:
        union: raw, no type tracking, UB if wrong type accessed.
        variant: type-safe, tracks active type, throws on wrong access.
        variant also supports non-trivial types (string, vector) — union can't.

  Q3: What is the difference between std::any and std::variant?
      → variant<Ts...>: closed set of types, known at compile time. Efficient.
        any: open type set, any copyable type. Type erasure via virtual calls.
        Use variant when you know all types; any when the type is truly unknown.

  Q4: Why is string_view better than const string& for parameters?
      → string_view: no conversion/copy for string literals, char*, string.
        const string&: if called with "literal", a temporary string is created (allocation).
        string_view is zero-allocation, O(1) copy.
        CAVEAT: must not outlive the underlying string data!

  Q5: What are structured bindings and what types support them?
      → auto [a, b, c] = x; — binds names to elements of x.
        Supported: arrays, std::pair, std::tuple, structs/aggregates
                   (public data members), custom types with get<N>.
        Huge readability improvement for map iteration, function returns.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=========================================\n";
    cout << "  TOPIC 28: C++17 MODERN TYPES           \n";
    cout << "  optional, variant, any, string_view    \n";
    cout << "=========================================\n";

    program1_optional();
    program2_variant();
    program3_any();
    program4_string_view();
    program5_structured_bindings();
    program6_tuple();
    program7_event_system();

    return 0;
}
