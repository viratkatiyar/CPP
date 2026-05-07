/*
===============================================================================
  TOPIC 22: STL — UNORDERED_MAP & UNORDERED_SET
  Folder: 22_STL_UnorderedMap_Set/
===============================================================================

  THEORY:
  ─────────────────────────────────────────────────────────────────
  UNORDERED ASSOCIATIVE CONTAINERS use hash tables for O(1) average.
  
  std::unordered_map<K, V>    — hash map (avg O(1) all key ops)
  std::unordered_set<K>       — hash set (avg O(1) all key ops)
  std::unordered_multimap<K,V>
  std::unordered_multiset<K>

  HASH TABLE INTERNALS:
  ┌──────────────────────────────────────────────────────────────┐
  │  Array of "buckets" (linked lists or arrays of pairs)        │
  │  bucket = hash(key) % bucket_count                           │
  │                                                              │
  │  Bucket 0: []                                                │
  │  Bucket 1: [("apple",3) → ("mango",5)]  ← collision!        │
  │  Bucket 2: [("banana",1)]                                    │
  │  ...                                                         │
  └──────────────────────────────────────────────────────────────┘

  LOAD FACTOR = size / bucket_count
  When load_factor > max_load_factor (default 1.0): rehash (resize table)
  Rehash: O(N) but rare → amortized O(1) insert

  COMPLEXITY:
  ┌────────────────────┬──────────────────┬──────────────────┐
  │ Operation          │ unordered_map    │ map              │
  ├────────────────────┼──────────────────┼──────────────────┤
  │ find/insert/erase  │ O(1) avg / O(N)  │ O(log N)         │
  │ Iteration          │ O(N) unordered   │ O(N) sorted      │
  │ lower/upper_bound  │ ✗ (no order)     │ ✓ O(log N)       │
  └────────────────────┴──────────────────┴──────────────────┘

  CUSTOM HASH for user-defined types:
  Specialize std::hash<T> or provide function object as template param.
  Must also provide equality operator: operator==.

  GOOGLE CODE GUIDELINE:
  Prefer absl::flat_hash_map (Abseil) at Google for better performance.
  It achieves open addressing (no linked lists) → better cache behavior.
  In standard C++: unordered_map is the closest equivalent.

  RESERVE:
  ump.reserve(N) — pre-sets bucket count to prevent rehashing for N elements.
  ump.max_load_factor(0.25) — lower load factor = fewer collisions, more memory.

===============================================================================
*/

#include <iostream>
#include <unordered_map>
#include <unordered_set>
#include <string>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;

