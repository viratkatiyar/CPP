/*
===============================================================================
  TOPIC 12 FILE 2: FRIEND KEYWORD, VIRTUAL DESTRUCTOR, PRIVATE CONSTRUCTOR
  12_OOP_Classes_Objects/friend_virtual_advanced.cpp
===============================================================================

  COVERS:
  - friend function: purpose, syntax, when to use, abuse cases
  - friend class: full access to private members
  - Why private constructor? Singleton, Factory, non-copyable
  - virtual destructor: what happens WITHOUT it (UB/leak)
  - virtual constructor idiom (clone pattern)
  - Pure virtual destructor (abstract class)
  - Why no "virtual constructor" in C++ and the workaround
  - Constructor delegation (C++11)
  - Explicit keyword: preventing implicit conversions

===============================================================================
*/

#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <cassert>
using namespace std;

// ─────────────────────────────────────────────
//  1. friend Function and friend Class
// ─────────────────────────────────────────────
/*
  THEORY:
  friend BREAKS encapsulation intentionally — for legitimate reasons.
  
  WHY:
  • Operator overloading: operator<< needs access to private data,
    but is NOT a member (must be non-member for symmetric syntax)
  • Two tightly-coupled classes that share implementation
  • Testing: allow test class to access internals

  RULES:
  • friend is NOT inherited (subclass of friend ≠ friend)
  • friend is NOT transitive (friend of friend ≠ friend)
  • friend declaration in the class is the GRANT (not request)
  • Use sparingly: prefer getter/setter or refactoring

  ABUSE SIGN: If you're making everything friend → rethink design
*/

class Matrix {
public:
    Matrix(int rows, int cols) : rows_(rows), cols_(cols), data_(rows * cols, 0) {}

    void set(int r, int c, double v) { data_[r * cols_ + c] = v; }
    double get(int r, int c) const   { return data_[r * cols_ + c]; }

    // 1. friend FUNCTION (non-member, but full private access)
    friend Matrix add(const Matrix& a, const Matrix& b);

    // 2. friend CLASS
    friend class MatrixView;

    // 3. friend + operator overload (most common use)
    friend ostream& operator<<(ostream& os, const Matrix& m);

    int rows() const { return rows_; }
    int cols() const { return cols_; }

private:
    int rows_, cols_;
    vector<double> data_;    // private — only accessible to friends
};

// Friend function: can access private data_ directly
Matrix add(const Matrix& a, const Matrix& b) {
    assert(a.rows_ == b.rows_ && a.cols_ == b.cols_);
    Matrix result(a.rows_, a.cols_);
    for (size_t i = 0; i < a.data_.size(); i++)
        result.data_[i] = a.data_[i] + b.data_[i];  // direct private access
    return result;
}

// Friend operator<< (non-member, has private access)
ostream& operator<<(ostream& os, const Matrix& m) {
    for (int r = 0; r < m.rows_; r++) {
        os << "  [";
        for (int c = 0; c < m.cols_; c++) {
            os << m.data_[r * m.cols_ + c];  // direct private access
            if (c < m.cols_ - 1) os << ", ";
        }
        os << "]\n";
    }
    return os;
}

// Friend class: MatrixView has full Matrix access
class MatrixView {
public:
    MatrixView(const Matrix& m, int row) : m_(m), row_(row) {}

    void print() const {
        cout << "  Row " << row_ << ": ";
        for (int c = 0; c < m_.cols_; c++)
            cout << m_.data_[row_ * m_.cols_ + c] << " ";  // friend access
        cout << "\n";
    }

private:
    const Matrix& m_;
    int row_;
};

void program1_friend() {
    cout << "=== friend Function & Class ===\n";

    Matrix a(2, 3), b(2, 3);
    a.set(0,0,1); a.set(0,1,2); a.set(0,2,3);
    a.set(1,0,4); a.set(1,1,5); a.set(1,2,6);
    b.set(0,0,7); b.set(0,1,8); b.set(0,2,9);
    b.set(1,0,1); b.set(1,1,2); b.set(1,2,3);

    cout << "  Matrix a:\n" << a;  // uses friend operator<<
    cout << "  Matrix b:\n" << b;

    Matrix c = add(a, b);  // friend function
    cout << "  a + b:\n" << c;

    MatrixView view(a, 1);  // friend class accessing row 1 internals
    cout << "  MatrixView row 1: "; view.print();

    // friend is NOT inherited:
    cout << "  [friend NOT inherited, NOT transitive — by design]\n";
}

