/*
===============================================================================
  TOPIC 26 – FILE 2: ADVANCED STREAM TECHNIQUES
  26_File_IO_Streams/stream_advanced.cpp
===============================================================================

  COVERS:
  - Custom stream buffer (streambuf): tee-stream (write to 2 streams)
  - Stream iterators (ostream_iterator, istream_iterator) — STL integration
  - Memory-mapped file pattern (manual + with fstream)
  - Log sink with formatting (timestamp, thread-id, level)
  - Config file parser (INI format)
  - Serialization: version-safe binary with magic header
===============================================================================
*/

#include <iostream>
#include <fstream>
#include <sstream>
#include <streambuf>
#include <string>
#include <vector>
#include <map>
#include <iomanip>
#include <stdexcept>
#include <algorithm>
#include <iterator>
#include <chrono>
#include <ctime>
#include <cassert>
using namespace std;

// ─────────────────────────────────────────────
//  1. Tee Stream Buffer — Write to Two Streams Simultaneously
// ─────────────────────────────────────────────
/*
  THEORY: streambuf is the underlying buffer for all C++ streams.
  By subclassing streambuf and overriding overflow() and sync(),
  we can redirect/intercept/replicate output — all transparently.
  A "tee" sends output to TWO places at once (like Unix tee).
*/
class TeeBuf : public streambuf {
public:
    TeeBuf(streambuf* a, streambuf* b) : a_(a), b_(b) {}

protected:
    int overflow(int c) override {
        if (c == EOF) return !EOF;
        int r1 = a_->sputc(static_cast<char>(c));
        int r2 = b_->sputc(static_cast<char>(c));
        return (r1 == EOF || r2 == EOF) ? EOF : c;
    }

    int sync() override {
        int r1 = a_->pubsync();
        int r2 = b_->pubsync();
        return (r1 == 0 && r2 == 0) ? 0 : -1;
    }

private:
    streambuf* a_;
    streambuf* b_;
};

class TeeStream : public ostream {
public:
    TeeStream(ostream& a, ostream& b)
        : ostream(&buf_), buf_(a.rdbuf(), b.rdbuf()) {}

private:
    TeeBuf buf_;
};

void program1_tee_stream() {
    cout << "=== Tee Stream (Write to Console + File) ===\n";
    const string logFile = "/tmp/cpp26_tee_log.txt";

    ofstream ofs(logFile);
    TeeStream tee(cout, ofs);

    tee << "  [TEE] This goes to BOTH console and file\n";
    tee << "  [TEE] Line 2 — simultaneously written\n";
    tee << "  [TEE] Done.\n";

    // Verify file received the output
    ofs.close();
    ifstream ifs(logFile);
    string line; int n = 0;
    while (getline(ifs, line)) ++n;
    cout << "  File received " << n << " lines ✓\n";
}

// ─────────────────────────────────────────────
//  2. Stream Iterators — STL Integration
// ─────────────────────────────────────────────
/*
  THEORY:
  ostream_iterator<T>: output iterator that writes to a stream.
  istream_iterator<T>: input iterator that reads from a stream.
  Enables direct use of STL algorithms (copy, transform, sort, etc.)
  with streams — treating I/O as a sequence.
*/
void program2_stream_iterators() {
    cout << "\n=== Stream Iterators ===\n";

    // ostream_iterator: print vector with separators
    vector<int> v = {5, 3, 1, 4, 2};
    cout << "  vector: ";
    copy(v.begin(), v.end(), ostream_iterator<int>(cout, " "));
    cout << "\n";

    // Sort then print
    sort(v.begin(), v.end());
    cout << "  sorted: ";
    copy(v.begin(), v.end(), ostream_iterator<int>(cout, " -> "));
    cout << "end\n";

    // istream_iterator: read ints from string
    istringstream iss("10 20 30 40 50 60 70");
    vector<int> nums(istream_iterator<int>(iss), istream_iterator<int>{});
    cout << "  read from stream: ";
    for (int x : nums) cout << x << " ";
    cout << "\n";

    // transform + ostream_iterator (no intermediate vector)
    istringstream iss2("1 2 3 4 5");
    cout << "  squared via transform: ";
    transform(istream_iterator<int>(iss2), istream_iterator<int>{},
              ostream_iterator<int>(cout, " "),
              [](int x){ return x * x; });
    cout << "\n";

    // Write to file via ostream_iterator
    const string f = "/tmp/cpp26_iter.txt";
    ofstream ofs(f);
    vector<string> words = {"alpha", "beta", "gamma", "delta"};
    copy(words.begin(), words.end(), ostream_iterator<string>(ofs, "\n"));
    ofs.close();

    // Read back
    ifstream ifs(f);
    cout << "  file contents: ";
    copy(istream_iterator<string>(ifs), istream_iterator<string>{},
         ostream_iterator<string>(cout, ", "));
    cout << "\n";
}

