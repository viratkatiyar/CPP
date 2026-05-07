/*
===============================================================================
  TOPIC 27 – FILE 2: CONCURRENCY PATTERNS & HARD PROBLEMS
  27_Multithreading_Concurrency/concurrency_patterns.cpp
===============================================================================

  COVERS:
  - Spin lock (atomic_flag based, lock-free)
  - Semaphore (counting, binary) — C++20 std::counting_semaphore
  - Barrier / Latch — C++20 std::barrier, std::latch
  - Read-Copy-Update (RCU) pattern overview
  - Dining Philosophers (deadlock demo + solution)
  - Producer-Consumer with bounded buffer
  - Active Object pattern (async method calls)
===============================================================================
*/

#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <semaphore>    // C++20
#include <latch>        // C++20
#include <barrier>      // C++20
#include <future>       // packaged_task, future, promise
#include <vector>
#include <queue>
#include <functional>
#include <string>
#include <chrono>
#include <numeric>
#include <sstream>
#include <stdexcept>
using namespace std;
using namespace std::chrono_literals;

// ─────────────────────────────────────────────
//  1. Spin Lock — Lock-Free using atomic_flag
// ─────────────────────────────────────────────
/*
  THEORY:
  A spin lock uses CAS (compare-and-swap) in a busy loop.
  Advantages: very low latency for SHORT critical sections (< 1 µs).
  Disadvantages: wastes CPU if lock is held for long.
  Rule: use spin lock ONLY when the lock duration is < a context switch (~1µs).
  CPU hint: _mm_pause() / __builtin_ia32_pause() reduces power during spin.
*/
class SpinLock {
public:
    void lock() noexcept {
        while (flag_.test_and_set(memory_order_acquire)) {
            // CPU hint: don't burn the pipeline during spin
            this_thread::yield();  // portable alternative to _mm_pause
        }
    }

    void unlock() noexcept {
        flag_.clear(memory_order_release);
    }

    // RAII adapter
    struct Guard {
        explicit Guard(SpinLock& sl) : sl_(sl) { sl_.lock(); }
        ~Guard() { sl_.unlock(); }
        SpinLock& sl_;
    };

private:
    atomic_flag flag_ = ATOMIC_FLAG_INIT;
};

void program1_spinlock() {
    cout << "=== Spin Lock (atomic_flag CAS) ===\n";

    SpinLock spin;
    atomic<long> counter{0};

    auto work = [&](int n) {
        for (int i = 0; i < n; i++) {
            SpinLock::Guard g(spin);
            ++counter;
        }
    };

    const int N = 10000, THREADS = 4;
    vector<thread> ts;
    for (int i = 0; i < THREADS; i++) ts.emplace_back(work, N);
    for (auto& t : ts) t.join();

    cout << "  Expected=" << (long)N*THREADS
         << " Got=" << counter.load()
         << (counter == (long)N*THREADS ? "  ✓" : "  ✗") << "\n";
}

