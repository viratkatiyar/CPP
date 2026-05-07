/*
===============================================================================
  TOPIC 23: STL — ALGORITHMS
  Folder: 23_STL_Algorithms/
===============================================================================

  THEORY:
  ─────────────────────────────────────────────────────────────────
  STL ALGORITHMS: ~100 generic algorithms in <algorithm> and <numeric>
  that work on any range defined by two iterators.

  Core philosophy:
  - Algorithms are SEPARATE from containers (generic, composable)
  - Operations on iterators, not containers
  - Write once, work everywhere. No code duplication.

  CATEGORIES:
  ┌────────────────────────────────────────────────────┐
  │ NON-MODIFYING:  find, count, any_of/all_of/none_of │
  │                 search, mismatch, equal             │
  ├────────────────────────────────────────────────────┤
  │ MODIFYING:      copy, move, fill, transform,        │
  │                 remove, replace, reverse            │
  ├────────────────────────────────────────────────────┤
  │ SORTING:        sort, stable_sort, partial_sort,    │
  │                 is_sorted, nth_element              │
  ├────────────────────────────────────────────────────┤
  │ BINARY SEARCH:  binary_search, lower_bound,         │
  │                 upper_bound, equal_range             │
  │  (requires sorted range!)                          │
  ├────────────────────────────────────────────────────┤
  │ NUMERIC:        accumulate, reduce, inner_product,  │
  │                 partial_sum, iota, adjacent_diff    │
  ├────────────────────────────────────────────────────┤
  │ PARTITION:      partition, stable_partition,        │
  │                 partition_point, is_partitioned     │
  ├────────────────────────────────────────────────────┤
  │ PERMUTATION:    next_permutation, prev_permutation  │
  │ MIN/MAX:        min_element, max_element, minmax    │
  │ SET OPS:        set_union, set_intersection, etc.   │
  └────────────────────────────────────────────────────┘

  Complexity guarantees:
  sort: O(N log N)
  stable_sort: O(N log² N) or O(N log N) with extra memory
  nth_element: O(N) average (quickselect)
  All binary search: O(log N)
  Most modifying: O(N)
  accumulate, reduce: O(N)

  C++17 PARALLEL EXECUTION POLICIES:
  std::sort(std::execution::par, v.begin(), v.end());
  par: parallel  |  par_unseq: parallel + vectorized

===============================================================================
*/

#include <iostream>
#include <algorithm>
#include <numeric>
#include <vector>
#include <string>
#include <functional>
#include <random>
using namespace std;

