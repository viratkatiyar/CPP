/*
===============================================================================
  TOPIC 28 – FILE 2: ADVANCED C++17 TYPES — DEEP DIVE
  28_CPP17_Modern_Types/modern_types_advanced.cpp
===============================================================================

  COVERS:
  - std::visit with overloaded visitor + stateful visitor (AST evaluator)
  - std::optional chains (parse pipeline, monadic operations)
  - Type-safe state machine using std::variant
  - std::any as heterogeneous property map (runtime reflection)
  - std::string_view performance tricks (tokenizer, split)
  - Advanced tuple: apply, for_each over tuple, type manipulation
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
#include <functional>
#include <sstream>
#include <cassert>
#include <charconv>   // std::from_chars
using namespace std;

// ─────────────────────────────────────────────
//  Overloaded visitor helper (deduction guide)
// ─────────────────────────────────────────────
template<typename... Fs>
struct Overload : Fs... { using Fs::operator()...; };
template<typename... Fs>
Overload(Fs...) -> Overload<Fs...>;

// ─────────────────────────────────────────────
//  1. Expression Tree Evaluator with std::variant
// ─────────────────────────────────────────────
/*
  THEORY:
  AST (Abstract Syntax Tree) is a textbook use case for variant.
  Each node is ONE OF: number, add, sub, mul, div.
  std::visit dispatches to the correct evaluation rule.
  This replaces virtual functions entirely — compile-time dispatch.
*/
// Node type (self-referential via unique_ptr)
struct ExprNode;
using ExprPtr = unique_ptr<ExprNode>;

struct ExprNode {
    struct NumNode   { double value; };
    struct BinOpNode { char op; ExprPtr left, right; };
    using Data = variant<NumNode, BinOpNode>;
    Data data;

    static ExprPtr num(double v) {
        auto e = make_unique<ExprNode>();
        e->data = NumNode{v};
        return e;
    }
    static ExprPtr op(char o, ExprPtr l, ExprPtr r) {
        auto e = make_unique<ExprNode>();
        e->data = BinOpNode{o, move(l), move(r)};
        return e;
    }
};

double evaluate(const ExprNode& node) {
    return visit(Overload{
        [](const ExprNode::NumNode& n) { return n.value; },
        [](const ExprNode::BinOpNode& b) {
            double lv = evaluate(*b.left);
            double rv = evaluate(*b.right);
            switch (b.op) {
                case '+': return lv + rv;
                case '-': return lv - rv;
                case '*': return lv * rv;
                case '/':
                    if (rv == 0) throw runtime_error("Division by zero");
                    return lv / rv;
                default:  throw runtime_error(string("Unknown op: ") + b.op);
            }
        }
    }, node.data);
}

string toString(const ExprNode& node) {
    return visit(Overload{
        [](const ExprNode::NumNode& n) { return to_string(n.value); },
        [](const ExprNode::BinOpNode& b) {
            return "(" + toString(*b.left) + " " + b.op + " " + toString(*b.right) + ")";
        }
    }, node.data);
}

void program1_expression_tree() {
    cout << "=== Expression Tree Evaluator (variant + visit) ===\n";

    // Build: (3 + 4) * (10 - 2)
    auto expr = ExprNode::op('*',
        ExprNode::op('+', ExprNode::num(3), ExprNode::num(4)),
        ExprNode::op('-', ExprNode::num(10), ExprNode::num(2))
    );
    cout << "  expr: " << toString(*expr) << "\n";
    cout << "  eval: " << evaluate(*expr) << "\n";  // 56

    // (100 / 5) + (2 * 3)
    auto expr2 = ExprNode::op('+',
        ExprNode::op('/', ExprNode::num(100), ExprNode::num(5)),
        ExprNode::op('*', ExprNode::num(2), ExprNode::num(3))
    );
    cout << "  expr2: " << toString(*expr2) << "\n";
    cout << "  eval2: " << evaluate(*expr2) << "\n";  // 26

    // Division by zero
    try {
        auto bad = ExprNode::op('/', ExprNode::num(5), ExprNode::num(0));
        evaluate(*bad);
    } catch (const runtime_error& e) {
        cout << "  Error: " << e.what() << "\n";
    }
}

