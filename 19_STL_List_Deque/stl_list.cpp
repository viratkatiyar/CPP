/*
===============================================================================
  TOPIC 19: STL — LIST & FORWARD_LIST
  Folder: 19_STL_List_Deque/
===============================================================================

  THEORY:
  ─────────────────────────────────────────────────────────────────
  LINKED LIST CONTAINERS:
  
  std::list<T>         — Doubly Linked List
  std::forward_list<T> — Singly Linked List (minimal overhead, C++11)

  DOUBLY LINKED LIST NODES:
  ┌─────┐     ┌─────┐     ┌─────┐
  │ ←   │ ←── │ ←   │ ←── │     │
  │data │     │data │     │data │
  │   → │ ──→ │   → │ ──→ │     │
  └─────┘     └─────┘     └─────┘

  std::list<T>:
  - Efficient insert/erase ANYWHERE in O(1) (if iterator to position known)
  - No random access (no [] operator) — must traverse from head
  - Elements NOT contiguous in memory (poor cache performance)
  - Stable iterators: insert/erase don't invalidate other iterators
  
  std::forward_list<T>:
  - ONE pointer per node (vs two for list) — less memory
  - push_front/insert_after/erase_after — no push_back!
  - Even less cache-friendly
  - Use when: minimal memory overhead, only forward traversal needed

  WHEN TO USE LIST over vector:
  ★ Frequent insert/erase in the MIDDLE (with known position)
  ★ Iterators must remain valid across insertions
  ★ Splicing lists together (O(1) — just pointer rewiring!)
  
  WHEN NOT TO USE LIST:
  ✗ Need random access ([i])
  ✗ Mostly read/search operations (poor cache performance)
  ✗ Small data — overhead per node (two pointers) is large relative to data

  std::list Members:
  push_front/back, pop_front/back, insert, erase, remove, remove_if,
  sort, merge, reverse, splice, unique, size, empty, front, back

  SPLICE (list-unique feature):
  transfer elements from one list to another in O(1)!
  No copy, no allocation — just relinks pointers.

  Complexity:
  ┌───────────────┬───────────┬────────────────────┐
  │ Operation     │ list      │ vector             │
  ├───────────────┼───────────┼────────────────────┤
  │ push_back     │ O(1)      │ O(1) amortized     │
  │ push_front    │ O(1)      │ O(N)               │
  │ insert(iter)  │ O(1)      │ O(N)               │
  │ erase(iter)   │ O(1)      │ O(N)               │
  │ random access │ O(N)      │ O(1)               │
  │ search        │ O(N)      │ O(N)               │
  └───────────────┴───────────┴────────────────────┘

===============================================================================
*/

#include <iostream>
#include <list>
#include <forward_list>
#include <algorithm>
#include <string>
#include <vector>
using namespace std;

// ─────────────────────────────────────────────
//  PROGRAM 1 (BASIC): list Core Operations
// ─────────────────────────────────────────────
void printList(const string& label, const list<int>& lst) {
    cout << "  " << label << ": [";
    for (auto it = lst.begin(); it != lst.end(); ++it) {
        if (it != lst.begin()) cout << " ↔ ";
        cout << *it;
    }
    cout << "] (size=" << lst.size() << ")\n";
}

void program1_list_basics() {
    cout << "=== std::list Core Operations ===\n";

    list<int> lst = {3, 1, 4, 1, 5, 9, 2, 6};
    printList("initial", lst);

    lst.push_front(0);
    lst.push_back(7);
    printList("after push_front(0) + push_back(7)", lst);

    cout << "  front=" << lst.front() << " back=" << lst.back() << "\n";

    lst.pop_front();
    lst.pop_back();
    printList("after pop_front + pop_back", lst);

    // Sort (list has its own sort — can't use std::sort without random access)
    lst.sort();
    printList("after sort", lst);

    // Remove specific value (all occurrences)
    lst.remove(1);
    printList("after remove(1)", lst);

    // Reverse
    lst.reverse();
    printList("after reverse", lst);

    // Unique (removes CONSECUTIVE duplicates — sort first!)
    list<int> dups = {1, 1, 2, 3, 3, 3, 4, 4};
    dups.unique();
    printList("dups after unique", dups);
}