// ─────────────────────────────────────────────
//  3. INI Config File Parser
// ─────────────────────────────────────────────
/*
  THEORY:
  Real-world stream usage: parse structured text.
  INI format:
    [section]
    key = value   ; inline comment
    # comment lines
*/
class IniConfig {
public:
    using Section = map<string, string>;

    bool load(const string& filename) {
        ifstream ifs(filename);
        if (!ifs) return false;
        parse(ifs);
        return true;
    }

    void parse(istream& is) {
        string currentSection = "global";
        string line;
        while (getline(is, line)) {
            // Strip inline comments
            auto commentPos = line.find(';');
            if (commentPos != string::npos) line = line.substr(0, commentPos);

            // Trim whitespace
            auto trim = [](string s) {
                size_t start = s.find_first_not_of(" \t\r\n");
                size_t end   = s.find_last_not_of(" \t\r\n");
                return (start == string::npos) ? "" : s.substr(start, end - start + 1);
            };
            line = trim(line);
            if (line.empty() || line[0] == '#') continue;

            // Section header
            if (line.front() == '[' && line.back() == ']') {
                currentSection = line.substr(1, line.size() - 2);
                continue;
            }

            // Key = value
            auto eq = line.find('=');
            if (eq == string::npos) continue;
            string key   = trim(line.substr(0, eq));
            string value = trim(line.substr(eq + 1));
            data_[currentSection][key] = value;
        }
    }

    string get(const string& section, const string& key,
               const string& defaultVal = "") const {
        auto sit = data_.find(section);
        if (sit == data_.end()) return defaultVal;
        auto kit = sit->second.find(key);
        return kit == sit->second.end() ? defaultVal : kit->second;
    }

    int getInt(const string& section, const string& key, int def = 0) const {
        string v = get(section, key);
        if (v.empty()) return def;
        try { return stoi(v); } catch (...) { return def; }
    }

    bool getBool(const string& section, const string& key, bool def = false) const {
        string v = get(section, key);
        if (v == "true" || v == "1" || v == "yes") return true;
        if (v == "false"|| v == "0" || v == "no")  return false;
        return def;
    }

    void dump() const {
        for (auto& [sec, kv] : data_) {
            cout << "  [" << sec << "]\n";
            for (auto& [k, v] : kv)
                cout << "    " << k << " = " << v << "\n";
        }
    }

private:
    map<string, Section> data_;
};

void program3_config_parser() {
    cout << "\n=== INI Config File Parser ===\n";

    // Create a test config in memory
    string iniContent = R"(
[server]
host = prod.example.com  ; main server
port = 8443
tls  = true

[database]
host     = db.example.com
port     = 5432
poolsize = 10  ; max connections

[cache]
enabled = true
ttl     = 3600
maxsize = 1000

# Global setting
[logging]
level = info
file  = /var/log/app.log
)";

    IniConfig cfg;
    istringstream iss(iniContent);
    cfg.parse(iss);

    cout << "  All sections:\n";
    cfg.dump();

    // Typed access
    cout << "\n  Typed access:\n";
    cout << "  server.host = "      << cfg.get("server", "host") << "\n";
    cout << "  server.port = "      << cfg.getInt("server", "port") << "\n";
    cout << "  server.tls  = "      << boolalpha << cfg.getBool("server", "tls") << "\n";
    cout << "  database.poolsize = "<< cfg.getInt("database", "poolsize") << "\n";
    cout << "  missing.key = \""    << cfg.get("missing", "key", "DEFAULT") << "\"\n";
}

// ─────────────────────────────────────────────
//  4. Version-Safe Binary Serialization
// ─────────────────────────────────────────────
/*
  THEORY:
  Production binary format must handle versioning.
  Pattern:
    - Magic number: identifies file type
    - Version field: allows forward/backward compatibility
    - Record count: enables bounded reading
    - Each record: fixed-size header + variable data
*/
#pragma pack(push, 1)
struct FileHeader {
    char     magic[4];   // "CPP!"
    uint16_t version;    // file format version
    uint32_t count;      // number of records
    uint8_t  reserved[6];
};

struct ProductRecord {
    uint32_t id;
    char     name[32];
    float    price;
    uint16_t stock;
};
#pragma pack(pop)

