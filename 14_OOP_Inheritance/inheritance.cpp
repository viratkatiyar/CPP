/*
===============================================================================
  TOPIC 14: OOP — INHERITANCE IN C++
  Folder: 14_OOP_Inheritance/
===============================================================================

  THEORY:
  ─────────────────────────────────────────────────────────────────
  Inheritance lets a DERIVED class acquire members of a BASE class.
  Models "IS-A" relationships.  (A Dog IS-A Animal)

  SYNTAX:
  class Derived : [access] Base { ... };

  INHERITANCE TYPES (by access specifier):
  ┌──────────────────┬─────────┬─────────────┬────────────────────┐
  │ Base member      │ public  │ protected   │ private            │
  │ access           │ inherit │ inherit     │ inherit            │
  ├──────────────────┼─────────┼─────────────┼────────────────────┤
  │ public           │ public  │ protected   │ private (hidden)   │
  │ protected        │ protected│protected   │ private (hidden)   │
  │ private          │ no (hidden) | no      │ no                 │
  └──────────────────┴─────────┴─────────────┴────────────────────┘
  Most common: public inheritance (IS-A). Use private for "HAS-A".

  TYPES OF INHERITANCE:
  ┌──────────────────────┬──────────────────────────────────────┐
  │ Type                 │ Example                              │
  ├──────────────────────┼──────────────────────────────────────┤
  │ Single               │ Dog : Animal                         │
  │ Multilevel           │ GoldenRetriever : Dog : Animal       │
  │ Multiple             │ Duck : Animal, Swimmable, Flyable    │
  │ Hierarchical         │ Dog:Animal, Cat:Animal               │
  │ Hybrid               │ combines multiple + hierarchical     │
  └──────────────────────┴──────────────────────────────────────┘

  CONSTRUCTOR / DESTRUCTOR ORDER:
  Construction: Base first → Derived
  Destruction:  Derived first → Base (REVERSE!)
  Base constructor called via member initializer list.

  VIRTUAL BASE CLASSES (Diamond Problem):
  class A {}; class B: virtual A {}; class C: virtual A {};
  class D: B, C {};  // A included only once via virtual
  Without virtual: ambiguity / duplicate copies of A.

  PROTECTED MEMBERS:
  Accessible in derived classes but not externally.
  Use for "implementation for derived classes, not for clients."

  IS-A vs HAS-A:
  IS-A (public inheritance): class Dog : Animal  — Dog is a Animal
  HAS-A (composition):       class Car { Engine e; }  — Car has an Engine
  
  RULE: Prefer COMPOSITION over inheritance (Effective C++ Item 38).
  Use inheritance only for true IS-A relationships.

  VIRTUAL KEYWORD (Preview — deep dive in Polymorphism topic):
  virtual function: derived class can override
  virtual destructor: REQUIRED when deleting via base pointer!
  If you have virtual functions, make your destructor virtual.

===============================================================================
*/

#include <iostream>
#include <string>
#include <vector>
#include <memory>
using namespace std;

// ─────────────────────────────────────────────
//  PROGRAM 1 (BASIC): Single Inheritance
// ─────────────────────────────────────────────
class Animal {
public:
    Animal(const string& name, int age)
        : name_(name), age_(age) {
        cout << "  Animal(\"" << name_ << "\") created\n";
    }
    virtual ~Animal() {
        cout << "  Animal(\"" << name_ << "\") destroyed\n";
    }

    // Getters
    string name() const { return name_; }
    int    age()  const { return age_;  }

    // Virtual: intended to be overridden
    virtual string speak() const { return "(silence)"; }
    virtual string type()  const { return "Animal"; }

    void introduce() const {
        cout << "  I am " << name_ << ", a " << age_
             << "-year-old " << type() << ". I say: " << speak() << "\n";
    }

protected:
    string name_;
    int    age_;
};