// ─────────────────────────────────────────────
//  2. Type-Safe State Machine with variant
// ─────────────────────────────────────────────
/*
  THEORY:
  State machine: object is always in exactly ONE state.
  variant makes it impossible to be in an invalid state.
  Transitions are functions mapping variant → variant.
  Compiler catches missing state handlers.
*/
struct Idle {};
struct Connecting { string host; int port; };
struct Connected  { string host; int socket_fd; };
struct Error      { string reason; };

using ConnectionState = variant<Idle, Connecting, Connected, Error>;

struct Connection {
    ConnectionState state = Idle{};

    void connect(const string& host, int port) {
        visit(Overload{
            [&](Idle&) {
                cout << "  [->Connecting] to " << host << ":" << port << "\n";
                state = Connecting{host, port};
                // Simulate: always succeeds for demo
                state = Connected{host, 42};
                cout << "  [->Connected] fd=42\n";
            },
            [&](Connected&) { cout << "  [Already connected]\n"; },
            [](auto&)       { cout << "  [Cannot connect from current state]\n"; }
        }, state);
    }

    void disconnect() {
        visit(Overload{
            [&](Connected& c) {
                cout << "  [Disconnecting from " << c.host << " fd=" << c.socket_fd << "]\n";
                state = Idle{};
            },
            [](Idle&) { cout << "  [Already disconnected]\n"; },
            [](auto&) { cout << "  [Cannot disconnect from current state]\n"; }
        }, state);
    }

    void fail(const string& reason) {
        cout << "  [->Error: " << reason << "]\n";
        state = Error{reason};
    }

    string stateName() const {
        return visit(Overload{
            [](const Idle&)       { return string("Idle"); },
            [](const Connecting&) { return string("Connecting"); },
            [](const Connected& c){ return "Connected(" + c.host + ")"; },
            [](const Error& e)    { return "Error(" + e.reason + ")"; }
        }, state);
    }
};

void program2_state_machine() {
    cout << "\n=== Type-Safe State Machine (variant) ===\n";

    Connection conn;
    cout << "  State: " << conn.stateName() << "\n";

    conn.connect("db.example.com", 5432);
    cout << "  State: " << conn.stateName() << "\n";

    conn.connect("other.com", 80);  // already connected
    cout << "  State: " << conn.stateName() << "\n";

    conn.disconnect();
    cout << "  State: " << conn.stateName() << "\n";

    conn.fail("DNS resolution failed");
    cout << "  State: " << conn.stateName() << "\n";
    conn.disconnect();  // from error state
}

// ─────────────────────────────────────────────
//  3. Optional Monad — Parse Pipeline
// ─────────────────────────────────────────────
/*
  THEORY:
  optional<T> can be used as a monad: chain operations where
  any step can "short-circuit" by returning nullopt.
  
  Manual chain:
    optional<T1> -> transform -> optional<T2> -> and_then -> optional<T3>
  
  C++23 has .transform() and .and_then() natively.
  Here we implement them as free functions for C++17.
*/
template<typename T, typename F>
auto opt_transform(optional<T> opt, F f) -> optional<invoke_result_t<F,T>> {
    if (opt) return f(*opt);
    return nullopt;
}

template<typename T, typename F>
auto opt_and_then(optional<T> opt, F f) -> invoke_result_t<F,T> {
    if (opt) return f(*opt);
    return nullopt;
}

optional<string_view> firstToken(string_view s) {
    size_t start = s.find_first_not_of(" \t");
    if (start == string_view::npos) return nullopt;
    size_t end = s.find_first_of(" \t", start);
    return s.substr(start, end == string_view::npos ? string_view::npos : end - start);
}

optional<double> parseDouble(string_view sv) {
    double val;
    auto [ptr, ec] = from_chars(sv.data(), sv.data() + sv.size(), val);
    if (ec != errc{}) return nullopt;
    if (ptr != sv.data() + sv.size()) return nullopt;  // trailing chars
    return val;
}

optional<double> parsePositive(double v) {
    return v > 0 ? optional<double>(v) : nullopt;
}

void program3_optional_chain() {
    cout << "\n=== Optional Monad — Parse Pipeline ===\n";

    // Parse pipeline: string -> first token -> double -> must be positive
    auto pipeline = [](string_view input) -> optional<double> {
        return opt_and_then(
            opt_transform(
                opt_and_then(firstToken(input), parseDouble),
                [](double v) { return v; }
            ),
            parsePositive
        );
    };

    for (auto& s : {"  3.14  rest", "  -2.5", "  abc", "  0", "  99.9"}) {
        auto result = pipeline(s);
        cout << "  \"" << s << "\" -> ";
        if (result) cout << "ok: " << *result << "\n";
        else        cout << "nullopt\n";
    }

    // Optional with containers: filter nullouts
    vector<optional<int>> maybes = {1, nullopt, 3, nullopt, 5, 6, nullopt};
    vector<int> values;
    for (auto& m : maybes) if (m) values.push_back(*m);
    cout << "  Filtered optionals: ";
    for (int x : values) cout << x << " ";
    cout << "\n";
}

