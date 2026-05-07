/*
===============================================================================
  TOPIC 30 – FILE 2: STRUCTURAL & BEHAVIORAL PATTERNS
  30_Design_Patterns_CPP/patterns_advanced.cpp
===============================================================================

  COVERS (Structural):
  - Decorator: wrap objects to add behavior dynamically
  - Adapter: wrap incompatible interfaces
  - Composite: tree of uniform objects
  - Proxy: lazy init, access control, caching

  COVERS (Behavioral):
  - Strategy: interchangeable algorithms
  - Template Method: define skeleton, subclasses fill in steps
  - Visitor: add operations without modifying classes
  - State: object behavior changes based on state
  - Mediator: centralized communication hub
===============================================================================
*/

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <map>
#include <algorithm>
#include <numeric>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <cassert>
#include <ranges>
using namespace std;

// ─────────────────────────────────────────────
//  1. DECORATOR — Add Behavior Without Subclassing
// ─────────────────────────────────────────────
/*
  THEORY:
  Decorator wraps a component and forwards calls, adding behavior.
  Unlike inheritance: can compose multiple decorators at runtime.
  C++ advantage: templated decorator is zero-overhead at compile time.
*/
class TextComponent {
public:
    virtual ~TextComponent() = default;
    virtual string render() const = 0;
};

class PlainText : public TextComponent {
    string text_;
public:
    explicit PlainText(string t) : text_(move(t)) {}
    string render() const override { return text_; }
};

class TextDecorator : public TextComponent {
protected:
    unique_ptr<TextComponent> wrapped_;
public:
    explicit TextDecorator(unique_ptr<TextComponent> c) : wrapped_(move(c)) {}
};

class BoldDecorator : public TextDecorator {
public:
    using TextDecorator::TextDecorator;
    string render() const override { return "<b>" + wrapped_->render() + "</b>"; }
};

class ItalicDecorator : public TextDecorator {
public:
    using TextDecorator::TextDecorator;
    string render() const override { return "<i>" + wrapped_->render() + "</i>"; }
};

class ColorDecorator : public TextDecorator {
    string color_;
public:
    ColorDecorator(unique_ptr<TextComponent> c, string col)
        : TextDecorator(move(c)), color_(move(col)) {}
    string render() const override {
        return "<span color=\"" + color_ + "\">" + wrapped_->render() + "</span>";
    }
};

// Compile-time decorator: zero overhead
template<typename Component>
class LoggingDecorator {
public:
    explicit LoggingDecorator(Component comp) : comp_(move(comp)) {}

    string render() const {
        cout << "  [LOG] rendering component\n";
        string result = comp_.render();
        cout << "  [LOG] rendered: " << result.size() << " chars\n";
        return result;
    }

private:
    Component comp_;
};

void program1_decorator() {
    cout << "=== Decorator Pattern ===\n";

    // Runtime composition
    auto text = make_unique<PlainText>("Hello, World!");
    cout << "  plain:               " << text->render() << "\n";

    auto bold = make_unique<BoldDecorator>(make_unique<PlainText>("Hello!"));
    cout << "  bold:                " << bold->render() << "\n";

    // Stack decorators
    unique_ptr<TextComponent> t = make_unique<PlainText>("C++ Rocks");
    t = make_unique<ItalicDecorator>(move(t));
    t = make_unique<BoldDecorator>(move(t));
    t = make_unique<ColorDecorator>(move(t), "#FF0000");
    cout << "  bold+italic+colored: " << t->render() << "\n";

    // Compile-time decorator
    LoggingDecorator<PlainText> logged{PlainText{"compile-time decorated"}};
    cout << "  compile-time result: " << logged.render() << "\n";
}

// ─────────────────────────────────────────────
//  2. ADAPTER — Bridge Incompatible Interfaces
// ─────────────────────────────────────────────
/*
  THEORY:
  Adapter converts one interface to another.
  Object adapter: holds the adaptee by pointer (runtime, flexible).
  Class adapter: multiple inheritance (C++ specific, compile-time).
*/
// New interface: JSON serialization
class JsonSerializer {
public:
    virtual ~JsonSerializer() = default;
    virtual string toJson() const = 0;
};

