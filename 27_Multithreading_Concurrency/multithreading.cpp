/*
===============================================================================
  TOPIC 27: MULTITHREADING & CONCURRENCY IN C++
  Folder: 27_Multithreading_Concurrency/
===============================================================================

  THEORY:
  ─────────────────────────────────────────────────────────────────
  C++11 introduced a portable threading model — the C++ Memory Model.
  Headers: <thread>, <mutex>, <condition_variable>, <atomic>, <future>

  THREADS:
  std::thread t(callable, args...);
  t.join()     — wait for thread to finish (caller blocks)
  t.detach()   — let thread run independently (daemon)
  t.joinable() — true if join/detach not yet called
  std::this_thread::get_id(), sleep_for(), yield()

  RACE CONDITION:
  Two threads access shared data with at least one writing → UB.
  Prevention: synchronization via mutexes, atomics, or message passing.

  MUTEXES:
  std::mutex            — exclusive lock, not recursive
  std::recursive_mutex  — same thread can lock multiple times
  std::timed_mutex      — try_lock_for(), try_lock_until()
  std::shared_mutex     — multiple readers OR one writer (C++17)

  LOCK WRAPPERS (RAII):
  std::lock_guard<mutex>   — RAII, locks on construct, unlocks on destruct
  std::unique_lock<mutex>  — RAII + manual lock/unlock, movable
  std::shared_lock<mutex>  — shared (read) lock on shared_mutex (C++17)

  AVOID DEADLOCK:
  Always acquire locks in the same order.
  std::scoped_lock(m1, m2) — deadlock-free locking of multiple mutexes (C++17).

  CONDITION VARIABLES:
  std::condition_variable — wait/notify with unique_lock<mutex>
  cv.wait(lock, predicate) — releases lock, sleeps until predicate true
  cv.notify_one()          — wake one waiting thread
  cv.notify_all()          — wake all waiting threads
  Spurious wakeups: ALWAYS use predicate form of wait().

  ATOMICS:
  std::atomic<T>  — lock-free operation on fundamental types (usually)
  Operations: load, store, fetch_add, fetch_sub, exchange, compare_exchange
  Memory orders: relaxed, acquire, release, acq_rel, seq_cst (default)
  is_lock_free() — check if backed by real atomic hardware instruction

  FUTURES & PROMISES:
  std::promise<T>  — write side (set_value / set_exception)
  std::future<T>   — read side (get() blocks until result ready)
  std::async(policy, f, args...) — run f asynchronously, returns future
    launch::async   — always create new thread
    launch::deferred— lazy evaluation in get()

  std::packaged_task<R(Args...)> — wrap callable as future-producing task

  MEMORY MODEL:
  C++ memory model defines when writes in one thread are visible to others.
  Default (seq_cst): strongest — globally consistent order.
  relaxed: no ordering guarantees (fastest, use for counters only).
  acquire/release: one-directional synchronization (most common).

===============================================================================
*/

#include <iostream>
#include <thread>
#include <mutex>
#include <shared_mutex>
#include <map>
#include <condition_variable>
#include <atomic>
#include <future>
#include <vector>
#include <queue>
#include <functional>
#include <string>
#include <chrono>
#include <numeric>
#include <stdexcept>
using namespace std;
using namespace std::chrono_literals;

// ─────────────────────────────────────────────
//  PROGRAM 1 (BASIC): Thread Creation & join/detach
// ─────────────────────────────────────────────
void workerFn(int id, int iterations) {
    for (int i = 0; i < iterations; i++) {
        cout << "  [Thread " << id << "] iteration " << i << "\n";
        this_thread::sleep_for(10ms);
    }
}

