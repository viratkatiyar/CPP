/*
===============================================================================
  TOPIC 12: OOP — CLASSES & OBJECTS IN C++
  Folder: 12_OOP_Classes_Objects/
===============================================================================

  THEORY:
  ─────────────────────────────────────────────────────────────────
  Object-Oriented Programming (OOP) models real-world entities as
  objects that combine data (attributes) and behavior (methods).

  THE FOUR PILLARS OF OOP:
  1. Encapsulation  — hide internal state; expose clean interface
  2. Abstraction    — expose only essentials, hide complexity
  3. Inheritance    — derive new classes from existing ones
  4. Polymorphism   — same interface, different behavior

  CLASS vs STRUCT in C++:
  ┌────────────────────────┬────────────────┬──────────────────┐
  │ Feature                │ class          │ struct           │
  ├────────────────────────┼────────────────┼──────────────────┤
  │ Default access         │ private        │ public           │
  │ Default inheritance    │ private        │ public           │
  │ Common use             │ Complex types  │ Plain data (POD) │
  └────────────────────────┴────────────────┴──────────────────┘
  Note: class and struct are otherwise identical in C++.

  CONSTRUCTORS:
  - Called automatically when object is created
  - Same name as class, no return type
  - Can be overloaded
  - Types: default, parameterized, copy, move
  - Initializer list: preferred over assignment in body

  CONSTRUCTORS — INITIALIZER LIST:
  MyClass(int x) : x_(x), y_(0) {}
  Better than:
  MyClass(int x) { x_ = x; y_ = 0; }     // members default-init then assigned
  
  Reasons to prefer initializer list:
  1. Members initialized directly (no default-init then assign)
  2. Order of initialization follows declaration order in class
  3. REQUIRED for: const members, references, base class constructors

  DESTRUCTOR:
  - Called automatically when object goes out of scope
  - Same name prefixed with ~, no return, no parameters
  - virtual in base classes if derived classes override it!

  ACCESS SPECIFIERS:
  public:    accessible everywhere
  private:   accessible only within same class
  protected: accessible within class and derived classes

  SPECIAL MEMBER FUNCTIONS (Rule of 5 in modern C++):
  1. Default constructor   T()
  2. Copy constructor      T(const T&)
  3. Copy assignment       T& operator=(const T&)
  4. Move constructor      T(T&&)   noexcept
  5. Destructor            ~T()

  COMPILER GENERATES these if not defined.
  If you define ANY of them, explicitly define or = default / = delete all.

  STATIC MEMBERS:
  - Shared across ALL instances of the class (one per class, not per object)
  - static data: must be defined outside class in .cpp
  - static methods: no 'this' pointer, access only static data
  - Use: factory methods, instance counters, singletons

===============================================================================
*/

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <utility>   // move
using namespace std;

// ─────────────────────────────────────────────
//  PROGRAM 1 (BASIC): First Class — BankAccount
// ─────────────────────────────────────────────
class BankAccount {
public:
    // Constructors
    BankAccount() : owner_("Unknown"), balance_(0.0) {
        cout << "  Default constructor: " << owner_ << "\n";
    }
    BankAccount(const string& owner, double balance = 0.0)
        : owner_(owner), balance_(balance) {
        cout << "  Parameterized constructor: " << owner_ << " $" << balance_ << "\n";
    }
    // Destructor
    ~BankAccount() {
        cout << "  Destructor: " << owner_ << "\n";
    }

    // Accessors (getters)
    string owner()   const { return owner_; }
    double balance() const { return balance_; }

    // Mutators / methods
    void deposit(double amount) {
        if (amount <= 0) { cerr << "  Invalid deposit amount\n"; return; }
        balance_ += amount;
        cout << "  Deposited $" << amount << " → balance: $" << balance_ << "\n";
    }
    bool withdraw(double amount) {
        if (amount <= 0 || amount > balance_) {
            cout << "  Withdrawal failed (insufficient funds)\n";
            return false;
        }
        balance_ -= amount;
        cout << "  Withdrew $" << amount << " → balance: $" << balance_ << "\n";
        return true;
    }
    void print() const {
        cout << "  Account[" << owner_ << "]: $" << balance_ << "\n";
    }

private:
    string owner_;
    double balance_;
};