// Helper: print vector
template<typename T>
void printVec(const string& label, const vector<T>& v) {
    cout << "  " << label << ": [";
    for (size_t i = 0; i < v.size(); i++) {
        cout << v[i];
        if (i + 1 < v.size()) cout << ", ";
    }
    cout << "]\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 1 (BASIC): Non-Modifying Algorithms
// ─────────────────────────────────────────────
void program1_nonmodifying() {
    cout << "=== Non-Modifying Algorithms ===\n";

    vector<int> v = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5};
    printVec("v", v);

    // find
    auto it = find(v.begin(), v.end(), 9);
    cout << "find(9): " << (it != v.end() ? "found at idx " + to_string(distance(v.begin(), it)) : "not found") << "\n";

    // count
    cout << "count(5): " << count(v.begin(), v.end(), 5) << "\n";
    cout << "count_if(>4): " << count_if(v.begin(), v.end(), [](int x){ return x > 4; }) << "\n";

    // any_of / all_of / none_of
    cout << "any_of(>8): " << boolalpha << any_of(v.begin(), v.end(), [](int x){ return x > 8; }) << "\n";
    cout << "all_of(>0): " << all_of(v.begin(), v.end(), [](int x){ return x > 0; }) << "\n";
    cout << "none_of(<0):" << none_of(v.begin(), v.end(), [](int x){ return x < 0; }) << "\n";

    // min_element / max_element
    cout << "min=" << *min_element(v.begin(), v.end())
         << " max=" << *max_element(v.begin(), v.end()) << "\n";

    // accumulate (sum, product, string concat)
    int sum  = accumulate(v.begin(), v.end(), 0);
    long product = accumulate(v.begin(), v.end(), 1L, multiplies<long>());
    cout << "sum=" << sum << " product=" << product << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 2 (BASIC): Sorting Algorithms
// ─────────────────────────────────────────────
void program2_sorting() {
    cout << "\n=== Sorting Algorithms ===\n";

    vector<int> v = {5, 2, 8, 1, 9, 3, 7, 4, 6};
    printVec("original", v);

    // sort (introsort: O(N log N) worst case)
    sort(v.begin(), v.end());
    printVec("sort(asc)", v);

    sort(v.begin(), v.end(), greater<int>());
    printVec("sort(desc)", v);

    // sort with lambda
    vector<string> words = {"banana", "apple", "cherry", "date", "elderberry"};
    sort(words.begin(), words.end(), [](const string& a, const string& b) {
        return a.size() < b.size();  // sort by length
    });
    printVec("sorted by length", words);

    // stable_sort: preserves relative order of equal elements
    struct Job { string name; int priority; };
    vector<Job> jobs = {{"compile", 2}, {"test", 2}, {"deploy", 1}, {"review", 2}};
    stable_sort(jobs.begin(), jobs.end(), [](const Job& a, const Job& b){
        return a.priority < b.priority;
    });
    cout << "stable_sort jobs:\n";
    for (auto& j : jobs) cout << "  [P" << j.priority << "] " << j.name << "\n";

    // partial_sort: sort only first K elements
    vector<int> pv = {9, 3, 7, 1, 5, 2, 8, 4, 6};
    partial_sort(pv.begin(), pv.begin() + 3, pv.end());
    cout << "partial_sort(3 smallest): ";
    for (int x : pv) cout << x << " ";
    cout << "\n";

    // nth_element: O(N) — guarantees nth is in right position
    vector<int> ne = {9, 3, 7, 1, 5, 2, 8, 4, 6};
    nth_element(ne.begin(), ne.begin() + 4, ne.end());
    cout << "nth_element(4): median candidate = " << ne[4] << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 3 (MEDIUM): Modifying Algorithms
// ─────────────────────────────────────────────
void program3_modifying() {
    cout << "\n=== Modifying Algorithms ===\n";

    vector<int> v = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    printVec("original", v);

    // transform: apply function to each element (in-place or to new)
    vector<int> doubled(v.size());
    transform(v.begin(), v.end(), doubled.begin(), [](int x){ return x * 2; });
    printVec("transform(*2)", doubled);

    // fill
    vector<int> f(5);
    fill(f.begin(), f.end(), 42);
    printVec("fill(42)", f);

    // iota: sequential fill
    vector<int> seq(10);
    iota(seq.begin(), seq.end(), 1);  // 1,2,3,...,10
    printVec("iota(1..10)", seq);

    // copy_if: copy elements satisfying predicate
    vector<int> evens;
    copy_if(v.begin(), v.end(), back_inserter(evens), [](int x){ return x % 2 == 0; });
    printVec("copy_if(even)", evens);

    // remove (erase-remove idiom):
    vector<int> rv = {1, 2, 3, -1, 4, -2, 5};
    printVec("before remove_if(<0)", rv);
    rv.erase(remove_if(rv.begin(), rv.end(), [](int x){ return x < 0; }), rv.end());
    printVec("after erase-remove", rv);

    // replace / replace_if
    vector<int> rep = {1, 2, 3, 2, 4, 2, 5};
    replace(rep.begin(), rep.end(), 2, 99);
    printVec("replace(2→99)", rep);

    // reverse
    vector<int> rev = {1, 2, 3, 4, 5};
    reverse(rev.begin(), rev.end());
    printVec("reverse", rev);

    // unique (on sorted → erase duplicates)
    vector<int> dups = {1, 1, 2, 3, 3, 3, 4};
    dups.erase(unique(dups.begin(), dups.end()), dups.end());
    printVec("erase-unique(dups)", dups);
}

// ─────────────────────────────────────────────
//  PROGRAM 4 (MEDIUM): Binary Search on Sorted Ranges
// ─────────────────────────────────────────────
void program4_binary_search() {
    cout << "\n=== Binary Search Algorithms ===\n";

    vector<int> sorted = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19};
    printVec("sorted", sorted);

    // binary_search: O(log N), bool
    cout << "binary_search(7):  " << boolalpha << binary_search(sorted.begin(), sorted.end(), 7)  << "\n";
    cout << "binary_search(8):  " << binary_search(sorted.begin(), sorted.end(), 8)  << "\n";

    // lower_bound: first element >= key
    auto lb = lower_bound(sorted.begin(), sorted.end(), 7);
    cout << "lower_bound(7) = " << *lb << " at idx " << distance(sorted.begin(), lb) << "\n";

    lb = lower_bound(sorted.begin(), sorted.end(), 8);
    cout << "lower_bound(8) = " << *lb << " at idx " << distance(sorted.begin(), lb) << " (first >=8)\n";

    // upper_bound: first element > key
    auto ub = upper_bound(sorted.begin(), sorted.end(), 7);
    cout << "upper_bound(7) = " << *ub << " at idx " << distance(sorted.begin(), ub) << " (first >7)\n";

    // equal_range: pair [lower, upper)
    vector<int> dups = {1, 3, 3, 3, 5, 7};
    auto [first, last] = equal_range(dups.begin(), dups.end(), 3);
    cout << "equal_range(3): count=" << distance(first, last) << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 5 (MEDIUM): Numeric Algorithms
// ─────────────────────────────────────────────
void program5_numeric() {
    cout << "\n=== Numeric Algorithms ===\n";

    vector<int> v = {1, 2, 3, 4, 5};

    // accumulate: sum (default), product, concat, etc.
    int sum = accumulate(v.begin(), v.end(), 0);
    string joined = accumulate(next(v.begin()), v.end(), to_string(v[0]),
        [](const string& acc, int x){ return acc + "," + to_string(x); });
    cout << "sum=" << sum << " joined=\"" << joined << "\"\n";

    // inner_product: dot product
    vector<int> w = {5, 4, 3, 2, 1};
    int dot = inner_product(v.begin(), v.end(), w.begin(), 0);
    cout << "inner_product (dot): " << dot << "\n";

    // partial_sum: prefix sums
    vector<int> psum(v.size());
    partial_sum(v.begin(), v.end(), psum.begin());
    printVec("partial_sum (prefix)", psum);

    // adjacent_difference: consecutive differences
    vector<int> diff(v.size());
    adjacent_difference(v.begin(), v.end(), diff.begin());
    printVec("adjacent_difference", diff);

    // iota: fill with monotonically increasing values
    vector<int> seq(10);
    iota(seq.begin(), seq.end(), 0);
    printVec("iota(0..9)", seq);
}

// ─────────────────────────────────────────────
//  PROGRAM 6 (HARD): Partition & min_max
// ─────────────────────────────────────────────
void program6_partition_minmax() {
    cout << "\n=== Partition & MinMax ===\n";

    vector<int> v = {5, 2, 8, 1, 9, 3, 7, 4, 6};
    printVec("original", v);

    // partition: move elements satisfying pred to front (not stable)
    auto pp = partition(v.begin(), v.end(), [](int x){ return x % 2 == 0; });
    printVec("partition(even first)", v);
    cout << "  Partition point idx=" << distance(v.begin(), pp) << "\n";

    // stable_partition: preserves relative order within each partition
    vector<int> v2 = {5, 2, 8, 1, 9, 3, 7, 4, 6};
    stable_partition(v2.begin(), v2.end(), [](int x){ return x % 2 == 0; });
    printVec("stable_partition(even)", v2);

    // minmax_element: find both in one pass (O(1.5N) comparisons)
    vector<int> v3 = {3, 1, 4, 1, 5, 9, 2, 6, 5};
    auto [mn, mx] = minmax_element(v3.begin(), v3.end());
    cout << "minmax_element: min=" << *mn << " max=" << *mx << "\n";

    // clamp all values to [3, 7]
    vector<int> clamped(v3.size());
    transform(v3.begin(), v3.end(), clamped.begin(), [](int x){ return clamp(x, 3, 7); });
    printVec("clamp([3,7])", clamped);
}

// ─────────────────────────────────────────────
//  PROGRAM 7 (GOOGLE LEVEL): Custom Pipeline using algorithms
// ─────────────────────────────────────────────
/*
   Real-world: process a stream of log events using STL algorithms.
   Demonstrates chaining algorithms for expressive data processing.
*/
struct LogEvent {
    string level;     // "INFO", "WARNING", "ERROR"
    string message;
    int    timestamp;
};

void program7_pipeline() {
    cout << "\n=== Algorithm Pipeline: Log Processing ===\n";

    vector<LogEvent> logs = {
        {"INFO",    "Server started",       1000},
        {"ERROR",   "Connection failed",    1050},
        {"WARNING", "High memory usage",    1100},
        {"INFO",    "Request received",     1150},
        {"ERROR",   "Database timeout",     1200},
        {"INFO",    "Request completed",    1250},
        {"ERROR",   "Disk nearly full",     1300},
        {"WARNING", "SSL cert expiring",    1350},
    };

    // 1. Count errors
    auto errorCount = count_if(logs.begin(), logs.end(),
        [](const LogEvent& e){ return e.level == "ERROR"; });
    cout << "Error count: " << errorCount << "\n";

    // 2. Extract error messages
    vector<string> errorMsgs;
    transform(logs.begin(), logs.end(), back_inserter(errorMsgs),
        [](const LogEvent& e) -> string {
            return (e.level == "ERROR")
                ? "[ts=" + to_string(e.timestamp) + "] " + e.message
                : "";
        });
    errorMsgs.erase(remove_if(errorMsgs.begin(), errorMsgs.end(),
        [](const string& s){ return s.empty(); }), errorMsgs.end());
    cout << "Errors:\n";
    for (auto& m : errorMsgs) cout << "  " << m << "\n";

    // 3. Sort by timestamp (already sorted, but simulating)
    sort(logs.begin(), logs.end(),
        [](const LogEvent& a, const LogEvent& b){ return a.timestamp < b.timestamp; });

    // 4. Partition: errors first, then rest
    auto partIt = stable_partition(logs.begin(), logs.end(),
        [](const LogEvent& e){ return e.level == "ERROR"; });
    cout << "After partition: first=" << logs.front().level
         << " pivot at idx=" << distance(logs.begin(), partIt) << "\n";

    // 5. Any critical errors?
    bool hasCritical = any_of(logs.begin(), logs.end(),
        [](const LogEvent& e){ return e.level == "ERROR" && e.timestamp > 1250; });
    cout << "Critical errors after ts=1250: " << boolalpha << hasCritical << "\n";
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: What is the erase-remove idiom?
      → remove/remove_if moves unwanted elements to the end, returns new end.
        Then erase([new_end, end)) to actually delete them from container.
        v.erase(remove_if(v.begin(), v.end(), pred), v.end());

  Q2: What is the complexity of std::sort?
      → O(N log N) average AND worst case (introsort: quicksort + heapsort).
        More consistent than pure quicksort (no O(N²) worst case).

  Q3: What is the difference between lower_bound and upper_bound?
      → lower_bound(begin, end, key): first position where key could be INSERTED
           (first element >= key).
        upper_bound(begin, end, key): first position AFTER key
           (first element > key).
        Together they bracket the range of equal elements.

  Q4: What is partial_sort and when is it faster than full sort?
      → Sorts only first K elements. O(N log K) — faster than O(N log N) when K << N.
        Use when you need "top K" items, not full sorted order.

  Q5: What is nth_element?
      → Rearranges so element at position N is the element that would be there
        after full sort. Elements before N are <= N, after are >= N.
        O(N) average. Used for k-th largest/smallest without full sort.

  Q6: What is accumulate vs reduce?
      → accumulate: sequential, guaranteed order of operations, supports C++98.
        reduce (C++17): may reorder / parallelize, cannot have order-dependent ops.
        For parallel ops that are associative: use reduce(execution::par, ...).
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=========================================\n";
    cout << "  TOPIC 23: STL — ALGORITHMS             \n";
    cout << "=========================================\n";

    program1_nonmodifying();
    program2_sorting();
    program3_modifying();
    program4_binary_search();
    program5_numeric();
    program6_partition_minmax();
    program7_pipeline();

    return 0;
}