// Old "legacy" class: no JSON support
class LegacyUser {
public:
    LegacyUser(int id, string name, string email)
        : id_(id), name_(move(name)), email_(move(email)) {}
    string getName()  const { return name_; }
    string getEmail() const { return email_; }
    int    getId()    const { return id_; }

private:
    int id_; string name_, email_;
};

// Object Adapter: wrap LegacyUser to implement JsonSerializer
class UserJsonAdapter : public JsonSerializer {
public:
    explicit UserJsonAdapter(const LegacyUser& user) : user_(user) {}

    string toJson() const override {
        ostringstream oss;
        oss << R"({"id":)" << user_.getId()
            << R"(,"name":")" << user_.getName() << "\""
            << R"(,"email":")" << user_.getEmail() << "\"}";
        return oss.str();
    }

private:
    const LegacyUser& user_;
};

// Service that works with JsonSerializer
void sendToApi(const JsonSerializer& obj) {
    cout << "  [API] POST " << obj.toJson() << "\n";
}

void program2_adapter() {
    cout << "\n=== Adapter Pattern ===\n";

    LegacyUser alice(1, "Alice Johnson", "alice@example.com");
    LegacyUser bob  (2, "Bob Smith",     "bob@example.com");

    UserJsonAdapter aliceJson(alice);
    UserJsonAdapter bobJson  (bob);

    sendToApi(aliceJson);
    sendToApi(bobJson);

    // Function adapter: adapt std::function signature
    auto oldCallback = [](int code, const string& msg) {
        cout << "  [OldCb] code=" << code << " msg=" << msg << "\n";
    };
    // New interface: expects void(string) only
    function<void(string)> newCallback =
        [oldCallback](const string& msg) { oldCallback(200, msg); };

    newCallback("Adapted call");
}

// ─────────────────────────────────────────────
//  3. COMPOSITE — Uniform Tree of Objects
// ─────────────────────────────────────────────
/*
  THEORY:
  Leaf and Composite share the SAME interface.
  A Composite contains leaves and other composites.
  Clients treat individual objects and compositions uniformly.
  Use case: file system, UI trees, expression trees, scene graphs.
*/
class FileSystemNode {
public:
    virtual ~FileSystemNode() = default;
    virtual string name() const = 0;
    virtual size_t size() const = 0;
    virtual void print(int depth = 0) const = 0;
    virtual void add(unique_ptr<FileSystemNode>) {
        throw runtime_error("Not a directory");
    }
};

class File : public FileSystemNode {
    string name_; size_t size_;
public:
    File(string n, size_t s) : name_(move(n)), size_(s) {}
    string name() const override { return name_; }
    size_t size() const override { return size_; }
    void print(int depth) const override {
        cout << string(depth*2, ' ') << "📄 " << name_
             << " (" << size_ << "B)\n";
    }
};

class Directory : public FileSystemNode {
    string name_;
    vector<unique_ptr<FileSystemNode>> children_;
public:
    explicit Directory(string n) : name_(move(n)) {}
    string name() const override { return name_; }
    size_t size() const override {
        size_t total = 0;
        for (auto& c : children_) total += c->size();
        return total;
    }
    void add(unique_ptr<FileSystemNode> child) override {
        children_.push_back(move(child));
    }
    void print(int depth = 0) const override {
        cout << string(depth*2, ' ') << "📁 " << name_
             << "/ (" << size() << "B total)\n";
        for (auto& c : children_) c->print(depth + 1);
    }
};

void program3_composite() {
    cout << "\n=== Composite Pattern (File System) ===\n";

    auto root = make_unique<Directory>("root");
    auto home = make_unique<Directory>("home");
    auto alice = make_unique<Directory>("alice");

    alice->add(make_unique<File>("main.cpp",  2048));
    alice->add(make_unique<File>("utils.h",   512));
    alice->add(make_unique<File>("notes.txt", 256));

    auto docs = make_unique<Directory>("docs");
    docs->add(make_unique<File>("resume.pdf",  102400));
    docs->add(make_unique<File>("cover.docx",   51200));
    alice->add(move(docs));

    home->add(move(alice));
    home->add(make_unique<File>(".bashrc", 1024));

    root->add(move(home));
    root->add(make_unique<File>("etc.conf", 256));

    root->print();
    cout << "  Root total size: " << root->size() << " bytes\n";
}

