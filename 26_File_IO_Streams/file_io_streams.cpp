/*
===============================================================================
  TOPIC 26: FILE I/O & STREAMS IN C++
  Folder: 26_File_IO_Streams/
===============================================================================

  THEORY:
  ─────────────────────────────────────────────────────────────────
  C++ STREAM HIERARCHY:

  ios_base → basic_ios<CharT> → istream / ostream / iostream
  ├── ifstream    — file input
  ├── ofstream    — file output
  ├── fstream     — bidirectional file
  ├── istringstream — string as input buffer
  └── ostringstream — string as output buffer

  FILE OPEN MODES (combinable with |):
  ┌───────────────┬──────────────────────────────────────┐
  │ ios::in       │ Open for reading                      │
  │ ios::out      │ Open for writing                      │
  │ ios::app      │ Always append to end                  │
  │ ios::ate      │ Seek to end after open                │
  │ ios::trunc    │ Truncate on open (default + out)      │
  │ ios::binary   │ Binary mode (no newline translation)  │
  └───────────────┴──────────────────────────────────────┘

  STREAM STATE FLAGS:
  good()   — all clear
  eof()    — end-of-file
  fail()   — logical error (type mismatch, etc.)
  bad()    — unrecoverable I/O error
  clear()  — reset flags

  TEXT vs BINARY:
  Text:   '\n' may translate to '\r\n' on Windows.
  Binary: Exact bytes. Required for struct serialization.

  STREAM FORMATTING MANIPULATORS:
  setw(n), setfill(c), left/right, fixed/scientific
  setprecision(n), hex/dec/oct, boolalpha, showpos

  RANDOM ACCESS:
  seekg(pos, dir) / seekp(pos, dir) — ios::beg / ios::cur / ios::end
  tellg() / tellp() — current position

  GOOGLE STYLE:
  → Always check is_open() after opening.
  → RAII: fstream closes in destructor.
  → Prefer ostringstream for string building (O(N) vs O(N²) concat).
  → Use ios::binary for cross-platform binary serialization.

===============================================================================
*/

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <stdexcept>
#include <filesystem>
#include <cassert>
using namespace std;
namespace fs = std::filesystem;