// ─────────────────────────────────────────────
//  4. Heterogeneous Property Map with std::any
// ─────────────────────────────────────────────
/*
  THEORY:
  A property map stores typed values under string keys.
  std::any provides the type-erased container.
  Useful for: config systems, entity-component, scripting bridges.
*/
class PropertyMap {
public:
    template<typename T>
    void set(const string& key, T val) {
        props_[key] = any(move(val));
    }

    template<typename T>
    optional<T> get(const string& key) const {
        auto it = props_.find(key);
        if (it == props_.end()) return nullopt;
        if (it->second.type() != typeid(T)) return nullopt;
        return any_cast<T>(it->second);
    }

    template<typename T>
    T getOr(const string& key, T def) const {
        return get<T>(key).value_or(def);
    }

    bool has(const string& key) const { return props_.count(key) > 0; }
    void remove(const string& key)    { props_.erase(key); }
    size_t size() const               { return props_.size(); }

    void dump() const {
        for (auto& [k, v] : props_)
            cout << "    " << k << " : " << v.type().name() << "\n";
    }

private:
    map<string, any> props_;
};

void program4_property_map() {
    cout << "\n=== Heterogeneous Property Map (std::any) ===\n";

    PropertyMap pm;
    pm.set<string>("name",    "Alice Johnson");
    pm.set<int>   ("age",     28);
    pm.set<double>("salary",  95000.0);
    pm.set<bool>  ("active",  true);
    pm.set<vector<string>>("tags", {"engineer", "senior", "lead"});

    cout << "  Properties:\n"; pm.dump();

    cout << "\n  Typed access:\n";
    cout << "  name   = " << pm.getOr<string>("name",   "unknown") << "\n";
    cout << "  age    = " << pm.getOr<int>   ("age",    0)         << "\n";
    cout << "  salary = " << pm.getOr<double>("salary", 0.0)       << "\n";
    cout << "  active = " << boolalpha << pm.getOr<bool>("active", false) << "\n";

    // Type mismatch → nullopt
    auto wrongType = pm.get<int>("name");
    cout << "  get<int>(\"name\"): "
         << (wrongType ? to_string(*wrongType) : "nullopt (wrong type)") << "\n";

    // Missing key
    auto missing = pm.get<string>("email");
    cout << "  get<string>(\"email\"): "
         << (missing ? *missing : "nullopt (not found)") << "\n";

    // Update
    pm.set<double>("salary", 110000.0);
    cout << "  updated salary = " << pm.getOr<double>("salary", 0.0) << "\n";

    pm.remove("age");
    cout << "  after remove(age), size = " << pm.size() << "\n";
}

// ─────────────────────────────────────────────
//  5. string_view — Fast Tokenizer & String Algorithms
// ─────────────────────────────────────────────
/*
  THEORY:
  string_view with std::from_chars: zero-allocation parsing pipeline.
  All operations below: zero dynamic allocation.
*/
vector<string_view> split(string_view sv, char delim) {
    vector<string_view> parts;
    while (!sv.empty()) {
        size_t pos = sv.find(delim);
        if (pos == string_view::npos) {
            parts.push_back(sv);
            break;
        }
        parts.push_back(sv.substr(0, pos));
        sv.remove_prefix(pos + 1);
    }
    return parts;
}

string_view ltrim(string_view sv) {
    auto pos = sv.find_first_not_of(" \t\n\r");
    return pos == string_view::npos ? "" : sv.substr(pos);
}

string_view rtrim(string_view sv) {
    auto pos = sv.find_last_not_of(" \t\n\r");
    return pos == string_view::npos ? "" : sv.substr(0, pos + 1);
}

string_view trim(string_view sv) { return ltrim(rtrim(sv)); }