void program1_thread_basics() {
    cout << "=== Thread Creation & join ===\n";

    // Lambda thread
    thread t1([]{
        cout << "  [t1] Hello from lambda thread! id=" << this_thread::get_id() << "\n";
    });

    // Function thread with args
    thread t2(workerFn, 2, 3);

    // join: wait for both
    t1.join();
    t2.join();

    // Thread with return value via reference
    int result = 0;
    thread t3([&result]{
        result = 42;
    });
    t3.join();
    cout << "  result from t3: " << result << "\n";

    // Hardware concurrency hint
    cout << "  hardware_concurrency: " << thread::hardware_concurrency() << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 2 (MEDIUM): mutex & lock_guard
// ─────────────────────────────────────────────
mutex gMutex;
long  gCounter = 0;

void unsafeIncrement(int n) {
    for (int i = 0; i < n; i++) ++gCounter;  // DATA RACE!
}

void safeIncrement(int n) {
    for (int i = 0; i < n; i++) {
        lock_guard<mutex> lock(gMutex);  // RAII lock
        ++gCounter;
    }
}

void program2_mutex() {
    cout << "\n=== mutex & lock_guard ===\n";

    // Safe increment with 4 threads
    gCounter = 0;
    const int N = 10000, THREADS = 4;

    vector<thread> threads;
    threads.reserve(THREADS);
    for (int i = 0; i < THREADS; i++)
        threads.emplace_back(safeIncrement, N);
    for (auto& t : threads) t.join();

    cout << "  Expected: " << (long)N * THREADS
         << "  Got: " << gCounter
         << " " << (gCounter == (long)N * THREADS ? "✓ CORRECT" : "✗ WRONG") << "\n";

    // unique_lock: more flexible (manual lock/unlock, movable)
    mutex m;
    unique_lock<mutex> ul(m);
    cout << "  unique_lock owns: " << boolalpha << ul.owns_lock() << "\n";
    ul.unlock();
    cout << "  after unlock: " << ul.owns_lock() << "\n";
    ul.lock();
    cout << "  after re-lock: " << ul.owns_lock() << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 3 (MEDIUM): condition_variable — Producer/Consumer
// ─────────────────────────────────────────────
mutex              qMutex;
condition_variable qCV;
queue<int>         workQueue;
bool               done = false;

void producer(int n) {
    for (int i = 1; i <= n; i++) {
        this_thread::sleep_for(5ms);
        {
            lock_guard<mutex> lk(qMutex);
            workQueue.push(i);
        }
        qCV.notify_one();
    }
    {
        lock_guard<mutex> lk(qMutex);
        done = true;
    }
    qCV.notify_all();
}

void consumer(int id) {
    while (true) {
        unique_lock<mutex> lk(qMutex);
        // ALWAYS use predicate to avoid spurious wakeups
        qCV.wait(lk, []{ return !workQueue.empty() || done; });

        if (workQueue.empty() && done) break;

        int item = workQueue.front();
        workQueue.pop();
        lk.unlock();  // release before expensive work

        cout << "  [Consumer " << id << "] processed item=" << item << "\n";
    }
}

void program3_condition_variable() {
    cout << "\n=== condition_variable: Producer-Consumer ===\n";
    done = false;

    thread prod(producer, 6);
    thread cons1(consumer, 1);
    thread cons2(consumer, 2);

    prod.join();
    cons1.join();
    cons2.join();
    cout << "  [All items consumed]\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 4 (MEDIUM): atomic — Lock-Free Counter
// ─────────────────────────────────────────────
void program4_atomic() {
    cout << "\n=== std::atomic ===\n";

    atomic<long> counter(0);

    auto increment = [&](int n) {
        for (int i = 0; i < n; i++)
            counter.fetch_add(1, memory_order_relaxed);
    };

    const int N = 50000, NTHREADS = 4;
    vector<thread> threads;
    for (int i = 0; i < NTHREADS; i++)
        threads.emplace_back(increment, N);
    for (auto& t : threads) t.join();

    cout << "  atomic counter: expected=" << (long)N*NTHREADS
         << " got=" << counter.load()
         << " " << (counter == (long)N*NTHREADS ? "✓" : "✗") << "\n";
    cout << "  is_lock_free: " << boolalpha << counter.is_lock_free() << "\n";

    // CAS: compare-and-swap pattern
    atomic<int> val(10);
    int expected = 10, desired = 20;
    bool ok = val.compare_exchange_strong(expected, desired);
    cout << "  CAS(10→20): " << boolalpha << ok << " val=" << val.load() << "\n";

    expected = 10;   // wrong expected now
    ok = val.compare_exchange_strong(expected, 99);
    cout << "  CAS(10→99): " << ok << " val=" << val.load()
         << " expected was updated to: " << expected << "\n";

    // atomic_flag: most basic lock-free primitive
    atomic_flag flag = ATOMIC_FLAG_INIT;
    cout << "  atomic_flag test_and_set: " << boolalpha << flag.test_and_set() << "\n";
    flag.clear();
    cout << "  after clear, test_and_set: " << flag.test_and_set() << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 5 (HARD): future, promise, async
// ─────────────────────────────────────────────
long parallelSum(const vector<int>& v, int start, int end) {
    return accumulate(v.begin()+start, v.begin()+end, 0L);
}

void program5_futures() {
    cout << "\n=== future / promise / async ===\n";

    // std::async: simplest way to run async
    auto fut1 = async(launch::async, []{
        this_thread::sleep_for(20ms);
        return 42;
    });
    cout << "  [doing other work while async runs]\n";
    cout << "  async result: " << fut1.get() << "\n";  // blocks until ready

    // async with launch::deferred (lazy, runs in get())
    auto fut2 = async(launch::deferred, []{
        cout << "  [deferred runs NOW]\n";
        return 100;
    });
    cout << "  deferred not started yet\n";
    cout << "  deferred result: " << fut2.get() << "\n";

    // promise/future: manual channel between threads
    promise<string> prom;
    future<string>  fut3 = prom.get_future();

    thread sender([](promise<string> p){
        this_thread::sleep_for(10ms);
        p.set_value("Hello from sender thread!");
    }, move(prom));

    cout << "  Waiting for promise value...\n";
    cout << "  Received: " << fut3.get() << "\n";
    sender.join();

    // Parallel sum via async
    vector<int> data(1000000);
    iota(data.begin(), data.end(), 1);

    int half = data.size() / 2;
    auto f1 = async(launch::async, parallelSum, ref(data), 0, half);
    auto f2 = async(launch::async, parallelSum, ref(data), half, data.size());
    long total = f1.get() + f2.get();
    cout << "  Parallel sum (1..1000000): " << total << "\n";

    // Exception propagation through future
    auto badFut = async(launch::async, []{
        throw runtime_error("async thread failed!");
        return 0;
    });
    try {
        badFut.get();
    } catch (const runtime_error& e) {
        cout << "  Caught async exception: " << e.what() << "\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 6 (HARD): shared_mutex — Readers-Writer Lock
// ─────────────────────────────────────────────
class ThreadSafeCache {
public:
    bool get(const string& key, int& out) const {
        shared_lock<shared_mutex> lock(rw_);  // multiple readers OK
        auto it = data_.find(key);
        if (it == data_.end()) return false;
        out = it->second;
        return true;
    }

    void set(const string& key, int value) {
        unique_lock<shared_mutex> lock(rw_);  // exclusive writer
        data_[key] = value;
    }

    size_t size() const {
        shared_lock<shared_mutex> lock(rw_);
        return data_.size();
    }

private:
    mutable shared_mutex      rw_;
    map<string, int>          data_;  // use map for ordered output
};

void program6_rwlock() {
    cout << "\n=== shared_mutex (Readers-Writer Lock) ===\n";

    ThreadSafeCache cache;
    cache.set("alpha", 1); cache.set("beta", 2); cache.set("gamma", 3);

    // Many concurrent readers
    vector<thread> readers;
    for (int i = 0; i < 4; i++) {
        readers.emplace_back([&cache, i]{
            int val;
            for (auto& k : {"alpha","beta","gamma"}) {
                if (cache.get(k, val))
                    cout << "  [Reader " << i << "] " << k << "=" << val << "\n";
            }
        });
    }

    // Concurrent writer
    thread writer([&cache]{
        for (auto& [k,v] : vector<pair<string,int>>{{"delta",4},{"epsilon",5}}) {
            this_thread::sleep_for(5ms);
            cache.set(k, v);
            cout << "  [Writer] set " << k << "=" << v << "\n";
        }
    });

    for (auto& t : readers) t.join();
    writer.join();
    cout << "  Final cache size: " << cache.size() << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 7 (GOOGLE LEVEL): Thread Pool
// ─────────────────────────────────────────────
class ThreadPool {
public:
    explicit ThreadPool(size_t nThreads) : stop_(false) {
        for (size_t i = 0; i < nThreads; i++) {
            workers_.emplace_back([this] {
                while (true) {
                    function<void()> task;
                    {
                        unique_lock<mutex> lock(mutex_);
                        cv_.wait(lock, [this]{ return stop_ || !tasks_.empty(); });
                        if (stop_ && tasks_.empty()) return;
                        task = move(tasks_.front());
                        tasks_.pop();
                    }
                    task();
                }
            });
        }
    }

    template<typename F, typename... Args>
    auto submit(F&& f, Args&&... args) -> future<invoke_result_t<F, Args...>> {
        using R = invoke_result_t<F, Args...>;
        auto pkg = make_shared<packaged_task<R()>>(
            bind(forward<F>(f), forward<Args>(args)...)
        );
        future<R> fut = pkg->get_future();
        {
            lock_guard<mutex> lock(mutex_);
            if (stop_) throw runtime_error("ThreadPool is stopped");
            tasks_.emplace([pkg]{ (*pkg)(); });
        }
        cv_.notify_one();
        return fut;
    }

    ~ThreadPool() {
        { lock_guard<mutex> lock(mutex_); stop_ = true; }
        cv_.notify_all();
        for (auto& w : workers_) w.join();
    }

private:
    vector<thread>         workers_;
    queue<function<void()>> tasks_;
    mutex                  mutex_;
    condition_variable     cv_;
    bool                   stop_;
};

void program7_thread_pool() {
    cout << "\n=== Thread Pool ===\n";

    ThreadPool pool(4);

    // Submit tasks and collect futures
    vector<future<int>> results;
    for (int i = 0; i < 8; i++) {
        results.push_back(pool.submit([i]{
            this_thread::sleep_for(10ms);
            return i * i;
        }));
    }

    cout << "  Results: ";
    for (auto& f : results) cout << f.get() << " ";
    cout << "\n";

    // Submit different return types
    auto strFut = pool.submit([]{ return string("hello from pool"); });
    cout << "  String task: " << strFut.get() << "\n";

    // Exception in pool task
    auto errFut = pool.submit([]() -> int {
        throw runtime_error("task failed!");
    });
    try {
        errFut.get();
    } catch (const runtime_error& e) {
        cout << "  Pool task exception: " << e.what() << "\n";
    }
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: What is a race condition?
      → Two threads access shared data with ≥1 writing without synchronization.
        Result is undefined behavior — program may produce wrong output,
        crash, or appear to work by chance. Prevention: mutex or atomic.

  Q2: lock_guard vs unique_lock?
      → lock_guard: RAII only. Cannot unlock manually, not movable.
        unique_lock: RAII + manual lock/unlock + try_lock + movable.
        Use lock_guard when you just need RAII; unique_lock with
        condition_variable (requires unlock inside wait) or timed locks.

  Q3: Why always use predicate form of cv.wait()?
      → cv.wait(lock) can spuriously wake up (no reason, OS behavior).
        cv.wait(lock, pred) loops: while (!pred()) wait(lock);
        Predicate protects against spurious wakeups AND missed notifications.

  Q4: When to use atomic vs mutex?
      → atomic: lock-free, cheapest. For simple types (int, bool, ptr).
          Only for single variables; no complex invariants.
        mutex: for protecting compound state (multiple variables, containers).
          More expensive but handles any complexity.

  Q5: What is the difference between launch::async and launch::deferred?
      → async: starts new thread immediately. get() waits for completion.
        deferred: lazy — function runs only when get() or wait() is called,
                  in the caller's thread. No new thread created.

  Q6: What is memory_order_relaxed vs seq_cst?
      → relaxed: no ordering guarantees between threads. Fastest.
          OK for independent counters you only read at program end.
        seq_cst: all seq_cst operations are totally ordered globally.
          Slowest but safest. The default for atomic operations.
        acquire/release: commonly used pair for producer-consumer sync
          without full sequential consistency overhead.
*/

int main() {
    ios_base::sync_with_stdio(false);

    cout << "=========================================\n";
    cout << "  TOPIC 27: MULTITHREADING & CONCURRENCY \n";
    cout << "=========================================\n";

    program1_thread_basics();
    program2_mutex();
    program3_condition_variable();
    program4_atomic();
    program5_futures();
    program6_rwlock();
    program7_thread_pool();

    return 0;
}