// ─────────────────────────────────────────────
//  2. Private Constructor — Patterns
// ─────────────────────────────────────────────
/*
  THEORY:
  If the constructor is private:
  ✗ Cannot construct object normally: MyClass obj;  // ERROR
  ✓ Forces use of a controlled creation mechanism

  USE CASES:
  1. Singleton: only ONE instance allowed
  2. Factory method: control construction, return derived types
  3. Non-copyable utility: prevent accidental copies
  4. Named constructor idiom: make construction intent explicit

  WHAT HAPPENS IF YOU DON'T DEFINE ANY CONSTRUCTOR?
  → Compiler generates: default ctor, copy ctor, copy assign, dtor.
    If you declare ANY constructor (even private), compiler WON'T
    generate the default constructor. You must define it if needed.
*/

// Pattern 1: Singleton with private constructor
class Database {
public:
    // Delete copy/move to enforce single instance
    Database(const Database&)            = delete;
    Database& operator=(const Database&) = delete;

    static Database& getInstance() {
        static Database instance("prod_db");   // Meyer's Singleton (C++11 thread-safe)
        return instance;
    }

    void query(const string& sql) const {
        cout << "  [" << name_ << "] Executing: " << sql << "\n";
    }

    const string& name() const { return name_; }

private:
    explicit Database(const string& name) : name_(name) {
        cout << "  [Database] Constructing: " << name_ << "\n";
    }
    string name_;
};

// Pattern 2: Factory method with private constructor
class Shape {
public:
    enum class Type { Circle, Square, Triangle };

    // Factory: returns correct subtype, private ctor prevents direct construction
    static unique_ptr<Shape> create(Type t, double size);

    virtual double area() const = 0;
    virtual string name() const = 0;
    virtual ~Shape() = default;

protected:
    Shape() = default;  // protected: derived classes can call
};

class Circle2 : public Shape {
    double r_;
    Circle2(double r) : r_(r) {}
    friend class Shape;  // Shape factory can construct
public:
    double area() const override { return 3.14159 * r_ * r_; }
    string name() const override { return "Circle(r=" + to_string(r_) + ")"; }
};

class Square : public Shape {
    double s_;
    Square(double s) : s_(s) {}
    friend class Shape;
public:
    double area() const override { return s_ * s_; }
    string name() const override { return "Square(s=" + to_string(s_) + ")"; }
};

unique_ptr<Shape> Shape::create(Type t, double size) {
    switch (t) {
        case Type::Circle:   return unique_ptr<Circle2>(new Circle2(size));
        case Type::Square:   return unique_ptr<Square>(new Square(size));
        default: throw invalid_argument("Unknown shape");
    }
}

// Pattern 3: Named constructor
class Temperature {
public:
    static Temperature fromCelsius   (double c) { return Temperature(c); }
    static Temperature fromFahrenheit(double f) { return Temperature((f-32)*5/9); }
    static Temperature fromKelvin    (double k) { return Temperature(k-273.15); }

    double celsius() const { return c_; }

private:
    explicit Temperature(double c) : c_(c) {}  // private
    double c_;
};

void program2_private_constructor() {
    cout << "\n=== Private Constructor Patterns ===\n";

    // Singleton
    Database& db1 = Database::getInstance();
    Database& db2 = Database::getInstance();
    db1.query("SELECT * FROM users");
    cout << "  db1 == db2? " << boolalpha << (&db1 == &db2) << " (same object)\n";
    // Database db3("test");  // ERROR: private constructor

    // Factory
    cout << "\n  Factory pattern:\n";
    auto c = Shape::create(Shape::Type::Circle, 5.0);
    auto s = Shape::create(Shape::Type::Square, 4.0);
    cout << "  " << c->name() << " area=" << c->area() << "\n";
    cout << "  " << s->name() << " area=" << s->area() << "\n";

    // Named constructor
    cout << "\n  Named constructors:\n";
    auto t1 = Temperature::fromCelsius(100.0);
    auto t2 = Temperature::fromFahrenheit(212.0);
    auto t3 = Temperature::fromKelvin(373.15);
    cout << "  fromCelsius(100) = "    << t1.celsius() << "°C\n";
    cout << "  fromFahrenheit(212) = " << t2.celsius() << "°C\n";
    cout << "  fromKelvin(373.15) = "  << t3.celsius() << "°C\n";
}