void program5_string_view_advanced() {
    cout << "\n=== string_view — Fast Tokenizer ===\n";

    // Split CSV without copying
    string_view csv = "Alice,28,Engineering,Senior";
    auto fields = split(csv, ',');
    cout << "  CSV fields:\n";
    for (size_t i = 0; i < fields.size(); i++)
        cout << "    [" << i << "] \"" << fields[i] << "\"\n";

    // Parse log line: "2024-01-15 12:30:45 INFO  Server started"
    string_view log = "2024-01-15 12:30:45 INFO  Server started on port 8080";
    auto parts = split(log, ' ');
    cout << "\n  Log parse:\n";
    cout << "    date=" << parts[0] << "\n";
    cout << "    time=" << parts[1] << "\n";
    cout << "    level=" << parts[2] << "\n";

    // Trim operations (all zero-allocation)
    string_view padded = "  \t  hello world  \t  ";
    cout << "\n  trim(\"" << padded << "\") = \"" << trim(padded) << "\"\n";

    // from_chars: parse multiple numbers from string_view
    string_view data = "100 200 300 400 500";
    vector<int> numbers;
    while (!data.empty()) {
        data = ltrim(data);
        if (data.empty()) break;
        int val;
        auto [ptr, ec] = from_chars(data.data(), data.data() + data.size(), val);
        if (ec != errc{}) break;
        numbers.push_back(val);
        data.remove_prefix(ptr - data.data());
    }
    cout << "  from_chars parse: ";
    for (int x : numbers) cout << x << " ";
    cout << "\n";

    // Benchmark insight:
    // string substr: allocates memory each time O(N) allocation
    // string_view substr: O(1), pointer arithmetic, zero allocation
    cout << "  [All operations above: ZERO heap allocations]\n";
}

// ─────────────────────────────────────────────
//  6. Advanced Tuple: std::apply & for_each over tuple
// ─────────────────────────────────────────────
// Compile-time for_each over tuple elements
template<typename Tuple, typename F, size_t... I>
void tupleForEachImpl(Tuple& t, F f, index_sequence<I...>) {
    (f(get<I>(t)), ...);  // fold expression
}

template<typename Tuple, typename F>
void tupleForEach(Tuple& t, F f) {
    tupleForEachImpl(t, f, make_index_sequence<tuple_size_v<Tuple>>{});
}

// Print any tuple
template<typename... Ts>
void printTuple(const tuple<Ts...>& t) {
    cout << "(";
    size_t i = 0;
    tupleForEach(const_cast<tuple<Ts...>&>(t), [&i](auto& val) {
        if (i++) cout << ", ";
        cout << val;
    });
    cout << ")";
}

void program6_advanced_tuple() {
    cout << "\n=== Advanced Tuple: apply, for_each ===\n";

    // std::apply: unpack tuple as function arguments
    auto add3 = [](int a, int b, int c){ return a + b + c; };
    auto args = make_tuple(10, 20, 30);
    int sum = apply(add3, args);
    cout << "  apply(add3, (10,20,30)) = " << sum << "\n";

    // apply with printf-style
    auto logMsg = [](const string& level, int code, const string& msg) {
        cout << "  [" << level << " " << code << "] " << msg << "\n";
    };
    auto logArgs = make_tuple(string("ERROR"), 404, string("Not found"));
    apply(logMsg, logArgs);

    // tupleForEach: print / transform
    auto mixed = make_tuple(42, 3.14, string("hello"), true);
    cout << "  tupleForEach (print): ";
    tupleForEach(mixed, [](auto& x){ cout << "[" << x << "] "; });
    cout << "\n";

    // printTuple
    cout << "  printTuple: ";
    printTuple(make_tuple(1, "hello", 3.14, false));
    cout << "\n";

    // tuple as heterogeneous accumulator (compile-time type list)
    auto transforms = make_tuple(
        [](int x){ return x * 2; },
        [](int x){ return x + 10; },
        [](int x){ return x * x; }
    );
    int val = 5;
    tupleForEach(transforms, [&val](auto& f){ val = f(val); });
    // start=5 → *2=10 → +10=20 → sq=400
    cout << "  pipeline on 5: " << val << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=====================================================\n";
    cout << "  TOPIC 28 FILE 2: ADVANCED C++17 TYPES             \n";
    cout << "  Expression Tree, State Machine, Optional Monad    \n";
    cout << "  Property Map, string_view Tokenizer, Tuple        \n";
    cout << "=====================================================\n";

    program1_expression_tree();
    program2_state_machine();
    program3_optional_chain();
    program4_property_map();
    program5_string_view_advanced();
    program6_advanced_tuple();

    return 0;
}