// ─────────────────────────────────────────────
//  4. STRATEGY — Interchangeable Algorithms
// ─────────────────────────────────────────────
/*
  THEORY:
  Strategy encapsulates ALGORITHM family.
  The context uses a strategy via pointer/function.
  Switch strategies at runtime without changing the context.
  C++: lambda strategies are zero-overhead when stored as function<>.
       Template strategies are zero-overhead at compile time.
*/
class Sorter {
public:
    using Strategy = function<void(vector<int>&)>;

    explicit Sorter(Strategy s) : strategy_(move(s)) {}

    void sort(vector<int>& data) const { strategy_(data); }

    static Sorter bubbleSort() {
        return Sorter([](vector<int>& v) {
            for (size_t i = 0; i < v.size(); i++)
                for (size_t j = 0; j+1 < v.size()-i; j++)
                    if (v[j] > v[j+1]) swap(v[j], v[j+1]);
        });
    }

    static Sorter stlSort() {
        return Sorter([](vector<int>& v) { std::sort(v.begin(), v.end()); });
    }

    static Sorter stlStableSort() {
        return Sorter([](vector<int>& v) { std::stable_sort(v.begin(), v.end()); });
    }

    static Sorter reverseSort() {
        return Sorter([](vector<int>& v) {
            std::sort(v.begin(), v.end(), greater<int>{});
        });
    }

private:
    Strategy strategy_;
};

void program4_strategy() {
    cout << "\n=== Strategy Pattern (Sorting) ===\n";

    auto print = [](const string& label, const vector<int>& v) {
        cout << "  " << label << ": ";
        for (int x : v) cout << x << " ";
        cout << "\n";
    };

    vector<int> base = {5, 2, 8, 1, 9, 3, 7, 4, 6};

    auto run = [&](const string& name, Sorter& s) {
        auto v = base;
        s.sort(v);
        print(name, v);
    };

    auto bubble  = Sorter::bubbleSort();
    auto stl     = Sorter::stlSort();
    auto stable  = Sorter::stlStableSort();
    auto rev     = Sorter::reverseSort();

    run("bubble_sort", bubble);
    run("stl_sort",    stl);
    run("stable_sort", stable);
    run("reverse_sort",rev);
}

// ─────────────────────────────────────────────
//  5. VISITOR — Add Operations Without Modifying Classes
// ─────────────────────────────────────────────
/*
  THEORY:
  Visitor separates ALGORITHM from OBJECT STRUCTURE.
  Double dispatch: element.accept(visitor) → visitor.visit(element).
  Add new operations by writing new Visitor classes, NOT modifying elements.
  C++ implementation: CRTP for zero-overhead dispatch in hot paths.
*/
struct Circle;
struct Rectangle;
struct Triangle;

class ShapeVisitor {
public:
    virtual ~ShapeVisitor() = default;
    virtual void visit(const Circle&)    = 0;
    virtual void visit(const Rectangle&) = 0;
    virtual void visit(const Triangle&)  = 0;
};

struct Shape2 {
    virtual ~Shape2() = default;
    virtual void accept(ShapeVisitor& v) const = 0;
};

struct Circle : Shape2 {
    double r;
    explicit Circle(double r_) : r(r_) {}
    void accept(ShapeVisitor& v) const override { v.visit(*this); }
};
struct Rectangle : Shape2 {
    double w, h;
    Rectangle(double w_, double h_) : w(w_), h(h_) {}
    void accept(ShapeVisitor& v) const override { v.visit(*this); }
};
struct Triangle : Shape2 {
    double a, b, c;
    Triangle(double a_, double b_, double c_) : a(a_), b(b_), c(c_) {}
    void accept(ShapeVisitor& v) const override { v.visit(*this); }
};

// Visitor 1: compute area
class AreaVisitor : public ShapeVisitor {
public:
    double total = 0;
    void visit(const Circle& c)    override { total += 3.14159 * c.r * c.r; }
    void visit(const Rectangle& r) override { total += r.w * r.h; }
    void visit(const Triangle& t)  override {
        double s = (t.a+t.b+t.c)/2;  // Heron's formula
        total += sqrt(s*(s-t.a)*(s-t.b)*(s-t.c));
    }
};

