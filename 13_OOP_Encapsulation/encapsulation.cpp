/*
===============================================================================
  TOPIC 13: OOP — ENCAPSULATION IN C++
  Folder: 13_OOP_Encapsulation/
===============================================================================

  THEORY:
  ─────────────────────────────────────────────────────────────────
  Encapsulation = "bundling data + behavior, hiding implementation details."
  
  The CLASS is the primary encapsulation mechanism in C++.
  
  Core principle: keep data PRIVATE, expose behavior via PUBLIC interface.
  This allows you to change internals without breaking callers.

  ACCESS SPECIFIERS:
  ┌──────────────┬──────────┬─────────────┬──────────────┐
  │ Specifier    │ Class    │ Derived     │ Anywhere     │
  ├──────────────┼──────────┼─────────────┼──────────────┤
  │ public       │ Yes      │ Yes         │ Yes          │
  │ protected    │ Yes      │ Yes         │ No           │
  │ private      │ Yes      │ No          │ No           │
  └──────────────┴──────────┴─────────────┴──────────────┘

  FRIEND:
  friend function: can access private members (non-member)
  friend class:    another class can access all private members
  Use sparingly! It breaks encapsulation.

  GETTERS & SETTERS:
  - Getter (accessor):  const function to read private member
  - Setter (mutator):   function to write private member WITH VALIDATION

  Why not just make members public?
  → No control: anyone can set balance = -99999 without validation.
  → Breaking change: if you later add logic to setter, public members can't.
  → Encapsulation = freedom to change implementation.

  GOOGLE STYLE GUIDE for member naming:
  - Private members end with underscore: balance_, owner_name_
  - Public methods: lowerCamelCase or snake_case
  - Getters: same name as member (no "get" prefix): balance() not getBalance()
  - Setters: set_balance(double) or setBalance(double)

  NESTED CLASSES / PIMPL (Pointer to Implementation):
  - Inner class only accessible from outer class context
  - PIMPL: hide implementation in a separate .cpp file
    used extensively in large C++ codebases (Qt, Chromium)

  OPERATOR OVERLOADING as part of encapsulation:
  - By overloading operators, the class defines how it "behaves"
  - External callers use natural syntax: a + b, a == b, cout << a
  - Implementation hidden inside class

===============================================================================
*/

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <stdexcept>
#include <sstream>
using namespace std;

// ─────────────────────────────────────────────
//  PROGRAM 1 (BASIC): Getters, Setters, Validation
// ─────────────────────────────────────────────
class Temperature {
public:
    enum class Scale { CELSIUS, FAHRENHEIT, KELVIN };

    explicit Temperature(double value, Scale scale = Scale::CELSIUS) {
        setCelsius(convertToCelsius(value, scale));
    }

    // Getters
    double celsius()    const { return celsius_; }
    double fahrenheit() const { return celsius_ * 9.0 / 5.0 + 32.0; }
    double kelvin()     const { return celsius_ + 273.15; }

    // Setter WITH validation
    void setCelsius(double c) {
        if (c < -273.15) {
            throw invalid_argument("Temperature below absolute zero!");
        }
        celsius_ = c;
    }

    void print() const {
        cout << "  " << celsius() << "°C  |  "
             << fahrenheit()  << "°F  |  "
             << kelvin()      << "K\n";
    }

private:
    double celsius_;

    static double convertToCelsius(double val, Scale scale) {
        switch (scale) {
            case Scale::CELSIUS:    return val;
            case Scale::FAHRENHEIT: return (val - 32.0) * 5.0 / 9.0;
            case Scale::KELVIN:     return val - 273.15;
        }
        return val;
    }
};

