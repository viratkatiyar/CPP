/*
===============================================================================
  TOPIC 15: OOP — POLYMORPHISM IN C++
  Folder: 15_OOP_Polymorphism/
===============================================================================

  THEORY:
  ─────────────────────────────────────────────────────────────────
  Polymorphism = "many forms" — the same interface, different behavior
  depending on actual object type.

  TWO TYPES:
  ┌────────────────────────────────────────────────────────────────┐
  │ 1. COMPILE-TIME (Static) Polymorphism                         │
  │    Resolved at compile time. Zero runtime overhead.           │
  │    ─────────────────────────────────────────────────────────  │
  │    • Function overloading                                     │
  │    • Operator overloading                                     │
  │    • Template (generic programming)                           │
  │    • CRTP (Curiously Recurring Template Pattern)              │
  └────────────────────────────────────────────────────────────────┘
  ┌────────────────────────────────────────────────────────────────┐
  │ 2. RUNTIME (Dynamic) Polymorphism                             │
  │    Resolved at runtime via virtual dispatch (vtable lookup).  │
  │    Small overhead per call (~ns).                             │
  │    ─────────────────────────────────────────────────────────  │
  │    • virtual functions                                        │
  │    • Pure virtual functions / abstract classes               │
  │    • override keyword (C++11)                                │
  └────────────────────────────────────────────────────────────────┘

  VIRTUAL FUNCTIONS & VTABLE:
  - Each class with virtual functions has a vtable (pointer table)
  - Each object has a hidden vptr pointing to the class's vtable
  - Virtual call: dereference vptr → index into vtable → call function
  - Cost: one indirection + cache miss (vs direct call for non-virtual)

  Memory Layout with virtual:
  ┌─────────────────────────────────────────────┐
  │  Base Object:   [vptr | data... ]            │
  │                    ↓                         │
  │  vtable: [ Base::func1, Base::func2, ... ]   │
  │                                              │
  │  Derived Object: [vptr | base_data | new_data]│
  │                    ↓                         │
  │  vtable: [ Derived::func1, Base::func2, ... ] │
  └─────────────────────────────────────────────┘

  PURE VIRTUAL & ABSTRACT CLASSES:
  virtual void draw() = 0;   // pure virtual
  - Class with at least one pure virtual = ABSTRACT
  - Cannot instantiate abstract class directly
  - Derived MUST override all pure virtual functions
  - Defines an INTERFACE (contract)

  override & final (C++11):
  override — tells compiler this should override a base virtual function
             Generates error if no matching virtual in base (typo protection!)
  final    — prevents further overriding: void f() final;
             Can also finalize whole class: class C final : ... {};

  COVARIANT RETURN TYPES:
  Override can return a DERIVED pointer when base returns BASE pointer.
  class Base   { virtual Base*    clone(); };
  class Derived { virtual Derived* clone() override; };  // OK!

  SLICING PROBLEM:
  Base b = derived_obj;   // SLICES! Derived part is cut off.
  ALWAYS use pointer or reference for polymorphism:
  Base* b = &derived_obj;  // virtual dispatch works correctly

===============================================================================
*/

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <cmath>
using namespace std;

// ─────────────────────────────────────────────
//  PROGRAM 1 (BASIC): Virtual Functions & Override
// ─────────────────────────────────────────────
class Shape {
public:
    explicit Shape(const string& color = "white") : color_(color) {}
    virtual ~Shape() = default;

    // Pure virtual: every shape must implement these
    virtual double area()      const = 0;
    virtual double perimeter() const = 0;
    virtual string name()      const = 0;

    // Non-pure virtual: default implementation, can override
    virtual void draw() const {
        cout << "  Drawing " << color_ << " " << name()
             << " [area=" << area() << ", perim=" << perimeter() << "]\n";
    }

    string color() const { return color_; }

protected:
    string color_;
};

class Circle : public Shape {
public:
    Circle(double r, const string& c = "red") : Shape(c), radius_(r) {}
    double area()      const override { return M_PI * radius_ * radius_; }
    double perimeter() const override { return 2 * M_PI * radius_; }
    string name()      const override { return "Circle"; }

private:
    double radius_;
};