// ─────────────────────────────────────────────
//  2. C++20 Semaphore & Latch
// ─────────────────────────────────────────────
/*
  THEORY:
  std::counting_semaphore<Max>: resource pool with count tracking.
    acquire(): blocks if count==0, then decrements.
    release(n): increments by n, wakes waiters.
  std::binary_semaphore: semaphore with max=1 (like mutex but no ownership).

  std::latch: single-use countdown counter.
    count_down(n): decrement. wait(): block until count==0.
    Unlike barrier, latch cannot be reset.

  std::barrier: reusable latch with optional completion callback.
    arrive_and_wait(): decrement + block until all arrive.
    After last arrive: run completion function, reset count.
*/
void program2_semaphore_latch() {
    cout << "\n=== C++20 Semaphore & Latch ===\n";

    // Counting semaphore: limit concurrent DB connections
    cout << "  -- counting_semaphore (max 3 connections) --\n";
    counting_semaphore<3> dbPool(3);   // 3 available slots
    atomic<int> activeConns{0};

    auto useDB = [&](int id) {
        dbPool.acquire();  // blocks if all 3 in use
        ++activeConns;
        cout << "  [Thread " << id << "] connected (active=" << activeConns.load() << ")\n";
        this_thread::sleep_for(20ms);
        cout << "  [Thread " << id << "] disconnecting\n";
        --activeConns;
        dbPool.release();  // return slot
    };

    vector<thread> ts;
    for (int i = 1; i <= 6; i++) ts.emplace_back(useDB, i);
    for (auto& t : ts) t.join();
    cout << "  Final active connections: " << activeConns.load() << "\n";

    // Latch: wait for all worker threads to be ready
    cout << "\n  -- std::latch (startup synchronization) --\n";
    const int WORKERS = 4;
    latch ready(WORKERS);

    auto worker = [&](int id) {
        this_thread::sleep_for(chrono::milliseconds(10 * id));
        cout << "  [Worker " << id << "] initialized\n";
        ready.count_down();   // signal ready
        ready.wait();          // wait for all
        cout << "  [Worker " << id << "] all ready — starting work\n";
    };

    vector<thread> wts;
    for (int i = 1; i <= WORKERS; i++) wts.emplace_back(worker, i);
    for (auto& t : wts) t.join();

    // Barrier: parallel phases with synchronization
    cout << "\n  -- std::barrier (phased computation) --\n";
    const int TASKS = 3;
    vector<int> data(TASKS, 0);
    mutex printMx;

    barrier sync(TASKS, [&]{
        // Completion callback runs after each phase (in one thread)
        int sum = 0;
        for (int x : data) sum += x;
        lock_guard<mutex> lk(printMx);
        cout << "  [Barrier] Phase complete. Sum=" << sum << "\n";
    });

    auto phaseWorker = [&](int id) {
        for (int phase = 1; phase <= 3; phase++) {
            data[id] = id * phase * 10;
            this_thread::sleep_for(5ms);
            sync.arrive_and_wait();   // sync after each phase
        }
    };

    vector<thread> bts;
    for (int i = 0; i < TASKS; i++) bts.emplace_back(phaseWorker, i);
    for (auto& t : bts) t.join();
}

// ─────────────────────────────────────────────
//  3. Dining Philosophers — Deadlock Demo & Solution
// ─────────────────────────────────────────────
/*
  THEORY:
  N philosophers sit around a table. N forks between them.
  Each needs TWO forks to eat. Classic deadlock scenario:
    Deadlock: all pick up left fork, then wait for right. → Circular wait.

  Solutions:
  1. Resource ordering: always pick lower-numbered fork first.
  2. Arbitrator: only N-1 philosophers can sit (start eating) at once.
  3. std::scoped_lock (C++17): atomically acquires multiple mutexes.
*/
void program3_dining_philosophers() {
    cout << "\n=== Dining Philosophers (deadlock-free) ===\n";
    const int N = 5;
    vector<mutex> forks(N);
    atomic<int>   eating{0};

    auto philosopher = [&](int id) {
        int left  = id;
        int right = (id + 1) % N;

        // SOLUTION: always acquire lower index first (resource ordering)
        int first  = min(left, right);
        int second = max(left, right);

        for (int meal = 0; meal < 2; meal++) {
            // Think
            this_thread::sleep_for(chrono::milliseconds(5 * (id + 1)));

            // Pick up forks (ordered to avoid deadlock)
            scoped_lock<mutex, mutex> guard(forks[first], forks[second]);
            ++eating;
            cout << "  [Phil " << id << "] eating meal " << (meal+1)
                 << " (forks " << first << "," << second
                 << ") simultaneously eating=" << eating.load() << "\n";
            this_thread::sleep_for(10ms);
            --eating;
        }
        cout << "  [Phil " << id << "] done\n";
    };

    vector<thread> ts;
    for (int i = 0; i < N; i++) ts.emplace_back(philosopher, i);
    for (auto& t : ts) t.join();
    cout << "  All philosophers finished (no deadlock!)\n";
}