// ─────────────────────────────────────────────
//  PROGRAM 2 (MEDIUM): Iterator Stability & insert/erase
// ─────────────────────────────────────────────
/*
   KEY PROPERTY: list iterators are NOT invalidated by insert/erase!
   This is the biggest advantage over vector.
*/
void program2_list_iterators() {
    cout << "\n=== Iterator Stability ===\n";

    list<int> lst = {1, 2, 3, 4, 5};
    printList("original", lst);

    // Save iterator to element '3' (middle)
    auto it3 = lst.begin();
    advance(it3, 2);   // points to 3
    cout << "  saved iterator points to: " << *it3 << "\n";

    // Insert before position
    lst.insert(it3, 99);       // insert 99 before 3
    printList("after insert 99 before 3", lst);
    cout << "  saved iterator still valid: " << *it3 << "\n";  // still 3!

    // Insert multiple
    lst.insert(it3, {-1, -2, -3});
    printList("after insert {-1,-2,-3} before 3", lst);

    // Erase via iterator
    lst.erase(it3);  // erase the 3
    printList("after erase(it3)", lst);

    // remove_if — remove elements satisfying predicate
    lst.remove_if([](int x) { return x < 0; });  // remove negatives
    printList("after remove_if(negative)", lst);
}

// ─────────────────────────────────────────────
//  PROGRAM 3 (HARD): SPLICE — O(1) List Transfer
// ─────────────────────────────────────────────
/*
   splice: transfer elements between lists in O(1).
   No allocation, no copy — just pointer rewiring!
   Unique to std::list. Incredibly powerful for certain use cases.
*/
void program3_splice() {
    cout << "\n=== splice: O(1) List Transfer ===\n";

    list<int> a = {1, 2, 3, 4, 5};
    list<int> b = {10, 20, 30};

    printList("a", a);
    printList("b", b);

    // Splice all of b into a before position 3 (at index 2)
    auto pos = a.begin();
    advance(pos, 2);  // point to 3

    a.splice(pos, b);   // O(1)! moves all b into a
    printList("a after splice(b at pos 2)", a);
    printList("b (now empty)", b);

    // Splice single element
    list<int> c = {100, 200, 300};
    auto elem = c.begin();
    advance(elem, 1);   // points to 200

    a.splice(a.end(), c, elem);  // move 200 from c to end of a
    printList("a after splice single element (200)", a);
    printList("c", c);

    // Splice range
    list<int> d = {-1, -2, -3, -4, -5};
    auto first = d.begin();
    auto last  = d.begin();
    advance(last, 3);   // first 3 elements

    a.splice(a.begin(), d, first, last);  // move -1,-2,-3 to front of a
    printList("a after splice range from d", a);
    printList("d", d);
}

// ─────────────────────────────────────────────
//  PROGRAM 4 (HARD): MERGE Two Sorted Lists
// ─────────────────────────────────────────────
/*
   list::merge combines two sorted lists into one sorted list in O(N).
   No allocation — just pointer rewiring!
*/
void program4_list_merge() {
    cout << "\n=== Merge Sorted Lists ===\n";

    list<int> a = {1, 4, 6, 9, 12};
    list<int> b = {2, 3, 5, 7, 10, 15};

    printList("a (sorted)", a);
    printList("b (sorted)", b);

    a.merge(b);         // O(N), O(1) extra space — no copies!
    printList("a.merge(b)", a);
    printList("b (empty)", b);

    // Merge with custom comparator (descending)
    list<int> x = {9, 6, 4, 1};
    list<int> y = {15, 10, 7, 5, 3, 2};
    x.merge(y, [](int a, int b){ return a > b; });
    printList("merged descending", x);
}

// ─────────────────────────────────────────────
//  PROGRAM 5 (MEDIUM): forward_list (Singly Linked)
// ─────────────────────────────────────────────
/*
   forward_list: singly linked, minimal overhead.
   No push_back, no back(), no size() (for O(1) performance).
   Insert/erase: use insert_after / erase_after (after a position, not before).
*/
void printFwdList(const string& label, const forward_list<int>& lst) {
    cout << "  " << label << ": [";
    bool first = true;
    for (int x : lst) {
        if (!first) cout << " → ";
        cout << x;
        first = false;
    }
    cout << "]\n";
}

void program5_forward_list() {
    cout << "\n=== forward_list (Singly Linked) ===\n";

    forward_list<int> fl = {3, 1, 4, 1, 5};
    printFwdList("initial", fl);

    fl.push_front(0);
    fl.push_front(-1);
    printFwdList("after two push_front", fl);

    fl.pop_front();
    printFwdList("after pop_front", fl);

    // insert_after: insert AFTER an iterator position
    auto it = fl.begin();  // points to 0
    fl.insert_after(it, 99);
    printFwdList("after insert_after(begin, 99)", fl);

    // erase_after: erase element AFTER iterator
    fl.erase_after(it);  // erase the 99 (which is after begin)
    printFwdList("after erase_after(begin)", fl);

    // sort and reverse
    fl.sort();
    printFwdList("after sort", fl);
    fl.reverse();
    printFwdList("after reverse", fl);

    // remove duplicates
    forward_list<int> dup = {1, 1, 2, 3, 3, 4};
    dup.unique();
    printFwdList("unique", dup);

    // before_begin() — special sentinel for insert_after at front
    forward_list<int> fl2 = {2, 3, 4};
    fl2.insert_after(fl2.before_begin(), 1);  // insert 1 at front
    printFwdList("insert at front via before_begin", fl2);
}