// ─────────────────────────────────────────────
//  PROGRAM 1 (BASIC): unordered_map Core API
// ─────────────────────────────────────────────
void program1_unordered_map_basics() {
    cout << "=== unordered_map Core API ===\n";

    unordered_map<string, int> ump;
    ump.reserve(100);  // preallocate for ~100 elements (avoids rehash)

    // Insert
    ump["google"]   = 1;
    ump["facebook"] = 2;
    ump["amazon"]   = 3;
    ump.insert({"apple",  4});
    ump.emplace("microsoft", 5);

    cout << "size=" << ump.size()
         << " bucket_count=" << ump.bucket_count()
         << " load_factor=" << ump.load_factor() << "\n";

    // Access
    cout << "google=" << ump["google"] << "\n";
    cout << "amazon=" << ump.at("amazon") << "\n";

    // Find (safe — doesn't create missing keys like [])
    auto it = ump.find("apple");
    if (it != ump.end()) {
        cout << "Found apple: rank=" << it->second << "\n";
    }

    // Not found
    if (ump.find("netflix") == ump.end()) {
        cout << "netflix: not found (no default created)\n";
    }

    // Iteration (order not guaranteed!)
    cout << "All entries:\n";
    for (auto& [k, v] : ump) {
        cout << "  " << k << " → " << v << "\n";
    }

    // Erase
    ump.erase("facebook");
    cout << "After erase facebook, size=" << ump.size() << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 2 (BASIC): unordered_set
// ─────────────────────────────────────────────
void program2_unordered_set() {
    cout << "\n=== unordered_set ===\n";

    unordered_set<string> seen;
    vector<string> words = {"hello", "world", "hello", "c++", "world", "stl"};

    cout << "Deduplication:\n";
    for (auto& w : words) {
        auto [it, inserted] = seen.insert(w);
        cout << "  insert(\"" << w << "\"): " << (inserted ? "new" : "duplicate") << "\n";
    }

    cout << "Unique words: ";
    for (auto& w : seen) cout << "\"" << w << "\" ";
    cout << "\n";

    // count and contains
    cout << "Contains \"c++\": " << boolalpha << (seen.count("c++") > 0) << "\n";
    cout << "Contains \"java\": " << (seen.count("java") > 0) << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 3 (MEDIUM): Custom Hash for user-defined types
// ─────────────────────────────────────────────
struct Point {
    int x, y;
    bool operator==(const Point& o) const { return x == o.x && y == o.y; }
};

// Custom hash: combine hashes of x and y (FNV-style mixing)
struct PointHash {
    size_t operator()(const Point& p) const {
        size_t hx = hash<int>{}(p.x);
        size_t hy = hash<int>{}(p.y);
        // Good hash combining (from Boost hash_combine)
        return hx ^ (hy + 0x9e3779b9 + (hx << 6) + (hx >> 2));
    }
};

void program3_custom_hash() {
    cout << "\n=== Custom Hash for Struct ===\n";

    unordered_set<Point, PointHash> visited;
    unordered_map<Point, string, PointHash> labels;

    visited.insert({0, 0});
    visited.insert({1, 0});
    visited.insert({0, 1});
    visited.insert({1, 1});

    labels[{0, 0}] = "origin";
    labels[{1, 0}] = "east";
    labels[{0, 1}] = "north";

    for (auto& [p, label] : labels) {
        cout << "  (" << p.x << "," << p.y << ") → " << label << "\n";
    }

    Point query = {1, 0};
    cout << "Is {1,0} visited? " << boolalpha << (visited.count(query) > 0) << "\n";
    cout << "Label of {1,0}: " << labels[query] << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 4 (HARD): Anagram Grouping using unordered_map
// ─────────────────────────────────────────────
/*
   Group anagrams: words that are anagrams of each other.
   Key insight: sorted letters of an anagram are the same → use as hash key.
   This demonstrates unordered_map<string, vector<string>>.
*/
vector<vector<string>> groupAnagrams(vector<string>& words) {
    unordered_map<string, vector<string>> groups;
    for (auto& word : words) {
        string key = word;
        sort(key.begin(), key.end());  // canonical form
        groups[key].push_back(word);
    }
    vector<vector<string>> result;
    for (auto& [_, group] : groups) result.push_back(group);
    return result;
}

void program4_anagram_grouping() {
    cout << "\n=== Anagram Grouping (unordered_map<string, vector<string>>) ===\n";

    vector<string> words = {
        "eat", "tea", "tan", "ate", "nat", "bat",
        "listen", "silent", "enlist",
        "hello", "world"
    };

    auto groups = groupAnagrams(words);

    cout << "Anagram groups:\n";
    for (auto& g : groups) {
        cout << "  {";
        for (size_t i = 0; i < g.size(); i++) {
            cout << "\"" << g[i] << "\"";
            if (i + 1 < g.size()) cout << ", ";
        }
        cout << "}\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 5 (HARD): Two-Level Cache (map of unordered_map)
// ─────────────────────────────────────────────
/*
   Two-level cache:
   Level 1: user namespace (unordered_map by user_id for O(1) lookup)
   Level 2: key-value store per user (unordered_map for O(1))
   
   Total: O(1) get/put per user, easy eviction by user.
*/
class UserCache {
public:
    void put(int userId, const string& key, const string& value) {
        store_[userId][key] = value;
    }

    string get(int userId, const string& key, const string& defaultVal = "") const {
        auto uit = store_.find(userId);
        if (uit == store_.end()) return defaultVal;
        auto kit = uit->second.find(key);
        return kit != uit->second.end() ? kit->second : defaultVal;
    }

    void evictUser(int userId) {
        store_.erase(userId);
        cout << "  Evicted cache for user " << userId << "\n";
    }

    int totalEntries() const {
        int n = 0;
        for (auto& [uid, m] : store_) n += m.size();
        return n;
    }

private:
    unordered_map<int, unordered_map<string, string>> store_;
};

void program5_two_level_cache() {
    cout << "\n=== Two-Level Cache ===\n";

    UserCache cache;
    cache.put(101, "name",     "Alice");
    cache.put(101, "language", "C++");
    cache.put(101, "level",    "expert");
    cache.put(102, "name",     "Bob");
    cache.put(102, "language", "Python");

    cout << "Alice's language: " << cache.get(101, "language") << "\n";
    cout << "Bob's name:       " << cache.get(102, "name") << "\n";
    cout << "Carol's name:     \"" << cache.get(103, "name", "N/A") << "\"\n";
    cout << "Total entries:    " << cache.totalEntries() << "\n";

    cache.evictUser(101);
    cout << "After evict user 101: total=" << cache.totalEntries() << "\n";
    cout << "Alice's name (evicted): \"" << cache.get(101, "name", "GONE") << "\"\n";
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: What is the difference between map and unordered_map?
      → map: Red-Black Tree, O(log N) all ops, elements in sorted order.
        unordered_map: Hash table, O(1) avg / O(N) worst-case, no order.
        Use map: need ordering or range queries.
        Use unordered_map: need O(1) average, no ordering requirement.

  Q2: How does unordered_map handle collisions?
      → Separate chaining: each bucket is a linked list of elements.
        All elements with same hash(key) % buckets go in the same bucket.
        Worst case (all keys hash to same bucket): O(N) per operation.

  Q3: How do you create a custom hash for a struct?
      → Define a struct with operator()(const T& obj) const returning size_t.
        Combine member hashes using XOR + bit shifts (avoid naive XOR!).
        Provide it as template argument: unordered_map<Point, V, PointHash>.

  Q4: What is a load factor and why does it matter?
      → load_factor = size / bucket_count.
        Higher load → more collisions → slower operations.
        Default max_load_factor = 1.0. When exceeded: rehash to 2× buckets.
        Lower max_load_factor = faster ops, more memory.

  Q5: When should you use reserve() on unordered containers?
      → When you know approximate final size upfront.
        Prevents multiple rehashes during bulk insertions.
        ump.reserve(N): ensures no rehash for up to N elements.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=========================================\n";
    cout << "  TOPIC 22: STL — UNORDERED_MAP & SET    \n";
    cout << "=========================================\n";

    program1_unordered_map_basics();
    program2_unordered_set();
    program3_custom_hash();
    program4_anagram_grouping();
    program5_two_level_cache();

    return 0;
}