class Dog : public Animal {
public:
    Dog(const string& name, int age, const string& breed)
        : Animal(name, age), breed_(breed) {
        cout << "  Dog(\"" << name_ << "\", breed=" << breed_ << ") created\n";
    }
    ~Dog() override {
        cout << "  Dog(\"" << name_ << "\") destroyed\n";
    }

    string speak() const override { return "Woof!"; }
    string type()  const override { return "Dog (" + breed_ + ")"; }

    void fetch(const string& item) const {
        cout << "  " << name_ << " fetches the " << item << "!\n";
    }

private:
    string breed_;
};

class Cat : public Animal {
public:
    Cat(const string& name, int age, bool indoor)
        : Animal(name, age), indoor_(indoor) {}

    string speak() const override { return "Meow~"; }
    string type()  const override {
        return string("Cat (") + (indoor_ ? "indoor" : "outdoor") + ")";
    }
    void purr() const { cout << "  " << name_ << " purrs...\n"; }

private:
    bool indoor_;
};

void program1_single_inheritance() {
    cout << "=== Single Inheritance ===\n";
    {
        Dog dog("Rex", 3, "Labrador");
        Cat cat("Whiskers", 5, true);

        dog.introduce();
        cat.introduce();
        dog.fetch("ball");
        cat.purr();

        // Base class interface works
        Animal* animals[] = {&dog, &cat};
        for (auto* a : animals) {
            cout << "  " << a->name() << " says: " << a->speak() << "\n";
        }
    }   // destructors called (derived first, then base)
}

// ─────────────────────────────────────────────
//  PROGRAM 2 (BASIC): Constructor Order & Base Init
// ─────────────────────────────────────────────
class Vehicle {
public:
    explicit Vehicle(const string& make, int year)
        : make_(make), year_(year) {
        cout << "  Vehicle::ctor (" << make_ << " " << year_ << ")\n";
    }
    virtual ~Vehicle() {
        cout << "  Vehicle::dtor (" << make_ << ")\n";
    }
    string make() const { return make_; }
    int    year() const { return year_; }

protected:
    string make_;
    int    year_;
};

class Car : public Vehicle {
public:
    Car(const string& make, int year, int doors)
        : Vehicle(make, year), doors_(doors) {  // call base constructor!
        cout << "  Car::ctor (" << doors_ << " doors)\n";
    }
    ~Car() override {
        cout << "  Car::dtor\n";
    }
    int doors() const { return doors_; }

protected:
    int doors_;
};

class ElectricCar : public Car {
public:
    ElectricCar(const string& make, int year, int doors, int range_km)
        : Car(make, year, doors), range_km_(range_km) {  // call parent (Car)
        cout << "  ElectricCar::ctor (range=" << range_km_ << "km)\n";
    }
    ~ElectricCar() override {
        cout << "  ElectricCar::dtor\n";
    }
    void info() const {
        cout << "  " << year_ << " " << make_ << " (" << doors_
             << "d), range=" << range_km_ << "km\n";
    }

private:
    int range_km_;
};