// ─────────────────────────────────────────────
//  PROGRAM 6 (GOOGLE LEVEL): LRU Cache (list + unordered_map)
// ─────────────────────────────────────────────
/*
   LRU (Least Recently Used) Cache:
   - get(key): return value if exists, else -1. Move accessed item to front.
   - put(key,val): insert/update. If capacity exceeded, evict least recently used.
   
   Implementation: doubly linked list (for O(1) move-to-front) +
                   unordered_map (for O(1) lookup by key)
   
   This is one of the most commonly asked design questions at Google/FAANG.
   Here we show it using std::list (no DSA — just C++ STL usage).
*/
template<typename Key, typename Value>
class LRUCache {
public:
    explicit LRUCache(int capacity) : cap_(capacity) {}

    Value get(const Key& key) {
        auto it = map_.find(key);
        if (it == map_.end()) return Value{};  // not found
        // Move to front (most recently used)
        cache_.splice(cache_.begin(), cache_, it->second);
        return it->second->second;
    }

    void put(const Key& key, const Value& val) {
        auto it = map_.find(key);
        if (it != map_.end()) {
            // Update and move to front
            it->second->second = val;
            cache_.splice(cache_.begin(), cache_, it->second);
            return;
        }
        // Evict if at capacity
        if ((int)cache_.size() >= cap_) {
            auto lru = cache_.back();
            map_.erase(lru.first);
            cache_.pop_back();
        }
        // Insert at front
        cache_.emplace_front(key, val);
        map_[key] = cache_.begin();
    }

    void print() const {
        cout << "  Cache (MRU→LRU): [";
        for (auto& [k, v] : cache_) cout << k << ":" << v << " ";
        cout << "]\n";
    }

private:
    int cap_;
    list<pair<Key, Value>>                               cache_;
    unordered_map<Key, typename list<pair<Key,Value>>::iterator> map_;
};

void program6_lru_cache() {
    cout << "\n=== LRU Cache (std::list + unordered_map) ===\n";

    LRUCache<int, string> cache(3);
    cache.put(1, "one");
    cache.put(2, "two");
    cache.put(3, "three");
    cache.print();

    cout << "  get(1) = " << cache.get(1) << " (moves 1 to front)\n";
    cache.print();

    cache.put(4, "four");  // evicts 2 (LRU)
    cache.print();

    cout << "  get(2) = '" << cache.get(2) << "' (evicted → empty)\n";
    cout << "  get(3) = " << cache.get(3) << "\n";
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: When would you use list over vector?
      → When: (1) frequent insert/erase in the middle with known position,
        (2) need stable iterators across modifications,
        (3) splicing between lists in O(1).
        Not for: random access, mostly-read patterns (poor cache).

  Q2: What is the complexity of list::sort vs std::sort?
      → list::sort: O(N log N). Uses merge sort on pointers.
        std::sort: O(N log N) but requires random access iterators.
        Cannot use std::sort on list (no random access).

  Q3: What is splice and what is its complexity?
      → Transfers elements from one list to another WITHOUT copying.
        O(1) for single element, O(1) for a range when size is maintained.
        Just re-links pointers — no allocation or copy.

  Q4: What is the difference between list and forward_list?
      → list: doubly linked (prev + next pointers). Supports reverse traversal.
        forward_list: singly linked (next only). Less memory per node.
        forward_list: no push_back, no back(), no size().

  Q5: Why doesn't forward_list have a size() member?
      → To maintain O(1) for insert_after and erase_after.
        Tracking size would require a counter (extra 8 bytes) or O(N) traversal.
        Use std::distance(fl.begin(), fl.end()) for size.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=========================================\n";
    cout << "  TOPIC 19: STL — LIST & FORWARD_LIST    \n";
    cout << "=========================================\n";

    program1_list_basics();
    program2_list_iterators();
    program3_splice();
    program4_list_merge();
    program5_forward_list();
    program6_lru_cache();

    return 0;
}