// ─────────────────────────────────────────────
//  4. Bounded Buffer (Producer-Consumer with Capacity Limit)
// ─────────────────────────────────────────────
/*
  THEORY:
  A bounded buffer (circular buffer) with fixed capacity N.
  If full: producers block. If empty: consumers block.
  Implements backpressure — prevents producers from overwhelming consumers.
  Classic solution: two semaphores (spaces, items) + mutex.
*/
template<typename T, size_t Capacity>
class BoundedBuffer {
public:
    BoundedBuffer()
        : spaces_(Capacity)   // initially Capacity empty slots
        , items_(0)           // initially 0 items
    {}

    void push(T val) {
        spaces_.acquire();  // wait for empty slot
        {
            lock_guard<mutex> lk(mx_);
            buf_.push(move(val));
        }
        items_.release();   // signal new item
    }

    T pop() {
        items_.acquire();   // wait for item
        T val;
        {
            lock_guard<mutex> lk(mx_);
            val = move(buf_.front());
            buf_.pop();
        }
        spaces_.release();  // signal empty slot
        return val;
    }

    size_t size() const {
        lock_guard<mutex> lk(mx_);
        return buf_.size();
    }

private:
    counting_semaphore<Capacity> spaces_;
    counting_semaphore<Capacity> items_;
    mutable mutex                mx_;
    queue<T>                     buf_;
};

void program4_bounded_buffer() {
    cout << "\n=== Bounded Buffer (Producer-Consumer) ===\n";

    BoundedBuffer<int, 3> buf;  // max 3 items at once
    atomic<bool> done{false};
    mutex printMx;

    auto producer = [&]() {
        for (int i = 1; i <= 10; i++) {
            buf.push(i);
            lock_guard<mutex> lk(printMx);
            cout << "  [Producer] pushed " << i
                 << " (buf size~" << buf.size() << ")\n";
            this_thread::sleep_for(8ms);
        }
        done.store(true);
    };

    auto consumer = [&](int id) {
        while (true) {
            if (done && buf.size() == 0) break;
            // Try to pop — in practice use a sentinel value or latch for shutdown
            try {
                // For demo: we use timed approach
                this_thread::sleep_for(12ms);
                if (buf.size() > 0) {
                    int val = buf.pop();
                    lock_guard<mutex> lk(printMx);
                    cout << "  [Consumer " << id << "] got " << val << "\n";
                }
            } catch (...) {}
            if (done && buf.size() == 0) break;
        }
    };

    thread prod(producer);
    thread cons1(consumer, 1);
    thread cons2(consumer, 2);

    prod.join();
    this_thread::sleep_for(200ms);  // let consumers drain
    cons1.join();
    cons2.join();
    cout << "  Done. Remaining in buffer: " << buf.size() << "\n";
}

// ─────────────────────────────────────────────
//  5. Active Object Pattern (Async Method Calls)
// ─────────────────────────────────────────────
/*
  THEORY:
  Active Object: method calls are queued and executed by a dedicated thread.
  - Decouples method invocation from method execution.
  - Thread-safe by design (all mutations happen in one thread).
  - Returns future for async results.
  Used in: message queues, async services, GUI event loops.
*/
class ActiveObject {
public:
    ActiveObject() : running_(true), worker_([this]{ workerLoop(); }) {}

    ~ActiveObject() {
        {
            lock_guard<mutex> lk(mx_);
            running_ = false;
        }
        cv_.notify_one();
        worker_.join();
    }

    future<string> processAsync(const string& input) {
        auto pkg = make_shared<packaged_task<string()>>(
            [input]{ return "Processed[" + input + "]"; }
        );
        auto fut = pkg->get_future();
        {
            lock_guard<mutex> lk(mx_);
            queue_.push([pkg]{ (*pkg)(); });
        }
        cv_.notify_one();
        return fut;
    }