void program1_bank_account() {
    cout << "=== BankAccount Class ===\n";

    BankAccount acc1("Alice", 1000.0);
    acc1.deposit(500);
    acc1.withdraw(200);
    acc1.withdraw(2000);
    acc1.print();

    BankAccount acc2;   // default constructor
    acc2.deposit(50);
    acc2.print();
}   // destructors called here

// ─────────────────────────────────────────────
//  PROGRAM 2 (BASIC): Initializer List & const Members
// ─────────────────────────────────────────────
class Rectangle {
public:
    // Initializer list — required for const members
    Rectangle(double width, double height)
        : width_(width), height_(height),
          id_(++instanceCount_) {           // initializing const
        cout << "  Rectangle[" << id_ << "] created (" << width_ << "×" << height_ << ")\n";
    }
    ~Rectangle() {
        cout << "  Rectangle[" << id_ << "] destroyed\n";
        --instanceCount_;
    }

    double area()      const { return width_ * height_; }
    double perimeter() const { return 2 * (width_ + height_); }
    bool isSquare()    const { return width_ == height_; }

    // Static: count of live Rectangle instances
    static int instanceCount() { return instanceCount_; }

    void print() const {
        cout << "  Rect[" << id_ << "]: " << width_ << "×" << height_
             << "  area=" << area()
             << "  perim=" << perimeter()
             << (isSquare() ? "  [SQUARE]" : "") << "\n";
    }

private:
    double       width_, height_;
    const int    id_;             // const member — MUST init in initializer list
    static int   instanceCount_;  // shared across all instances
};

int Rectangle::instanceCount_ = 0;  // definition outside class