class Rect : public Shape {
public:
    Rect(double w, double h, const string& c = "blue") : Shape(c), w_(w), h_(h) {}
    double area()      const override { return w_ * h_; }
    double perimeter() const override { return 2 * (w_ + h_); }
    string name()      const override { return "Rectangle"; }

private:
    double w_, h_;
};

class Triangle : public Shape {
public:
    Triangle(double a, double b, double c, const string& col = "green")
        : Shape(col), a_(a), b_(b), c_(c) {}
    double area() const override {
        double s = (a_ + b_ + c_) / 2;
        return sqrt(s * (s-a_) * (s-b_) * (s-c_));
    }
    double perimeter() const override { return a_ + b_ + c_; }
    string name()      const override { return "Triangle"; }

private:
    double a_, b_, c_;
};

void program1_virtual_functions() {
    cout << "=== Virtual Functions & Abstract Class ===\n";

    // Polymorphic container (base class pointers)
    vector<unique_ptr<Shape>> shapes;
    shapes.push_back(make_unique<Circle>  (5.0, "red"));
    shapes.push_back(make_unique<Rect>    (4.0, 6.0, "blue"));
    shapes.push_back(make_unique<Triangle>(3.0, 4.0, 5.0, "green"));
    shapes.push_back(make_unique<Circle>  (2.5, "purple"));

    for (auto& s : shapes) s->draw();

    // Total area (polymorphic)
    double totalArea = 0;
    for (auto& s : shapes) totalArea += s->area();
    cout << "  Total area of " << shapes.size() << " shapes: " << totalArea << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 2 (BASIC): Slicing & Pointer Fix
// ─────────────────────────────────────────────
void program2_object_slicing() {
    cout << "\n=== Object Slicing (Bug & Fix) ===\n";

    Circle c(3.0, "orange");

    // This hierarchy is abstract, so C++ prevents slicing at compile time.
    // In a non-abstract base, `Shape sliced = c;` would discard Circle state.
    const Shape& baseView = c;
    cout << "  [Base view] color: " << baseView.color() << "  (no slicing, just a reference)\n";

    // CORRECT: use pointer / reference
    Shape* ptr = &c;
    Shape& ref = c;
    cout << "  [Pointer] area = " << ptr->area()    << "  (correct!)\n";
    cout << "  [Ref   ] perim = " << ref.perimeter() << "  (correct!)\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 3 (MEDIUM): Override & Final
// ─────────────────────────────────────────────
class Logger {
public:
    virtual void log(const string& msg) {
        cout << "  [BASE LOG] " << msg << "\n";
    }
    virtual void flush() { cout << "  [BASE FLUSH]\n"; }
    virtual ~Logger() = default;
};

class FileLogger : public Logger {
public:
    explicit FileLogger(const string& filename) : filename_(filename) {}
    void log(const string& msg) override {
        cout << "  [FILE:" << filename_ << "] " << msg << "\n";
    }
    // flush() not overridden — uses Logger::flush()

private:
    string filename_;
};

class AsyncLogger final : public FileLogger {   // final: cannot derive further
public:
    AsyncLogger(const string& filename) : FileLogger(filename) {}
    void log(const string& msg) override final {  // final method
        cout << "  [ASYNC|";
        FileLogger::log(msg);  // call parent explicitly
    }
    void flush() override {
        cout << "  [ASYNC FLUSH]\n";
    }
};

// class BadLogger : public AsyncLogger {};  // ERROR: AsyncLogger is final!

void program3_override_final() {
    cout << "\n=== override & final ===\n";

    unique_ptr<Logger> loggers[] = {
        make_unique<Logger>(),
        make_unique<FileLogger>("/var/log/app.log"),
        make_unique<AsyncLogger>("/var/log/async.log"),
    };

    for (auto& l : loggers) {
        l->log("Application started");
        l->flush();
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 4 (MEDIUM): Interface Pattern (Pure Abstract)
// ─────────────────────────────────────────────
/*
   C++ doesn't have Java-style interfaces, but we emulate them:
   - All methods pure virtual
   - No data members
   - Virtual destructor
*/

// Interface 1
class ISerializable {
public:
    virtual string   serialize()          const = 0;
    virtual bool     deserialize(const string&)  = 0;
    virtual ~ISerializable() = default;
};

// Interface 2
class IValidatable {
public:
    virtual bool     validate()     const = 0;
    virtual string   validationMsg() const = 0;
    virtual ~IValidatable() = default;
};

// Interface 3
class IComparable {
public:
    virtual int compareTo(const IComparable&) const = 0;
    virtual ~IComparable() = default;
};

// Concrete class implements all interfaces
class Product : public ISerializable, public IValidatable {
public:
    Product(const string& sku, const string& name, double price, int stock)
        : sku_(sku), name_(name), price_(price), stock_(stock) {}

    string serialize() const override {
        return "sku=" + sku_ + ",name=" + name_ +
               ",price=" + to_string(price_) + ",stock=" + to_string(stock_);
    }
    bool deserialize(const string& s) override {
        cout << "  Deserializing: " << s << "\n";
        return true;
    }
    bool validate() const override {
        return !sku_.empty() && !name_.empty() && price_ > 0 && stock_ >= 0;
    }
    string validationMsg() const override {
        if (sku_.empty())  return "SKU cannot be empty";
        if (name_.empty()) return "Name cannot be empty";
        if (price_ <= 0)   return "Price must be positive";
        if (stock_ < 0)    return "Stock cannot be negative";
        return "Valid";
    }

    void print() const {
        cout << "  Product[" << sku_ << "] " << name_
             << " $" << price_ << " stock=" << stock_
             << " valid=" << boolalpha << validate() << "\n";
    }

private:
    string sku_, name_;
    double price_;
    int    stock_;
};

void program4_interfaces() {
    cout << "\n=== Interface Pattern ===\n";

    vector<Product> products = {
        {"P001", "Keyboard",  49.99, 100},
        {"",     "Mouse",     29.99,  50},   // invalid: empty SKU
        {"P003", "Monitor",  399.00,  -5},   // invalid: negative stock
        {"P004", "Headset",   89.99,   0},
    };

    for (auto& p : products) {
        p.print();
        cout << "    Validation: " << p.validationMsg() << "\n";
        if (p.validate()) cout << "    Serialized: " << p.serialize() << "\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 5 (HARD): CRTP — Compile-Time Polymorphism
// ─────────────────────────────────────────────
/*
   CRTP (Curiously Recurring Template Pattern):
   class Derived : public Base<Derived> { ... };
   
   Enables static polymorphism:
   - Like virtual functions but resolved at COMPILE TIME
   - Zero virtual dispatch overhead
   - Used in: Eigen (math library), Google Abseil, STL enable_if
*/
template<typename Derived>
class Printable {
public:
    void print() const {
        // CRTP: call Derived's implementation without virtual
        static_cast<const Derived*>(this)->printImpl();
    }
    void printTwice() const {
        print(); print();
    }
};

template<typename Derived>
class Clonable {
public:
    Derived clone() const {
        return static_cast<const Derived*>(this)->cloneImpl();
    }
};

class Point2D : public Printable<Point2D>,
               public Clonable<Point2D> {
public:
    Point2D(double x, double y) : x_(x), y_(y) {}

    void printImpl() const {  // called by CRTP Printable::print()
        cout << "  Point2D(" << x_ << ", " << y_ << ")\n";
    }
    Point2D cloneImpl() const { return *this; }

    double x() const { return x_; }
    double y() const { return y_; }

private:
    double x_, y_;
};

class Color3 : public Printable<Color3> {
public:
    Color3(int r, int g, int b) : r_(r), g_(g), b_(b) {}
    void printImpl() const {
        cout << "  Color3(r=" << r_ << " g=" << g_ << " b=" << b_ << ")\n";
    }

private:
    int r_, g_, b_;
};

void program5_crtp() {
    cout << "\n=== CRTP — Compile-Time Polymorphism ===\n";

    Point2D p(3.0, 4.0);
    Color3  c(255, 128, 0);

    p.print();
    p.printTwice();

    c.print();

    auto p2 = p.clone();
    cout << "  Cloned point: (" << p2.x() << ", " << p2.y() << ")\n";

    cout << "  [No vtable overhead — all resolved at compile time]\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 6 (GOOGLE LEVEL): Visitor Pattern (Double Dispatch)
// ─────────────────────────────────────────────
/*
   Visitor Pattern: add operations to a class hierarchy without modifying it.
   DOUBLE DISPATCH: call depends on BOTH visitor type AND element type.
   
   Used in: compilers (AST visitors), document processors, game engines.
*/
struct Circle2;
struct Rect2;
struct Tri2;

// Visitor interface
struct ShapeVisitor {
    virtual void visit(Circle2& c) = 0;
    virtual void visit(Rect2&   r) = 0;
    virtual void visit(Tri2&    t) = 0;
    virtual ~ShapeVisitor() = default;
};

// Element base
struct Visitable {
    virtual void accept(ShapeVisitor& v) = 0;
    virtual ~Visitable() = default;
};

struct Circle2 : Visitable {
    double radius;
    Circle2(double r) : radius(r) {}
    void accept(ShapeVisitor& v) override { v.visit(*this); }
};
struct Rect2 : Visitable {
    double w, h;
    Rect2(double w, double h) : w(w), h(h) {}
    void accept(ShapeVisitor& v) override { v.visit(*this); }
};
struct Tri2 : Visitable {
    double base, height;
    Tri2(double b, double h) : base(b), height(h) {}
    void accept(ShapeVisitor& v) override { v.visit(*this); }
};

// Concrete visitor 1: compute area
struct AreaVisitor : ShapeVisitor {
    double totalArea = 0;
    void visit(Circle2& c) override { totalArea += M_PI * c.radius * c.radius; }
    void visit(Rect2&   r) override { totalArea += r.w * r.h; }
    void visit(Tri2&    t) override { totalArea += 0.5 * t.base * t.height; }
};

// Concrete visitor 2: describe shape
struct DescribeVisitor : ShapeVisitor {
    void visit(Circle2& c) override { cout << "  Circle(r=" << c.radius << ")\n"; }
    void visit(Rect2&   r) override { cout << "  Rect(" << r.w << "×" << r.h << ")\n"; }
    void visit(Tri2&    t) override { cout << "  Triangle(b=" << t.base << " h=" << t.height << ")\n"; }
};

void program6_visitor() {
    cout << "\n=== Visitor Pattern (Double Dispatch) ===\n";

    vector<unique_ptr<Visitable>> shapes;
    shapes.push_back(make_unique<Circle2>(5.0));
    shapes.push_back(make_unique<Rect2>(4.0, 6.0));
    shapes.push_back(make_unique<Tri2>(8.0, 3.0));

    DescribeVisitor dv;
    AreaVisitor     av;

    for (auto& s : shapes) {
        s->accept(dv);
        s->accept(av);
    }
    cout << "  Total area: " << av.totalArea << "\n";
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: What is a vtable and how does virtual dispatch work?
      → Each polymorphic class has a vtable (array of function pointers).
        Each object has a hidden vptr pointing to its class's vtable.
        Virtual call: load vptr → index into vtable → call function.
        Cost: one extra pointer dereference + potential cache miss.

  Q2: What is a pure virtual function? What is an abstract class?
      → Pure virtual: virtual void f() = 0; — no default implementation.
        Abstract class: has at least one pure virtual. Cannot be instantiated.
        Forces derived classes to implement the interface.

  Q3: Why must you declare destructors virtual in base classes?
      → delete base_ptr; with non-virtual dtor: calls ONLY base dtor.
        Derived members leak. With virtual dtor: calls correct chain.
        RULE: If class has virtual functions → virtual destructor.

  Q4: What is object slicing?
      → Assigning derived to base object copies only the base part.
        Derived data lost silently. Never pass/store polymorphic objects by value.
        Always use pointer or reference for runtime polymorphism.

  Q5: What is the difference between override and overloading?
      → Override: same signature, derived class replaces virtual in base (runtime).
        Overloading: same name, different params, resolved at compile time.

  Q6: What is CRTP and when would you use it?
      → Curiously Recurring Template Pattern. Enables static polymorphism.
        Derived inherits Base<Derived> → base can call derived methods at compile time.
        Use when: need polymorphic behavior for HOT paths (no vtable overhead).
        Examples: Eigen, LLVM, Abseil.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=========================================\n";
    cout << "  TOPIC 15: OOP — POLYMORPHISM           \n";
    cout << "=========================================\n";

    program1_virtual_functions();
    program2_object_slicing();
    program3_override_final();
    program4_interfaces();
    program5_crtp();
    program6_visitor();

    return 0;
}