// ─────────────────────────────────────────────
//  PROGRAM 1 (BASIC): Text File Write & Read
// ─────────────────────────────────────────────
void program1_text_file() {
    cout << "=== Text File Write & Read ===\n";
    const string fname = "/tmp/cpp26_text.txt";

    // Write (RAII: flushed & closed on scope exit)
    {
        ofstream ofs(fname);
        if (!ofs) throw runtime_error("Can't write: " + fname);
        ofs << "Line 1: Hello, C++ Streams!\n";
        ofs << "Line 2: Pi = " << fixed << setprecision(5) << 3.14159 << "\n";
        ofs << "Line 3: Bool = " << boolalpha << true << "\n";
        ofs << "Line 4: End\n";
    }

    // Read line-by-line
    {
        ifstream ifs(fname);
        if (!ifs) throw runtime_error("Can't read: " + fname);
        string line; int n = 0;
        while (getline(ifs, line))
            cout << "  [" << ++n << "] " << line << "\n";
        cout << "  EOF=" << boolalpha << ifs.eof() << "\n";
    }

    // Read word-by-word
    {
        ifstream ifs(fname);
        string w; int wc = 0;
        while (ifs >> w) ++wc;
        cout << "  Word count: " << wc << "\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 2 (MEDIUM): Stream Formatting
// ─────────────────────────────────────────────
void program2_formatting() {
    cout << "\n=== Stream Formatting ===\n";

    double pi = 3.14159265358979;
    cout << "  default:    " << pi << "\n"
         << "  fixed(4):   " << fixed << setprecision(4) << pi << "\n"
         << "  scientific: " << scientific << pi << "\n"
         << "  default:    " << defaultfloat << pi << "\n";

    int n = 255;
    cout << "  255 hex=" << hex << n << " oct=" << oct << n << " dec=" << dec << n << "\n";

    // Table
    struct Row { string name; int id; double salary; };
    vector<Row> data = {{"Alice Johnson",1001,95000},{"Bob",1002,72000},{"Carol W.",1003,110000.5}};
    cout << "\n  " << left << setw(20) << "Name" << setw(8) << "ID" << setw(12) << "Salary\n";
    cout << "  " << string(40,'-') << "\n";
    for (auto& r : data)
        cout << "  " << left << setw(20) << r.name << setw(8) << r.id
             << fixed << setprecision(2) << setw(12) << r.salary << "\n";

    // ostringstream: efficient string building
    ostringstream oss;
    oss << "Server:" << 8080 << " workers=" << 4 << " pid=" << 12345;
    cout << "\n  oss: " << oss.str() << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 3 (MEDIUM): istringstream — CSV Parsing
// ─────────────────────────────────────────────
struct Record { string name; int age; double salary; };

Record parseCSV(const string& line) {
    istringstream iss(line);
    Record r; char c;
    // Format: name,age,salary
    if (!getline(iss, r.name, ','))
        throw runtime_error("Bad CSV: " + line);
    iss >> r.age >> c >> r.salary;
    return r;
}

void program3_stringstream() {
    cout << "\n=== istringstream / ostringstream ===\n";

    vector<string> lines = {
        "Alice Johnson,28,95000",
        "Bob Smith,35,72000",
        "Carol Williams,42,110000.5",
    };
    for (auto& l : lines) {
        auto r = parseCSV(l);
        cout << "  " << r.name << " age=" << r.age
             << " salary=" << fixed << setprecision(0) << r.salary << "\n";
    }

    // Parse space-separated ints
    istringstream iss("10 20 30 40 50");
    vector<int> nums((istream_iterator<int>(iss)), istream_iterator<int>());
    cout << "  Ints: ";
    for (int x : nums) cout << x << " ";
    cout << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 4 (MEDIUM): Append Mode & Seeking
// ─────────────────────────────────────────────
void program4_append_seek() {
    cout << "\n=== Append Mode & File Seeking ===\n";
    const string logf = "/tmp/cpp26_log.txt";

    // Append
    for (auto& msg : {"Server started","Request: GET /api","Response: 200 OK"})
        ofstream(logf, ios::app) << "[LOG] " << msg << "\n";

    // Read & measure size
    {
        ifstream ifs(logf);
        string line;
        while (getline(ifs, line)) cout << "  " << line << "\n";

        ifs.clear();
        ifs.seekg(0, ios::end);
        cout << "  File size: " << ifs.tellg() << " bytes\n";

        ifs.seekg(0, ios::beg);
        getline(ifs, line);
        cout << "  First line (re-read after seek): " << line << "\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 5 (HARD): Binary File I/O — Struct Serialization
// ─────────────────────────────────────────────
#pragma pack(push, 1)
struct Student { char name[64]; uint32_t id; float gpa; uint16_t year; };
#pragma pack(pop)

void program5_binary_io() {
    cout << "\n=== Binary File I/O (Struct Serialization) ===\n";
    const string binf = "/tmp/cpp26.bin";

    vector<Student> students = {
        {"Alice Johnson",10001,3.87f,3},
        {"Bob Smith",    10002,3.41f,2},
        {"Carol W.",     10003,3.95f,4},
    };

    // Write
    {
        ofstream ofs(binf, ios::binary);
        uint32_t cnt = students.size();
        ofs.write(reinterpret_cast<char*>(&cnt), sizeof(cnt));
        for (auto& s : students)
            ofs.write(reinterpret_cast<const char*>(&s), sizeof(Student));
        cout << "  Written " << cnt << " records, "
             << sizeof(Student) << " bytes each\n";
    }

    // Read
    {
        ifstream ifs(binf, ios::binary);
        uint32_t cnt;
        ifs.read(reinterpret_cast<char*>(&cnt), sizeof(cnt));
        for (uint32_t i = 0; i < cnt; i++) {
            Student s;
            ifs.read(reinterpret_cast<char*>(&s), sizeof(Student));
            cout << "  [" << s.id << "] " << s.name
                 << " GPA=" << fixed << setprecision(2) << s.gpa
                 << " Year=" << s.year << "\n";
        }
    }

    // Random access: read only 2nd record
    {
        ifstream ifs(binf, ios::binary);
        ifs.seekg(sizeof(uint32_t) + sizeof(Student));  // skip header + record 0
        Student s;
        ifs.read(reinterpret_cast<char*>(&s), sizeof(Student));
        cout << "  Random access record[1]: " << s.name << " GPA=" << s.gpa << "\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 6 (HARD): C++17 std::filesystem
// ─────────────────────────────────────────────
void program6_filesystem() {
    cout << "\n=== C++17 std::filesystem ===\n";
    fs::path dir = "/tmp/cpp26_fs";

    fs::create_directories(dir / "sub1");
    fs::create_directories(dir / "sub2");
    for (int i = 1; i <= 3; i++)
        ofstream(dir / ("f" + to_string(i) + ".txt")) << "content " << i;
    ofstream(dir / "sub1" / "nested.txt") << "nested";

    // Directory iteration
    cout << "  Contents of " << dir << ":\n";
    for (auto& e : fs::directory_iterator(dir)) {
        string t = e.is_directory() ? "DIR " : "FILE";
        cout << "    [" << t << "] " << e.path().filename().string();
        if (e.is_regular_file()) cout << " (" << e.file_size() << "B)";
        cout << "\n";
    }

    // Recursive
    cout << "  Recursive files:\n";
    for (auto& e : fs::recursive_directory_iterator(dir))
        if (e.is_regular_file())
            cout << "    " << fs::relative(e.path(), dir).string()
                 << " (" << e.file_size() << "B)\n";

    // Path ops
    fs::path p = "/home/user/docs/report.pdf";
    cout << "  Path: " << p.filename() << " stem=" << p.stem()
         << " ext=" << p.extension() << "\n";

    // Copy & remove
    fs::copy_file(dir/"f1.txt", dir/"f1_backup.txt", fs::copy_options::overwrite_existing);
    cout << "  Copied f1.txt -> f1_backup.txt, exists="
         << boolalpha << fs::exists(dir/"f1_backup.txt") << "\n";

    fs::remove_all(dir);
    cout << "  Cleaned up " << dir << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 7 (GOOGLE LEVEL): CSV Report Generator
// ─────────────────────────────────────────────
class CSVReport {
public:
    struct Row { string product; int units; double price; string region; };

    void load(const string& csv) {
        istringstream iss(csv);
        string line;
        getline(iss, line);  // skip header
        while (getline(iss, line)) {
            if (line.empty()) continue;
            istringstream row(line);
            Row r; char c;
            getline(row, r.product, ',');
            row >> r.units >> c >> r.price >> c;
            getline(row, r.region);
            rows_.push_back(r);
        }
    }

    string generate() const {
        ostringstream oss;
        oss << "SALES REPORT\n" << string(60,'=') << "\n";
        oss << left << setw(20) << "Product" << setw(8) << "Units"
            << setw(12) << "Price" << setw(12) << "Revenue" << "Region\n";
        oss << string(60,'-') << "\n";
        double total = 0;
        for (auto& r : rows_) {
            double rev = r.units * r.price; total += rev;
            oss << left << setw(20) << r.product << setw(8) << r.units
                << "$" << setw(11) << fixed << setprecision(2) << r.price
                << "$" << setw(11) << rev << r.region << "\n";
        }
        oss << string(60,'-') << "\nTOTAL: $" << fixed << setprecision(2) << total << "\n";
        return oss.str();
    }

    void save(const string& path) const {
        ofstream ofs(path);
        if (!ofs) throw runtime_error("Cannot save report to: " + path);
        ofs << generate();
    }

private:
    vector<Row> rows_;
};

void program7_report() {
    cout << "\n=== CSV Report Generator ===\n";
    string csv =
        "Product,Units,Price,Region\n"
        "Laptop Pro,150,1299.99,North\n"
        "Wireless Mouse,890,29.99,South\n"
        "4K Monitor,210,499.99,East\n"
        "USB Hub,1200,19.99,West\n";

    CSVReport r;
    r.load(csv);
    cout << r.generate();

    const string out = "/tmp/cpp26_report.txt";
    r.save(out);
    cout << "[Saved to: " << out << "]\n";
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: Difference between ios::app and ios::ate?
      → app: ALL writes go to end, even after seekp(). File not truncated.
        ate: Seek to end on open, but seekp() works to write anywhere.

  Q2: When must you use ios::binary?
      → Non-text files (images, serialized structs), cross-platform
        byte-exact reads. On Windows, text mode translates '\n' ↔ '\r\n'.

  Q3: Difference between get() and getline()?
      → get(c): reads one char including '\n'.
        getline(stream, str): reads until '\n', discards the '\n'.

  Q4: Why prefer ostringstream over string concatenation?
      → string + string: new allocation each time → O(N²) total.
        ostringstream: dynamic buffer, amortized O(1) per write → O(N) total.
        Also supports all stream manipulators (setw, hex, fixed, etc.)

  Q5: How to read entire file into string?
      → string content((istreambuf_iterator<char>(ifs)),
                        istreambuf_iterator<char>());
        istreambuf_iterator reads the raw buffer without format parsing.

  Q6: What does std::filesystem replace?
      → Platform-specific calls: POSIX opendir/stat, Windows FindFirstFile.
        C++17 std::filesystem: path manipulation, directory traversal,
        file size/status, create/remove/copy — all portable.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=========================================\n";
    cout << "  TOPIC 26: FILE I/O & STREAMS           \n";
    cout << "=========================================\n";

    program1_text_file();
    program2_formatting();
    program3_stringstream();
    program4_append_seek();
    program5_binary_io();
    program6_filesystem();
    program7_report();

    return 0;
}