// ─────────────────────────────────────────────
//  3. Virtual Destructor — Why Essential
// ─────────────────────────────────────────────
/*
  THEORY:
  If a class has at least one virtual function, its destructor MUST be virtual.

  WITHOUT virtual destructor:
    Base* ptr = new Derived();
    delete ptr;   // calls Base::~Base() ONLY — Derived destructor NOT called!
    → Resource leak / UB!

  WITH virtual destructor:
    delete ptr;   // calls Derived::~Derived(), then Base::~Base() — CORRECT

  RULE OF THUMB (C++ Core Guidelines C.35):
  "A base class destructor should be either public and virtual, OR
   protected and non-virtual."

  PUBLIC + VIRTUAL:    Anyone can delete via base ptr — destructor runs correctly.
  PROTECTED + NON-VIRTUAL: Only derived class can delete itself — prevents
                            accidental base deletion (e.g., in framework code).

  PURE VIRTUAL DESTRUCTOR:
    virtual ~Base() = 0;   // makes class abstract
    BUT: must still PROVIDE a definition! (pure virtual dtor is special case)
    Any class inheriting Base must override it (or define its own dtor).

  VIRTUAL CONSTRUCTOR → DOES NOT EXIST in C++:
    Constructors cannot be virtual because:
    - Virtual dispatch requires a vptr (set up BY the constructor)
    - At construction time, the object isn't fully formed yet
    - The correct type is known at compile-time when constructing

  VIRTUAL CONSTRUCTOR IDIOM (clone pattern):
    class Base { virtual Base* clone() const = 0; };
    class Derived : public Base { Base* clone() const override { return new Derived(*this); } };
*/

// WITHOUT virtual destructor — demonstrates the bug
class LeakyBase {
public:
    LeakyBase()  { cout << "  LeakyBase ctor\n"; }
    ~LeakyBase() { cout << "  LeakyBase dtor\n"; }  // NOT virtual — BAD!
};

class LeakyDerived : public LeakyBase {
public:
    LeakyDerived()  {
        data_ = new int[1000];
        cout << "  LeakyDerived ctor (allocated 4000 bytes)\n";
    }
    ~LeakyDerived() {
        delete[] data_;
        cout << "  LeakyDerived dtor (freed memory)\n";  // NEVER called with non-virtual!
    }
private:
    int* data_;
};

// WITH virtual destructor — correct
class SafeBase {
public:
    SafeBase()           { cout << "  SafeBase ctor\n"; }
    virtual ~SafeBase()  { cout << "  SafeBase dtor (virtual)\n"; }
    virtual string type() const { return "SafeBase"; }
};

class SafeDerived : public SafeBase {
public:
    SafeDerived() {
        data_ = new int[1000];
        cout << "  SafeDerived ctor (allocated 4000 bytes)\n";
    }
    ~SafeDerived() override {
        delete[] data_;
        cout << "  SafeDerived dtor (freed memory)\n";  // Called correctly!
    }
    string type() const override { return "SafeDerived"; }
private:
    int* data_;
};

// Virtual Constructor Idiom: clone()
class Animal {
public:
    virtual ~Animal() = default;
    virtual Animal* clone() const = 0;    // "virtual constructor"
    virtual string speak() const = 0;
    virtual string name() const = 0;
};

class Dog : public Animal {
public:
    Dog* clone() const override { return new Dog(*this); }  // covariant return
    string speak() const override { return "Woof!"; }
    string name()  const override { return "Dog"; }
};

class Cat : public Animal {
public:
    Cat* clone() const override { return new Cat(*this); }
    string speak() const override { return "Meow!"; }
    string name()  const override { return "Cat"; }
};

// Function that polymorphically clones & adds to collection
void addClone(vector<unique_ptr<Animal>>& zoo, const Animal& a) {
    zoo.push_back(unique_ptr<Animal>(a.clone()));
}

// Pure virtual destructor
class AbstractWidget {
public:
    virtual ~AbstractWidget() = 0;  // pure virtual dtor — class is abstract
    virtual void draw() const = 0;
};
AbstractWidget::~AbstractWidget() {}  // MUST provide definition!

void program3_virtual_dtor() {
    cout << "\n=== Virtual Destructor: Bug vs Correct ===\n";

    // BUG: Non-virtual destructor
    cout << "\n  WITHOUT virtual destructor (MEMORY LEAK!):\n";
    {
        LeakyBase* ptr = new LeakyDerived();
        delete ptr;  // ONLY calls LeakyBase::~LeakyBase() — LeakyDerived's dtor SKIPPED!
        cout << "  [Note: LeakyDerived dtor NOT called — 4000 bytes leaked!]\n";
    }

    // CORRECT: Virtual destructor
    cout << "\n  WITH virtual destructor (CORRECT):\n";
    {
        SafeBase* ptr = new SafeDerived();
        delete ptr;  // Calls SafeDerived::~SafeDerived() then SafeBase::~SafeBase()
        cout << "  [SafeDerived dtor called correctly — no leak]\n";
    }

    // Virtual Constructor Idiom (clone)
    cout << "\n  Virtual Constructor Idiom (clone):\n";
    vector<unique_ptr<Animal>> zoo;
    Dog dog; Cat cat;
    addClone(zoo, dog);
    addClone(zoo, cat);
    addClone(zoo, dog);

    for (auto& a : zoo)
        cout << "  " << a->name() << " says: " << a->speak() << "\n";

    cout << "\n  Key rules:\n";
    cout << "  - Has virtual fn?     → destructor MUST be virtual\n";
    cout << "  - virtual constructor → IMPOSSIBLE (use clone/factory)\n";
    cout << "  - pure virtual dtor   → abstract class, must define it\n";
    cout << "  - protected non-virtual dtor → for framework base classes\n";
}