void program2_constructor_order() {
    cout << "\n=== Constructor / Destructor Order (Multilevel) ===\n";
    cout << "Creating ElectricCar:\n";
    {
        ElectricCar tesla("Tesla Model 3", 2024, 4, 500);
        tesla.info();
        cout << "--- Leaving scope → destructors run in REVERSE ---\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 3 (MEDIUM): Multiple Inheritance & Mixins
// ─────────────────────────────────────────────
/*
   Multiple inheritance: derive from more than one base.
   C++ allows it; Java/Python don't (they use interfaces).
   
   USE CAREFULLY: can create the diamond problem.
   
   Mixin: pure-interface class added to add specific behavior.
   (No data, just methods — interface-like).
*/

// Mixin 1: Serializable interface
class Serializable {
public:
    virtual string serialize()   const = 0;
    virtual void   deserialize(const string&) = 0;
    virtual ~Serializable() = default;
};

// Mixin 2: Loggable interface
class Loggable {
public:
    virtual string logEntry() const = 0;
    virtual ~Loggable() = default;

    void log() const {
        cout << "  [LOG] " << logEntry() << "\n";
    }
};

// Mixin 3: Comparable interface
template<typename T>
class Comparable {
public:
    virtual bool operator<(const T& other)  const = 0;
    bool operator>(const T& other)          const { return other < static_cast<const T&>(*this); }
    bool operator==(const T& other)         const {
        const T& self = static_cast<const T&>(*this);
        return !(self < other) && !(other < self);
    }
    virtual ~Comparable() = default;
};

// Concrete class inheriting multiple mixins
class Employee : public Serializable,
                 public Loggable,
                 public Comparable<Employee> {
public:
    Employee(const string& name, int id, double salary)
        : name_(name), id_(id), salary_(salary) {}

    // Serializable
    string serialize() const override {
        return "id=" + to_string(id_) + ",name=" + name_ +
               ",salary=" + to_string(static_cast<int>(salary_));
    }
    void deserialize(const string& data) override {
        cout << "  Deserializing: " << data << " (simulated)\n";
    }

    // Loggable
    string logEntry() const override {
        return "Employee{id=" + to_string(id_) + ",name=" + name_ + "}";
    }

    // Comparable (by salary)
    bool operator<(const Employee& other) const override {
        return salary_ < other.salary_;
    }

    void print() const {
        cout << "  Employee{id=" << id_ << ", name=" << name_
             << ", salary=$" << salary_ << "}\n";
    }

private:
    string name_;
    int    id_;
    double salary_;
};

void program3_multiple_inheritance() {
    cout << "\n=== Multiple Inheritance / Mixins ===\n";

    Employee e1("Alice", 101, 120000);
    Employee e2("Bob",   102,  85000);
    Employee e3("Carol", 103, 150000);

    e1.print();
    e2.print();
    e3.print();

    e1.log();
    e2.log();

    cout << "Alice serialized: " << e1.serialize() << "\n";
    e3.deserialize(e1.serialize());

    cout << "Alice > Bob?  " << boolalpha << (e1 > e2) << "\n";
    cout << "Bob == Bob?   " << (e2 == e2) << "\n";
    cout << "Carol > Alice?" << (e3 > e1)  << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 4 (HARD): Diamond Problem & virtual base
// ─────────────────────────────────────────────
/*
   Diamond inheritance:
        Base
       /    \
    Left    Right
       \    /
        Joint
   
   Without virtual: Joint has TWO copies of Base — ambiguous!
   With virtual inheritance: Joint has exactly ONE Base.
*/
class Device {
public:
    Device(const string& name) : name_(name) {
        cout << "  Device::ctor [" << name_ << "]\n";
    }
    virtual ~Device() { cout << "  Device::dtor [" << name_ << "]\n"; }
    string deviceName() const { return name_; }

protected:
    string name_;
};

class Printer : virtual public Device {   // virtual inheritance
public:
    Printer(const string& name) : Device(name) {
        cout << "  Printer::ctor\n";
    }
    void print(const string& doc) const {
        cout << "  [" << deviceName() << "] Printing: " << doc << "\n";
    }
};

class Scanner : virtual public Device {   // virtual inheritance
public:
    Scanner(const string& name) : Device(name) {
        cout << "  Scanner::ctor\n";
    }
    string scan() const {
        cout << "  [" << deviceName() << "] Scanning...\n";
        return "scanned_document.pdf";
    }
};

class AllInOne : public Printer, public Scanner {  // diamond resolved!
public:
    AllInOne(const string& name)
        : Device(name),   // MUST explicitly call virtual base ctor!
          Printer(name), Scanner(name) {
        cout << "  AllInOne::ctor\n";
    }
    ~AllInOne() override { cout << "  AllInOne::dtor\n"; }

    void copyDoc(const string& src) {
        auto scanned = scan();
        print(scanned);
    }
};

void program4_diamond() {
    cout << "\n=== Diamond Problem (Virtual Inheritance) ===\n";
    {
        AllInOne mfc("HP OfficeJet");
        mfc.print("Report.pdf");
        auto doc = mfc.scan();
        cout << "  Scanned: " << doc << "\n";
        mfc.copyDoc("contract.pdf");
        cout << "  Device name (one copy): " << mfc.deviceName() << "\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 5 (GOOGLE LEVEL): Composition over Inheritance
// ─────────────────────────────────────────────
/*
   PREFER COMPOSITION: "has-a" over "is-a" where possible.
   Inheritance creates tight coupling.
   
   Example: Logger functionality.
   BAD:  class Service : Logger { ... }  — Service IS NOT a Logger
   GOOD: class Service { Logger logger_; ... }  — Service HAS a Logger
*/
class Logger {
public:
    enum Level { DEBUG, INFO, WARNING, ERROR };
    explicit Logger(const string& tag) : tag_(tag) {}

    void debug  (const string& msg) const { log(DEBUG,   msg); }
    void info   (const string& msg) const { log(INFO,    msg); }
    void warning(const string& msg) const { log(WARNING, msg); }
    void error  (const string& msg) const { log(ERROR,   msg); }

private:
    void log(Level level, const string& msg) const {
        static const char* labels[] = {"DEBUG","INFO","WARNING","ERROR"};
        cout << "  [" << labels[level] << "] [" << tag_ << "] " << msg << "\n";
    }
    string tag_;
};

class UserService {
public:
    UserService() : log_("UserService") {}

    bool addUser(const string& username) {
        if (username.empty()) {
            log_.error("addUser: empty username rejected");
            return false;
        }
        users_.push_back(username);
        log_.info("addUser: '" + username + "' added (total=" + to_string(users_.size()) + ")");
        return true;
    }

    bool removeUser(const string& username) {
        auto it = find(users_.begin(), users_.end(), username);
        if (it == users_.end()) {
            log_.warning("removeUser: '" + username + "' not found");
            return false;
        }
        users_.erase(it);
        log_.info("removeUser: '" + username + "' removed");
        return true;
    }

    void listUsers() const {
        log_.debug("listUsers: listing " + to_string(users_.size()) + " users");
        for (auto& u : users_) cout << "    - " << u << "\n";
    }

private:
    Logger          log_;     // COMPOSITION: service HAS a logger
    vector<string>  users_;
};

void program5_composition() {
    cout << "\n=== Composition over Inheritance: Logger ===\n";

    UserService svc;
    svc.addUser("alice");
    svc.addUser("bob");
    svc.addUser("carol");
    svc.addUser("");   // invalid
    svc.listUsers();
    svc.removeUser("bob");
    svc.removeUser("dave");  // not found
    svc.listUsers();
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: What is the constructor/destructor call order in inheritance?
      → Construction: base first, then derived.
        Destruction: derived first, then base. REVERSE of construction.

  Q2: Why must base class destructors be virtual?
      → Without virtual, deleting via a base pointer only calls base dtor!
        With virtual: correct derived destructor is called first.
        RULE: If class has virtual functions, make destructor virtual.

  Q3: What is the diamond problem? How is it solved?
      → Two paths to the same base class → ambiguous copies.
        Solved with virtual inheritance: virtual public Base.
        Diamond-derived class MUST explicitly call virtual base ctor.

  Q4: What is the difference between public, protected, private inheritance?
      → Public: IS-A (most common). Protected: hide from outside.
        Private: HAS-A via inheritance (unusual, prefer composition).

  Q5: When should you prefer composition over inheritance?
      → When relationship is "HAS-A" not "IS-A".
        Composition: less coupling, easier to test (mock dependencies),
        more flexible (swap implementations). Keyword: "composition first."
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=========================================\n";
    cout << "  TOPIC 14: OOP — INHERITANCE            \n";
    cout << "=========================================\n";

    program1_single_inheritance();
    program2_constructor_order();
    program3_multiple_inheritance();
    program4_diamond();
    program5_composition();

    return 0;
}
