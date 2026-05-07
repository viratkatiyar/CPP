/*
===============================================================================
  TOPIC 21: STL — MAP & SET (Ordered Associative Containers)
  Folder: 21_STL_Map_Set/
===============================================================================

  THEORY:
  ─────────────────────────────────────────────────────────────────
  ASSOCIATIVE CONTAINERS store key-value pairs or just keys,
  keeping them in sorted (ordered) state via a balanced BST (Red-Black Tree).

  std::map<Key, Value>    — unique keys, sorted, mapped to values
  std::set<Key>           — unique keys only, sorted
  std::multimap<Key, Val> — keys can repeat, sorted
  std::multiset<Key>      — keys can repeat, sorted

  INTERNAL STRUCTURE (all four use Red-Black Tree):
  - Every operation: O(log N)
  - Elements always kept in sorted order
  - Iteration is in sorted order (in-order traversal)
  - Stable iterators (not invalidated by insert/erase)

  std::map<K, V> Operations:
  m[key]        — access/insert (creates default value if missing!)
  m.at(key)     — access with bounds check (throws if missing)
  m.insert({k,v}) — insert pair (does not overwrite existing)
  m.emplace(k,v)— in-place insert
  m.erase(key)  — erase by key, O(log N)
  m.erase(it)   — erase by iterator, O(1) amortized
  m.find(key)   — iterator, O(log N); returns end() if not found
  m.count(key)  — 0 or 1 (unique keys)
  m.contains(key) — C++20
  m.lower_bound(key) — first element >= key
  m.upper_bound(key) — first element > key
  m.equal_range(key) — range of elements == key

  CUSTOM COMPARATOR:
  map<K, V, Comp> — use Comp to define key ordering
  struct Comp { bool operator()(const K& a, const K& b) const; };

  MULTIMAP / MULTISET:
  - Same as map/set but allow duplicate keys
  - Cannot use [] (ambiguous which value to return)
  - Use equal_range() to get all elements with same key

  WHEN TO USE:
  map/set:      need sorted order, O(log N) ops acceptable
  unordered:    don't need order, want O(1) average (next topic)

===============================================================================
*/

#include <iostream>
#include <map>
#include <set>
// multimap is included via <map>
#include <string>
#include <vector>
#include <algorithm>
#include <sstream>
#include <functional>
#include <cctype>
#include <utility>
using namespace std;
// Note: <multimap> doesn't exist as separate header - it's in <map>