void program2_initializer_list() {
    cout << "\n=== Initializer List & static Members ===\n";

    cout << "Instances: " << Rectangle::instanceCount() << "\n";
    {
        Rectangle r1(4.0, 5.0);
        Rectangle r2(6.0, 6.0);
        Rectangle r3(3.0, 8.0);
        cout << "Instances alive: " << Rectangle::instanceCount() << "\n";
        r1.print(); r2.print(); r3.print();
    }
    cout << "After scope: " << Rectangle::instanceCount() << " instances\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 3 (MEDIUM): Copy Constructor & Copy Assignment
// ─────────────────────────────────────────────
/*
   When does the compiler copy an object?
   - Pass by value:              f(MyClass obj)
   - Return by value:            MyClass f() { ... return x; }
   - Copy initialization:        MyClass b = a;
   - Explicit copy:              MyClass b(a);
   
   DEEP COPY vs SHALLOW COPY:
   Shallow copy (default): copies pointer value (both point to same heap data!)
   Deep copy: allocates new memory and copies content (what you usually want)
*/
class DynamicArray {
public:
    DynamicArray(int size, int initValue = 0)
        : size_(size), data_(new int[size]) {
        fill(data_, data_ + size_, initValue);
        cout << "  DynamicArray(" << size_ << ") constructed\n";
    }

    // DEEP copy constructor
    DynamicArray(const DynamicArray& other)
        : size_(other.size_), data_(new int[other.size_]) {
        copy(other.data_, other.data_ + size_, data_);
        cout << "  DynamicArray copy constructed (deep copy)\n";
    }

    // DEEP copy assignment operator
    DynamicArray& operator=(const DynamicArray& other) {
        if (this == &other) return *this;  // self-assignment guard!
        delete[] data_;                     // free old memory
        size_ = other.size_;
        data_ = new int[size_];
        copy(other.data_, other.data_ + size_, data_);
        cout << "  DynamicArray copy assigned\n";
        return *this;
    }

    // Destructor
    ~DynamicArray() {
        delete[] data_;
        cout << "  DynamicArray(" << size_ << ") destroyed\n";
    }

    int& operator[](int idx) { return data_[idx]; }
    int  operator[](int idx) const { return data_[idx]; }
    int  size() const { return size_; }

    void print(const string& name) const {
        cout << "  " << name << ": [";
        for (int i = 0; i < size_; i++) {
            cout << data_[i];
            if (i + 1 < size_) cout << ", ";
        }
        cout << "]\n";
    }

private:
    int  size_;
    int* data_;
};

void program3_copy_semantics() {
    cout << "\n=== Deep Copy Constructor & Assignment ===\n";

    DynamicArray a(5, 1);
    a[0] = 10; a[2] = 30;
    a.print("a");

    DynamicArray b(a);   // copy constructor
    b[0] = 99;
    b.print("b");
    a.print("a (unchanged — deep copy)");

    DynamicArray c(3, 0);
    c = a;              // copy assignment
    c[1] = 55;
    c.print("c");
    a.print("a (unchanged — deep copy)");
}

// ─────────────────────────────────────────────
//  PROGRAM 4 (MEDIUM): Move Constructor & Move Assignment
// ─────────────────────────────────────────────
class MoveableBuffer {
public:
    MoveableBuffer(int size, const string& name)
        : size_(size), data_(new int[size]), name_(name) {
        fill(data_, data_ + size_, 0);
        cout << "  MoveableBuffer[" << name_ << "] constructed (size=" << size_ << ")\n";
    }

    // Move constructor — "steal" resources in O(1)
    MoveableBuffer(MoveableBuffer&& other) noexcept
        : size_(other.size_), data_(other.data_), name_(move(other.name_)) {
        other.data_ = nullptr;  // prevent double-free!
        other.size_ = 0;
        cout << "  MoveableBuffer MOVED (no copy)\n";
    }

    // Move assignment
    MoveableBuffer& operator=(MoveableBuffer&& other) noexcept {
        if (this == &other) return *this;
        delete[] data_;          // free existing
        data_ = other.data_;    // steal
        size_ = other.size_;
        name_ = move(other.name_);
        other.data_ = nullptr;
        other.size_ = 0;
        cout << "  MoveableBuffer MOVE ASSIGNED\n";
        return *this;
    }

    ~MoveableBuffer() {
        delete[] data_;
        cout << "  MoveableBuffer[" << (name_.empty() ? "moved-from" : name_) << "] destroyed\n";
    }

    MoveableBuffer(const MoveableBuffer&)            = delete;  // No copy
    MoveableBuffer& operator=(const MoveableBuffer&) = delete;  // No copy

    int size() const { return size_; }
    const string& name() const { return name_; }

private:
    int*   data_;
    int    size_;
    string name_;
};

void program4_move_semantics() {
    cout << "\n=== Move Constructor & Move Assignment ===\n";

    MoveableBuffer buf1(1000, "Buffer-A");
    cout << "  buf1 size=" << buf1.size() << " name=" << buf1.name() << "\n";

    // Move construction
    MoveableBuffer buf2 = move(buf1);  // steal buf1's resources
    cout << "  buf1 size=" << buf1.size() << " (empty after move)\n";
    cout << "  buf2 size=" << buf2.size() << " name=" << buf2.name() << "\n";

    // Move assignment
    MoveableBuffer buf3(500, "Buffer-C");
    buf3 = move(buf2);
    cout << "  buf3 name=" << buf3.name() << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 5 (HARD): Static Members & Factory Pattern
// ─────────────────────────────────────────────
/*
   Factory pattern: static method creates and returns objects.
   Encapsulates construction logic.
   Google uses factory methods extensively (e.g., ProtoBuf, gRPC clients).
*/
class DatabaseConnection {
public:
    enum class Type { POSTGRESQL, MYSQL, SQLITE };

    // Factory method — can validate, log, choose impl
    static shared_ptr<DatabaseConnection> create(
        const string& host, int port, const string& dbName, Type type) {
        if (host.empty() || dbName.empty()) return nullptr;
        // Use new with shared_ptr (make_shared won't work with private constructor)
        return shared_ptr<DatabaseConnection>(
            new DatabaseConnection(host, port, dbName, type));
    }

    bool connect() {
        connected_ = true;
        cout << "  Connected to " << typeName() << " at " << host_
             << ":" << port_ << "/" << dbName_ << "\n";
        return true;
    }

    void disconnect() {
        if (connected_) {
            connected_ = false;
            cout << "  Disconnected from " << dbName_ << "\n";
        }
    }

    // Query simulation
    vector<string> query(const string& sql) {
        if (!connected_) { cout << "  Not connected!\n"; return {}; }
        cout << "  Executing: " << sql << "\n";
        return {"row1", "row2", "row3"};  // simulated results
    }

    ~DatabaseConnection() {
        disconnect();
        cout << "  Connection[" << dbName_ << "] destroyed\n";
    }

    static int connectionCount() { return count_; }

private:
    // Private constructor — force use of factory
    DatabaseConnection(const string& host, int port,
                       const string& dbName, Type type)
        : host_(host), port_(port), dbName_(dbName), type_(type) {
        ++count_;
        cout << "  DatabaseConnection[" << dbName_ << "] created\n";
    }

    string typeName() const {
        switch (type_) {
            case Type::POSTGRESQL: return "PostgreSQL";
            case Type::MYSQL:      return "MySQL";
            case Type::SQLITE:     return "SQLite";
        }
        return "Unknown";
    }

    string host_;
    int    port_;
    string dbName_;
    Type   type_;
    bool   connected_ = false;

    static int count_;
};
int DatabaseConnection::count_ = 0;

void program5_static_factory() {
    cout << "\n=== Static Members & Factory Pattern ===\n";

    auto db1 = DatabaseConnection::create(
        "db.prod.google.com", 5432, "analytics", DatabaseConnection::Type::POSTGRESQL);

    auto db2 = DatabaseConnection::create(
        "localhost", 3306, "local_dev", DatabaseConnection::Type::MYSQL);

    cout << "Active connections: " << DatabaseConnection::connectionCount() << "\n";

    db1->connect();
    auto rows = db1->query("SELECT * FROM events LIMIT 3");
    cout << "  Got " << rows.size() << " rows\n";
    db1->disconnect();

    db2->connect();
    db2->query("SHOW TABLES");
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: What is the difference between class and struct in C++?
      → Only default access: class = private, struct = public.
        Idiomatically: struct for passive data, class for types with behavior.

  Q2: Why is the initializer list preferred over body assignment?
      → Members are initialized directly — no default construction then assignment.
        REQUIRED for const members, references, base classes.
        More efficient (one initialization vs two operations).

  Q3: What is the Rule of Five?
      → If you define ANY of: destructor, copy ctor, copy=, move ctor, move=,
        you should EXPLICITLY define or = default/= delete ALL five.
        Ensures correct resource management.

  Q4: What is the difference between shallow and deep copy?
      → Shallow: copies pointer values (shared raw pointer — double-free risk!).
        Deep: allocates new memory and copies content (fully independent copy).
        If your class has raw pointer members, provide a deep copy constructor.

  Q5: What is a move constructor? Why should it be noexcept?
      → Moves resources from rvalue (usually temporary) in O(1).
        noexcept allows STL containers to use moves instead of copies when
        resizing (strong exception guarantee: copy unless move is noexcept).

  Q6: What is a factory method pattern? Why use it?
      → Static method that creates objects instead of direct constructor.
        Benefits: validation, logging, choosing implementation subclass,
        returning nullptr on failure, returning smart pointers for ownership.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=========================================\n";
    cout << "  TOPIC 12: OOP — CLASSES & OBJECTS      \n";
    cout << "=========================================\n";

    program1_bank_account();
    program2_initializer_list();
    program3_copy_semantics();
    program4_move_semantics();
    program5_static_factory();

    return 0;
}