void program4_binary_versioned() {
    cout << "\n=== Version-Safe Binary Serialization ===\n";
    const string binFile = "/tmp/cpp26_versioned.bin";
    constexpr uint16_t FORMAT_VERSION = 2;

    // Write
    vector<ProductRecord> products = {
        {1001, "Laptop Pro",      1299.99f, 50},
        {1002, "Wireless Mouse",    29.99f, 200},
        {1003, "4K Monitor",       499.99f, 30},
    };

    {
        ofstream ofs(binFile, ios::binary);
        FileHeader hdr;
        memcpy(hdr.magic, "CPP!", 4);
        hdr.version = FORMAT_VERSION;
        hdr.count   = products.size();
        memset(hdr.reserved, 0, sizeof(hdr.reserved));

        ofs.write(reinterpret_cast<const char*>(&hdr), sizeof(hdr));
        for (auto& p : products)
            ofs.write(reinterpret_cast<const char*>(&p), sizeof(p));

        cout << "  Written: " << products.size() << " products\n";
        cout << "  Header: magic=CPP! version=" << FORMAT_VERSION
             << " size=" << sizeof(hdr) << "B\n";
    }

    // Read with validation
    {
        ifstream ifs(binFile, ios::binary);

        FileHeader hdr;
        ifs.read(reinterpret_cast<char*>(&hdr), sizeof(hdr));

        // Validate magic
        if (memcmp(hdr.magic, "CPP!", 4) != 0)
            throw runtime_error("Invalid file: wrong magic number");

        cout << "  Read header: version=" << hdr.version
             << " count=" << hdr.count << "\n";

        if (hdr.version != FORMAT_VERSION) {
            cout << "  [WARNING] File version " << hdr.version
                 << " != expected " << FORMAT_VERSION << "\n";
        }

        cout << "  Records:\n";
        for (uint32_t i = 0; i < hdr.count; i++) {
            ProductRecord p;
            ifs.read(reinterpret_cast<char*>(&p), sizeof(p));
            if (!ifs) { cout << "  [Read error at " << i << "]\n"; break; }
            cout << "    [" << p.id << "] " << p.name
                 << " $" << fixed << setprecision(2) << p.price
                 << " stock=" << p.stock << "\n";
        }
    }
}

// ─────────────────────────────────────────────
//  5. Logger with Timestamp & Level Filtering
// ─────────────────────────────────────────────
enum class LogLevel { DEBUG=0, INFO=1, WARN=2, ERROR=3 };

class FileLogger {
public:
    FileLogger(const string& filename, LogLevel minLevel = LogLevel::INFO)
        : ofs_(filename, ios::app), minLevel_(minLevel) {
        if (!ofs_) throw runtime_error("Cannot open log: " + filename);
    }

    void log(LogLevel lvl, const string& msg) {
        if (lvl < minLevel_) return;
        auto now = chrono::system_clock::now();
        auto tt  = chrono::system_clock::to_time_t(now);
        char timebuf[20];
        strftime(timebuf, sizeof(timebuf), "%Y-%m-%d %H:%M:%S", localtime(&tt));

        string lvlStr;
        switch (lvl) {
            case LogLevel::DEBUG: lvlStr = "DEBUG"; break;
            case LogLevel::INFO:  lvlStr = "INFO "; break;
            case LogLevel::WARN:  lvlStr = "WARN "; break;
            case LogLevel::ERROR: lvlStr = "ERROR"; break;
        }

        ostringstream line;
        line << "[" << timebuf << "] [" << lvlStr << "] " << msg;
        ofs_ << line.str() << "\n";
        ofs_.flush();
        cout << "  " << line.str() << "\n";
    }

    void debug(const string& m) { log(LogLevel::DEBUG, m); }
    void info (const string& m) { log(LogLevel::INFO,  m); }
    void warn (const string& m) { log(LogLevel::WARN,  m); }
    void error(const string& m) { log(LogLevel::ERROR, m); }

private:
    ofstream ofs_;
    LogLevel minLevel_;
};

void program5_logger() {
    cout << "\n=== File Logger with Timestamps ===\n";
    const string logf = "/tmp/cpp26_logger.log";

    FileLogger logger(logf, LogLevel::INFO);
    logger.debug("This is suppressed (below INFO)");
    logger.info ("Server started on port 8080");
    logger.warn ("Connection pool at 80%");
    logger.error("Disk write failed: /var/data/out.bin");
    logger.info ("Graceful shutdown initiated");
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=====================================================\n";
    cout << "  TOPIC 26 FILE 2: ADVANCED STREAM TECHNIQUES       \n";
    cout << "=====================================================\n";

    program1_tee_stream();
    program2_stream_iterators();
    program3_config_parser();
    program4_binary_versioned();
    program5_logger();

    return 0;
}