// ─────────────────────────────────────────────
//  4. explicit keyword — Prevent Implicit Conversions
// ─────────────────────────────────────────────
/*
  THEORY:
  Without 'explicit', a single-argument constructor creates an IMPLICIT
  conversion from that argument type to the class type.

  This causes SURPRISE BUGS:
  • Passing wrong types silently compiles
  • Overloaded functions resolve unexpectedly
  
  'explicit' prevents implicit conversion — forces explicit construction.
  Apply to: ALL single-arg constructors unless you intentionally want
  implicit conversion (rare: std::string from const char* is intentional).

  Also applies to explicit conversion operators (C++11).
*/

class Meters {
public:
    explicit Meters(double v) : val_(v) {}  // MUST be explicit!
    double val() const { return val_; }
private:
    double val_;
};

class Feet {
public:
    explicit Feet(double v) : val_(v) {}
    double val() const { return val_; }
    explicit operator double() const { return val_; }  // explicit conversion op
private:
    double val_;
};

void takeMeters(Meters m) {
    cout << "  Meters: " << m.val() << "\n";
}

void program4_explicit() {
    cout << "\n=== explicit Keyword ===\n";

    Meters m(100.0);
    takeMeters(m);           // OK: explicit construction
    takeMeters(Meters(50));  // OK: explicit cast

    // WITHOUT explicit: takeMeters(100.0) compiles — silently wrong!
    // WITH explicit:    takeMeters(100.0) → ERROR (good!)
    // takeMeters(100.0); // ERROR: would compile without 'explicit', bug!

    Feet ft(50.0);
    // double d = ft;             // ERROR: explicit conversion operator
    double d = (double)ft;        // OK: explicit cast
    double d2 = static_cast<double>(ft); // OK: static_cast explicit
    cout << "  Feet(50) as double = " << d << "\n";
    cout << "  [explicit prevents silent unit mix-ups]\n";

    // std::string: intentionally NOT explicit for char*
    string s = "hello";  // implicit: const char* → string (intended)
    const char* c = s.c_str();
    cout << "  string implicit from char*: \"" << c << "\" (intentional)\n";
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: What access level can a friend function have?
      → friends are NOT members, so they don't have "access levels."
        friend declaration grants full private+protected access to the
        named function/class. The declaration appears in the class that
        GRANTS access.

  Q2: What is the difference between public virtual and protected non-virtual dtors?
      → public virtual: anyone can delete via base ptr, virtual dispatch
        ensures correct destructor chain.
        protected non-virtual: only derived classes can call the destructor
        (subclasses deleting themselves). Prevents accidental slicing-delete.

  Q3: Why can't constructors be virtual?
      → Virtual dispatch uses vptr. The vptr is SET UP by the constructor.
        So at the time the constructor runs, the vptr isn't ready for the
        most-derived type. Solution: use the clone() pattern (virtual
        member function that copies/creates the right derived type).

  Q4: If I have a class with NO virtual functions and a subclass, do I need virtual dtor?
      → If you NEVER delete derived objects through base pointers: technically no.
        In practice: if the class is meant to be inherited, ALWAYS make the
        destructor virtual or protected. It's a contract to future users.

  Q5: What does pure virtual destructor do?
      → Makes the class abstract (cannot instantiate directly).
        But you MUST still provide a definition (body) for the destructor
        because destructors chain — derived classes call the base destructor.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=====================================================\n";
    cout << "  TOPIC 12 FILE 2: friend, virtual dtor, private ctor\n";
    cout << "  friend function/class, Singleton/Factory,          \n";
    cout << "  virtual dtor bug, clone idiom, explicit keyword    \n";
    cout << "=====================================================\n\n";

    program1_friend();
    program2_private_constructor();
    program3_virtual_dtor();
    program4_explicit();

    return 0;
}