// Visitor 2: describe shapes
class DescribeVisitor : public ShapeVisitor {
public:
    void visit(const Circle& c)    override {
        cout << "    Circle r=" << c.r << " area=" << fixed << setprecision(2) << 3.14159*c.r*c.r << "\n";
    }
    void visit(const Rectangle& r) override {
        cout << "    Rect " << r.w << "x" << r.h << " area=" << r.w*r.h << "\n";
    }
    void visit(const Triangle& t)  override {
        cout << "    Triangle sides=" << t.a << "," << t.b << "," << t.c << "\n";
    }
};

void program5_visitor() {
    cout << "\n=== Visitor Pattern ===\n";

    vector<unique_ptr<Shape2>> shapes;
    shapes.push_back(make_unique<Circle>(   5.0));
    shapes.push_back(make_unique<Rectangle>(3.0, 4.0));
    shapes.push_back(make_unique<Triangle>( 3.0, 4.0, 5.0));
    shapes.push_back(make_unique<Circle>(   1.0));

    cout << "  All shapes:\n";
    DescribeVisitor desc;
    for (auto& s : shapes) s->accept(desc);

    AreaVisitor area;
    for (auto& s : shapes) s->accept(area);
    cout << "  Total area: " << fixed << setprecision(2) << area.total << "\n";
}

// ─────────────────────────────────────────────
//  6. MEDIATOR — Centralized Communication
// ─────────────────────────────────────────────
/*
  THEORY:
  Objects communicate through a MEDIATOR instead of directly.
  Reduces coupling: colleagues only know the mediator, not each other.
  Use case: chat room, air traffic control, UI component coordination.
*/
class ChatMediator;

class ChatUser {
public:
    ChatUser(string name, ChatMediator& mediator)
        : name_(move(name)), mediator_(mediator) {}

    void send(const string& msg);    // defined after ChatMediator

    void receive(const string& from, const string& msg) {
        cout << "  [" << name_ << "] received from " << from << ": " << msg << "\n";
    }

    const string& name() const { return name_; }

private:
    string        name_;
    ChatMediator& mediator_;
};

class ChatMediator {
public:
    void registerUser(ChatUser& u) {
        users_[u.name()] = &u;
    }

    void sendMessage(const string& from, const string& to, const string& msg) {
        if (to.empty()) {
            // Broadcast
            for (auto& [name, user] : users_)
                if (name != from) user->receive(from, msg);
        } else {
            auto it = users_.find(to);
            if (it != users_.end()) it->second->receive(from, msg);
            else cout << "  [Mediator] User '" << to << "' not found\n";
        }
    }

private:
    map<string, ChatUser*> users_;
};

void ChatUser::send(const string& msg) {
    cout << "  [" << name_ << "] sends: " << msg << "\n";
    mediator_.sendMessage(name_, "", msg);
}

void program6_mediator() {
    cout << "\n=== Mediator Pattern (Chat Room) ===\n";

    ChatMediator chat;
    ChatUser alice("Alice", chat);
    ChatUser bob  ("Bob",   chat);
    ChatUser carol("Carol", chat);

    chat.registerUser(alice);
    chat.registerUser(bob);
    chat.registerUser(carol);

    alice.send("Hello everyone!");
    cout << "\n";

    // Direct message (Mediator routes it)
    cout << "  [Alice] DM to Bob: Hey Bob!\n";
    chat.sendMessage("Alice", "Bob", "Hey Bob!");
    cout << "\n";

    bob.send("Good morning!");
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=====================================================\n";
    cout << "  TOPIC 30 FILE 2: STRUCTURAL & BEHAVIORAL PATTERNS \n";
    cout << "  Decorator, Adapter, Composite, Strategy,          \n";
    cout << "  Visitor, Mediator                                  \n";
    cout << "=====================================================\n";

    program1_decorator();
    program2_adapter();
    program3_composite();
    program4_strategy();
    program5_visitor();
    program6_mediator();

    return 0;
}