// ─────────────────────────────────────────────
//  PROGRAM 1 (BASIC): map Core API
// ─────────────────────────────────────────────
void program1_map_basics() {
    cout << "=== map (Sorted Key-Value Store) ===\n";

    map<string, int> wordCount;

    // insert
    wordCount.insert({"apple", 3});
    wordCount.insert({"banana", 1});
    wordCount["cherry"] = 5;     // [] creates if not exists
    wordCount["apple"] += 2;     // modifies existing

    cout << "Map contents (sorted by key):\n";
    for (auto& [word, count] : wordCount) {
        cout << "  \"" << word << "\": " << count << "\n";
    }

    // Access
    cout << "apple count: " << wordCount.at("apple") << "\n";

    // find
    auto it = wordCount.find("banana");
    if (it != wordCount.end()) {
        cout << "Found banana: " << it->second << "\n";
    }

    // Does NOT exist
    auto notFound = wordCount.find("mango");
    if (notFound == wordCount.end()) {
        cout << "mango: NOT FOUND\n";
    }

    // DANGER: operator[] creates default value when key missing!
    // wordCount["newKey"] increments to 0 and inserts it!
    cout << "wordCount.count(\"mango\"): " << wordCount.count("mango") << "\n";

    // Erase
    wordCount.erase("banana");
    cout << "After erase banana, size=" << wordCount.size() << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 2 (MEDIUM): map with emplace, insert_or_assign, try_emplace
// ─────────────────────────────────────────────
struct Config {
    string value;
    bool   isSecret;

    Config(string v, bool s) : value(std::move(v)), isSecret(s) {}
};

void program2_map_modern() {
    cout << "\n=== map: Modern Insert Methods ===\n";

    map<string, Config> settings;

    // try_emplace: construct mapped value in-place only if key is absent
    settings.try_emplace("db_host",     "localhost", false);
    settings.try_emplace("db_password", "secret123", true);
    settings.try_emplace("db_port",     "5432",      false);

    // try_emplace (C++17): insert only if key absent
    auto [iter, inserted] = settings.try_emplace("db_host", "newhost", false);
    cout << "try_emplace db_host: inserted=" << boolalpha << inserted << "\n";
    cout << "  Still: db_host=" << iter->second.value << "\n";

    // insert_or_assign (C++17): always updates
    settings.insert_or_assign("db_host", Config("prod.db.google.com", false));
    cout << "After insert_or_assign: db_host=" << settings.at("db_host").value << "\n";

    cout << "\nAll settings:\n";
    for (auto& [k, v] : settings) {
        cout << "  " << k << " = " << (v.isSecret ? "***" : v.value) << "\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 3 (MEDIUM): map — lower_bound, upper_bound, equal_range
// ─────────────────────────────────────────────
void program3_map_range() {
    cout << "\n=== map: Range Queries ===\n";

    map<int, string> schedule = {
        {900, "Standup"},
        {1030, "Design review"},
        {1200, "Lunch"},
        {1400, "Code review"},
        {1600, "1:1 with manager"},
        {1730, "Weekly report"},
    };

    cout << "Schedule:\n";
    for (auto& [time, event] : schedule) {
        cout << "  " << time << " → " << event << "\n";
    }

    // lower_bound: first event at or after 11:00
    auto lb = schedule.lower_bound(1100);
    cout << "\nFirst event >= 11:00: " << lb->first << " " << lb->second << "\n";

    // upper_bound: first event strictly after 14:00
    auto ub = schedule.upper_bound(1400);
    cout << "First event >  14:00: " << ub->first << " " << ub->second << "\n";

    // Range [lb, ub): all events in afternoon (13:00–17:00)
    cout << "Events 1300–1700:\n";
    for (auto it = schedule.lower_bound(1300);
              it != schedule.upper_bound(1700); ++it) {
        cout << "  " << it->first << " → " << it->second << "\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 4 (BASIC): set Core API
// ─────────────────────────────────────────────
void program4_set_basics() {
    cout << "\n=== set (Sorted Unique Elements) ===\n";

    set<int> s = {5, 2, 8, 1, 9, 3, 7, 4, 6};
    cout << "Set (auto-sorted): ";
    for (int x : s) cout << x << " ";
    cout << "\n";
    cout << "size=" << s.size() << " min=" << *s.begin() << " max=" << *rbegin(s) << "\n";

    // Insert (duplicate silently ignored)
    auto [it1, ok1] = s.insert(5);  // already exists
    auto [it2, ok2] = s.insert(10); // new
    cout << "insert(5): " << boolalpha << ok1 << " insert(10): " << ok2 << "\n";

    // Find & contains
    cout << "find(3): " << (s.find(3) != s.end() ? "found" : "not found") << "\n";
    cout << "find(99):" << (s.find(99) != s.end() ? "found" : "not found") << "\n";

    // Erase
    s.erase(5);
    cout << "After erase(5): ";
    for (int x : s) cout << x << " ";
    cout << "\n";

    // Set operations (using STL algorithms)
    set<int> a = {1, 2, 3, 4, 5};
    set<int> b = {3, 4, 5, 6, 7};

    vector<int> intersect, unionSet, diff;
    set_intersection(a.begin(), a.end(), b.begin(), b.end(), back_inserter(intersect));
    set_union(a.begin(), a.end(), b.begin(), b.end(), back_inserter(unionSet));
    set_difference(a.begin(), a.end(), b.begin(), b.end(), back_inserter(diff));

    cout << "A ∩ B: "; for (int x : intersect) cout << x << " "; cout << "\n";
    cout << "A ∪ B: "; for (int x : unionSet)  cout << x << " "; cout << "\n";
    cout << "A \\ B: "; for (int x : diff)      cout << x << " "; cout << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 5 (MEDIUM): multimap & multiset
// ─────────────────────────────────────────────
void program5_multi() {
    cout << "\n=== multimap & multiset ===\n";

    // multimap: same key can appear multiple times
    multimap<string, string> contacts;
    contacts.insert({"Alice", "alice@gmail.com"});
    contacts.insert({"Alice", "alice@work.com"});
    contacts.insert({"Bob",   "bob@gmail.com"});
    contacts.insert({"Carol", "carol@gmail.com"});
    contacts.insert({"Bob",   "bob@personal.com"});

    cout << "All contacts (sorted by name):\n";
    for (auto& [name, email] : contacts) {
        cout << "  " << name << ": " << email << "\n";
    }

    // Get all emails for "Alice" using equal_range
    cout << "\nAlice's emails:\n";
    auto [first, last] = contacts.equal_range("Alice");
    for (auto it = first; it != last; ++it) {
        cout << "  " << it->second << "\n";
    }

    cout << "Count of Bob entries: " << contacts.count("Bob") << "\n";

    // multiset: sorted, allows duplicates
    multiset<int> ms = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3};
    cout << "\nmultiset: ";
    for (int x : ms) cout << x << " ";
    cout << "\n";
    cout << "count(1)=" << ms.count(1) << " count(5)=" << ms.count(5) << "\n";
    ms.erase(ms.find(1));  // erase ONE occurrence of 1
    cout << "After erase one 1: ";
    for (int x : ms) cout << x << " ";
    cout << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 6 (HARD): Custom Comparator in map/set
// ─────────────────────────────────────────────
// Case-insensitive string comparator
struct CaseInsensitiveComp {
    bool operator()(const string& a, const string& b) const {
        return lexicographical_compare(
            a.begin(), a.end(), b.begin(), b.end(),
            [](char x, char y) { return tolower(x) < tolower(y); }
        );
    }
};

// Point comparator: sort by distance from origin
struct PointByDist {
    bool operator()(const pair<int,int>& a, const pair<int,int>& b) const {
        int da = a.first*a.first + a.second*a.second;
        int db = b.first*b.first + b.second*b.second;
        return da < db || (da == db && a < b);
    }
};

void program6_custom_comparator() {
    cout << "\n=== Custom Comparators ===\n";

    // Case-insensitive map
    map<string, int, CaseInsensitiveComp> caseMap;
    caseMap["Hello"] = 1;
    caseMap["WORLD"] = 2;
    caseMap["hello"] = 99;  // same as "Hello" → updates!
    caseMap["C++"]   = 3;

    for (auto& [k, v] : caseMap) cout << "  \"" << k << "\": " << v << "\n";

    // Point set sorted by distance
    set<pair<int,int>, PointByDist> points;
    points.insert({3, 4});   // dist = 25
    points.insert({1, 0});   // dist = 1
    points.insert({2, 2});   // dist = 8
    points.insert({0, 5});   // dist = 25 (same dist, different coord)
    points.insert({1, 1});   // dist = 2

    cout << "\nPoints sorted by distance from origin:\n";
    for (auto& [x, y] : points) {
        cout << "  (" << x << "," << y << ") dist²=" << x*x + y*y << "\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 7 (GOOGLE LEVEL): Frequency Analysis with map
// ─────────────────────────────────────────────
void program7_frequency_analysis() {
    cout << "\n=== Frequency Analysis with map ===\n";

    string text = "the quick brown fox jumps over the lazy dog the fox";
    map<string, int> freq;

    istringstream iss(text);
    string word;
    while (iss >> word) freq[word]++;

    cout << "Word frequencies:\n";
    for (auto& [w, c] : freq) cout << "  " << w << ": " << c << "\n";

    // Top N by frequency using multimap (inverted)
    multimap<int, string, greater<int>> byFreq;
    for (auto& [w, c] : freq) byFreq.insert({c, w});

    cout << "\nTop words by frequency:\n";
    int shown = 0;
    for (auto& [c, w] : byFreq) {
        cout << "  " << c << "× \"" << w << "\"\n";
        if (++shown == 5) break;
    }
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: What is the time complexity of map operations?
      → All key operations: O(log N) — insert, find, erase, lower_bound, etc.
        Iteration: O(N). Space: O(N) with extra pointer overhead per node.

  Q2: What is the difference between map[] and map.at()?
      → operator[]: creates a default-initialized entry if key doesn't exist!
                    Use ONLY when you want to insert or update.
        .at(key):   throws std::out_of_range if key missing.
                    Use for READ access to existing keys.

  Q3: When should you use map vs unordered_map?
      → map: need sorted iteration, range queries (lower/upper_bound), ordered algorithms.
        unordered_map: need O(1) average (vs O(log N)) and don't care about order.
        map is more predicable (no hash collisions, no worst-case O(N)).

  Q4: What is equal_range and when do you use it?
      → Returns pair<iterator, iterator> = [lower_bound, upper_bound).
        Use with multimap/multiset to get all elements with a specific key.
        Also useful on sorted vectors with std::equal_range algorithm.

  Q5: What is the difference between set_intersection and set using intersection?
      → set_intersection (algorithm): works on ANY sorted ranges, outputs to any container.
        set doesn't have a built-in intersection method.
        Use std::set_intersection with two sets for O(N+M) intersection.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=========================================\n";
    cout << "  TOPIC 21: STL — MAP & SET              \n";
    cout << "=========================================\n";

    program1_map_basics();
    program2_map_modern();
    program3_map_range();
    program4_set_basics();
    program5_multi();
    program6_custom_comparator();
    program7_frequency_analysis();

    return 0;
}