void program1_getters_setters() {
    cout << "=== Encapsulation: Temperature ===\n";

    Temperature t1(100);                                    // 100°C boiling
    Temperature t2(32.0, Temperature::Scale::FAHRENHEIT);   // 0°C freezing
    Temperature t3(0.0,  Temperature::Scale::KELVIN);       // absolute zero

    cout << "Boiling water: ";  t1.print();
    cout << "Freezing (32F): "; t2.print();
    cout << "Absolute zero: ";  t3.print();

    try {
        Temperature bad(-300.0);   // below absolute zero
    } catch (const invalid_argument& e) {
        cout << "Caught: " << e.what() << "\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 2 (MEDIUM): operator<< and operator>> (Encapsulated I/O)
// ─────────────────────────────────────────────
class Vector2D {
public:
    Vector2D(double x = 0, double y = 0) : x_(x), y_(y) {}

    // Getters
    double x() const { return x_; }
    double y() const { return y_; }
    double magnitude() const { return sqrt(x_*x_ + y_*y_); }

    // Operator overloads (member functions: left operand is *this)
    Vector2D operator+(const Vector2D& other) const {
        return {x_ + other.x_, y_ + other.y_};
    }
    Vector2D operator-(const Vector2D& other) const {
        return {x_ - other.x_, y_ - other.y_};
    }
    Vector2D operator*(double scalar) const {
        return {x_ * scalar, y_ * scalar};
    }
    double operator*(const Vector2D& other) const {   // dot product
        return x_ * other.x_ + y_ * other.y_;
    }
    bool operator==(const Vector2D& other) const {
        return x_ == other.x_ && y_ == other.y_;
    }
    Vector2D& operator+=(const Vector2D& other) {
        x_ += other.x_; y_ += other.y_;
        return *this;
    }
    Vector2D operator-() const { return {-x_, -y_}; } // unary minus

    // Non-member: friend functions (need access to private members)
    friend ostream& operator<<(ostream& os, const Vector2D& v);
    friend istream& operator>>(istream& is, Vector2D& v);
    friend Vector2D operator*(double scalar, const Vector2D& v); // 2.0 * v

private:
    double x_, y_;
};

ostream& operator<<(ostream& os, const Vector2D& v) {
    return os << "(" << v.x_ << ", " << v.y_ << ")";
}
istream& operator>>(istream& is, Vector2D& v) {
    return is >> v.x_ >> v.y_;
}
Vector2D operator*(double scalar, const Vector2D& v) {
    return {scalar * v.x_, scalar * v.y_};
}

void program2_operator_overload() {
    cout << "\n=== Operator Overloading: Vector2D ===\n";

    Vector2D a(3, 4), b(1, 2);
    cout << "a = " << a << "  |a| = " << a.magnitude() << "\n";
    cout << "b = " << b << "\n";
    cout << "a + b = " << (a + b)   << "\n";
    cout << "a - b = " << (a - b)   << "\n";
    cout << "a * 3 = " << (a * 3)   << "\n";
    cout << "2 * b = " << (2.0 * b) << "\n";
    cout << "a · b = " << (a * b)   << " (dot product)\n";
    cout << "-a    = " << (-a)      << "\n";
    cout << "a == b ? " << boolalpha << (a == b) << "\n";

    Vector2D c(1, 1);
    c += b;
    cout << "c += b = " << c << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 3 (MEDIUM): PIMPL Idiom (Abstract Away Implementation)
// ─────────────────────────────────────────────
/*
   PIMPL = Pointer to IMPLementation.
   Moves implementation to a private inner struct, accessed via pointer.
   
   Advantages:
   1. Binary compatibility: change impl without recompiling clients
   2. Faster compile times (impl details in .cpp, not header)
   3. Hides third-party dependencies from header
   
   Used in: Qt (QWidget → QWidgetPrivate), KDE, Chrome
*/
class NetworkClient {
public:
    NetworkClient(const string& host, int port);
    ~NetworkClient();
    bool connect();
    void disconnect();
    bool send(const string& data);
    string receive();
    bool isConnected() const;

    // No copy (connections are unique)
    NetworkClient(const NetworkClient&)            = delete;
    NetworkClient& operator=(const NetworkClient&) = delete;

private:
    // PIMPL: forward declare internal implementation
    struct Impl;
    unique_ptr<Impl> impl_;
};

// Implementation lives here (in .cpp in real code)
struct NetworkClient::Impl {
    string host;
    int    port;
    bool   connected = false;
    vector<string> buffer;

    Impl(const string& h, int p) : host(h), port(p) {}
};

NetworkClient::NetworkClient(const string& host, int port)
    : impl_(make_unique<Impl>(host, port)) {
    cout << "  NetworkClient created for " << host << ":" << port << "\n";
}
NetworkClient::~NetworkClient() { disconnect(); }

bool NetworkClient::connect() {
    impl_->connected = true;
    cout << "  Connected to " << impl_->host << ":" << impl_->port << "\n";
    return true;
}
void NetworkClient::disconnect() {
    if (impl_ && impl_->connected) {
        impl_->connected = false;
        cout << "  Disconnected from " << impl_->host << "\n";
    }
}
bool NetworkClient::send(const string& data) {
    if (!impl_->connected) return false;
    impl_->buffer.push_back(data);
    cout << "  Sent: \"" << data << "\"\n";
    return true;
}
string NetworkClient::receive() {
    if (!impl_->connected || impl_->buffer.empty()) return "";
    string msg = impl_->buffer.back();
    impl_->buffer.pop_back();
    return msg;
}
bool NetworkClient::isConnected() const { return impl_->connected; }

void program3_pimpl() {
    cout << "\n=== PIMPL Idiom: NetworkClient ===\n";

    NetworkClient client("api.google.com", 443);
    client.connect();
    client.send("GET /search HTTP/1.1");
    client.send("Host: api.google.com");
    auto msg = client.receive();
    cout << "  Received: \"" << msg << "\"\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 4 (HARD): Nested Class & Builder Pattern
// ─────────────────────────────────────────────
/*
   Builder Pattern: separate complex construction from representation.
   Especially useful when objects have many optional parameters.
   Google uses this heavily (e.g., proto builder, gRPC channel builder).
*/
class HttpRequest {
public:
    class Builder;

    void print() const {
        cout << "  " << method_ << " " << url_ << "\n";
        for (auto& [k, v] : headers_) cout << "    " << k << ": " << v << "\n";
        if (!body_.empty()) cout << "    Body: " << body_ << "\n";
        cout << "    Timeout: " << timeout_ << "ms\n";
    }

private:
    HttpRequest() : method_("GET"), timeout_(5000) {}
    string url_, method_, body_;
    vector<pair<string, string>> headers_;
    int timeout_;

    friend class Builder;
};

class HttpRequest::Builder {
public:
    explicit Builder(const string& url) { req_.url_ = url; }

    Builder& method(const string& m)  { req_.method_  = m;  return *this; }
    Builder& header(const string& k, const string& v) {
        req_.headers_.emplace_back(k, v);
        return *this;
    }
    Builder& body(const string& b)    { req_.body_    = b;  return *this; }
    Builder& timeout(int ms)          { req_.timeout_ = ms; return *this; }

    HttpRequest build() { return std::move(req_); }

private:
    HttpRequest req_;
};

void program4_builder() {
    cout << "\n=== Builder Pattern: HttpRequest ===\n";

    auto request = HttpRequest::Builder("https://api.google.com/v1/search")
        .method("POST")
        .header("Content-Type", "application/json")
        .header("Authorization", "Bearer token123")
        .header("Accept", "application/json")
        .body(R"({"query": "c++ encapsulation", "limit": 10})")
        .timeout(10000)
        .build();

    request.print();
}

// ─────────────────────────────────────────────
//  PROGRAM 5 (GOOGLE LEVEL): Singleton Pattern (Thread-Safe)
// ─────────────────────────────────────────────
/*
   Singleton: only one instance of the class exists.
   Used for: config, logger, thread pool.
   
   Meyers Singleton: local static (C++11 guarantees thread-safe initialization).
*/
class Config {
public:
    // Meyers Singleton: thread-safe in C++11
    static Config& instance() {
        static Config inst;  // created once, thread-safe
        return inst;
    }

    void set(const string& key, const string& value) {
        data_[key] = value;
    }
    string get(const string& key, const string& defaultVal = "") const {
        auto it = data_.find(key);
        return (it != data_.end()) ? it->second : defaultVal;
    }
    bool has(const string& key) const {
        return data_.count(key) > 0;
    }
    void print() const {
        cout << "  Config (" << data_.size() << " entries):\n";
        for (auto& [k, v] : data_) cout << "    " << k << " = " << v << "\n";
    }

    // No copy, no move, no manual construction
    Config(const Config&)            = delete;
    Config& operator=(const Config&) = delete;

private:
    Config() { cout << "  [Config singleton created]\n"; }
    map<string, string> data_;
};

void program5_singleton() {
    cout << "\n=== Singleton: Config ===\n";

    Config::instance().set("host",     "localhost");
    Config::instance().set("port",     "8080");
    Config::instance().set("debug",    "true");
    Config::instance().set("log_level","INFO");

    // All callers get the SAME object
    auto& cfg = Config::instance();
    cfg.print();
    cout << "  host=" << cfg.get("host")    << "\n";
    cout << "  port=" << cfg.get("port")    << "\n";
    cout << "  auth=" << cfg.get("auth", "NONE") << " (default)\n";
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: What is encapsulation and why is it important?
      → Binding data + behavior, hiding implementation.
        Allows changing internals without breaking clients.
        Enforces invariants via setter validation.

  Q2: When should you use friend functions?
      → Sparingly! Use when a non-member function needs access to private data
        for good design reasons (e.g., operator<< for streaming, operator==).
        Prefer member functions first.

  Q3: What is the PIMPL idiom and what are its advantages?
      → Forward-declare a struct, store unique_ptr<Impl>.
        Hides implementation in .cpp. Benefits:
        - Reduces compile-time dependencies
        - Maintains binary ABI compatibility
        - Hides third-party includes from public header.

  Q4: What is the Singleton pattern? When would you use it?
      → Ensures only one instance exists. Use for: global config, logger, thread pool.
        Use Meyers singleton (local static) for thread-safe lazy initialization.
        Avoid Singleton for testability (prefer dependency injection in production).

  Q5: What is the Builder pattern?
      → Separates complex object construction from its representation.
        Especially useful for objects with many parameters.
        Each build step returns *this for fluent chaining.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=========================================\n";
    cout << "  TOPIC 13: OOP — ENCAPSULATION          \n";
    cout << "=========================================\n";

    program1_getters_setters();
    program2_operator_overload();
    program3_pimpl();
    program4_builder();
    program5_singleton();

    return 0;
}