    future<int> computeAsync(int a, int b) {
        auto pkg = make_shared<packaged_task<int()>>(
            [a, b]{ this_thread::sleep_for(5ms); return a + b; }
        );
        auto fut = pkg->get_future();
        {
            lock_guard<mutex> lk(mx_);
            queue_.push([pkg]{ (*pkg)(); });
        }
        cv_.notify_one();
        return fut;
    }

private:
    void workerLoop() {
        while (true) {
            function<void()> task;
            {
                unique_lock<mutex> lk(mx_);
                cv_.wait(lk, [this]{ return !queue_.empty() || !running_; });
                if (!running_ && queue_.empty()) return;
                task = move(queue_.front());
                queue_.pop();
            }
            task();
        }
    }

    bool                     running_;
    queue<function<void()>>  queue_;
    mutex                    mx_;
    condition_variable       cv_;
    thread                   worker_;
};

void program5_active_object() {
    cout << "\n=== Active Object Pattern ===\n";

    ActiveObject ao;

    // Fire off async calls
    auto f1 = ao.processAsync("hello");
    auto f2 = ao.computeAsync(10, 32);
    auto f3 = ao.processAsync("world");
    auto f4 = ao.computeAsync(100, 200);

    // Do work while active object processes
    cout << "  [main] Doing other work...\n";
    this_thread::sleep_for(2ms);

    // Collect results
    cout << "  result1: " << f1.get() << "\n";
    cout << "  result2: " << f2.get() << "\n";
    cout << "  result3: " << f3.get() << "\n";
    cout << "  result4: " << f4.get() << "\n";
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: What is the difference between a mutex and a semaphore?
      → Mutex: ownership-based. Only the LOCKING thread can unlock.
          For protecting critical sections with exclusive access.
        Semaphore: signaling-based. ANY thread can release it.
          For resource counting, producer-consumer signaling.
          Binary semaphore ≈ mutex but without ownership semantics.

  Q2: What are the four Coffman conditions for deadlock?
      → 1. Mutual exclusion: resource cannot be shared
        2. Hold and wait: hold one, wait for another
        3. No preemption: resources can't be forcibly taken
        4. Circular wait: T1 waits for T2, T2 waits for T1, ...
        Break ANY ONE condition to prevent deadlock.
        scoped_lock: prevents circular wait by ordering acquisitions.

  Q3: What is the ABA problem in lock-free programming?
      → Thread reads A. Another thread changes A→B→A. First thread's
        CAS succeeds thinking nothing changed, but intermediate state was B.
        Solution: use tagged pointers or ABA-safe algorithms
        (double-wide CAS, hazard pointers, epoch-based reclamation).

  Q4: What is std::latch vs std::barrier?
      → latch: single-use countdown. Once counter hits 0, done forever.
          count_down() + wait(). Use for one-time startup synchronization.
        barrier: reusable. After each "phase" (all arrive), resets.
          arrive_and_wait(). Use for iterative parallel algorithms.

  Q5: What is the Active Object pattern and why is it useful?
      → Decouples method invocation from execution.
        Calls are queued; executed by a dedicated thread.
        Benefits: thread-safe by design, async results via futures,
                  caller not blocked, natural backpressure via queue size.
*/

int main() {
    ios_base::sync_with_stdio(false);

    cout << "=====================================================\n";
    cout << "  TOPIC 27 FILE 2: CONCURRENCY PATTERNS             \n";
    cout << "  SpinLock, Semaphore, Latch, Barrier, Philosophers \n";
    cout << "=====================================================\n";

    program1_spinlock();
    program2_semaphore_latch();
    program3_dining_philosophers();
    program4_bounded_buffer();
    program5_active_object();

    return 0;
}
