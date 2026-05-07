/*
===============================================================================
  TOPIC 20: STL — STACK, QUEUE & PRIORITY_QUEUE
  Folder: 20_STL_Stack_Queue/
===============================================================================

  THEORY:
  ─────────────────────────────────────────────────────────────────
  CONTAINER ADAPTORS: wrap an underlying container to restrict interface.

  std::stack<T>          — LIFO (Last In, First Out)
  std::queue<T>          — FIFO (First In, First Out)
  std::priority_queue<T> — Max-heap by default

  These are ADAPTORS — they use an underlying container
  (default: deque for stack/queue, vector for priority_queue).

  STD::STACK<T>:
  API: push(x), pop(), top(), empty(), size()
  Default underlying: std::deque<T> (or specify: stack<T, vector<T>>)
  
  STD::QUEUE<T>:
  API: push(x), pop(), front(), back(), empty(), size()
  Default underlying: std::deque<T>
  
  STD::PRIORITY_QUEUE<T>:
  Default: MAX-heap (largest element on top)
  API: push(x), pop(), top(), empty(), size()
  Custom comparator: priority_queue<T, vector<T>, greater<T>> → MIN-heap
  
  HEAP PROPERTY:
  In a max-heap: parent ≥ children (for all nodes)
  push: O(log N) — insert at end, bubble up
  pop:  O(log N) — remove top, bubble down (heapify)
  top:  O(1)     — peek at root

  UNDERLYING CONTAINERS:
  ┌──────────────────┬───────────────────────────────────────────┐
  │ Adaptor          │ Default Container  │ Alternative          │
  ├──────────────────┼────────────────────┼──────────────────────┤
  │ stack            │ deque              │ vector, list         │
  │ queue            │ deque              │ list                 │
  │ priority_queue   │ vector             │ deque                │
  └──────────────────┴────────────────────┴──────────────────────┘

  THREAD-SAFETY: None of these are thread-safe. Use mutexes for concurrent.

===============================================================================
*/

#include <iostream>
#include <stack>
#include <queue>
#include <vector>
#include <string>
#include <functional>
using namespace std;

// ─────────────────────────────────────────────
//  PROGRAM 1 (BASIC): stack — Core API
// ─────────────────────────────────────────────
void program1_stack_basics() {
    cout << "=== stack (LIFO) ===\n";

    stack<int> st;

    // Push
    for (int i = 1; i <= 5; i++) {
        st.push(i * 10);
        cout << "  push(" << i * 10 << ") → top=" << st.top() << " size=" << st.size() << "\n";
    }

    // Pop
    cout << "Popping:\n";
    while (!st.empty()) {
        cout << "  top=" << st.top() << " → pop\n";
        st.pop();
    }

    // stack<T, Container> — specify underlying container
    stack<string, vector<string>> strStack;  // uses vector internally
    strStack.push("first");
    strStack.push("second");
    strStack.push("third");
    cout << "String stack top: " << strStack.top() << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 2 (MEDIUM): Balanced Parentheses using stack
// ─────────────────────────────────────────────
/*
   Classic stack application: matching brackets.
   No DSA flavor here — pure C++ STL stack usage demonstration.
*/
bool isBalanced(const string& s) {
    stack<char> st;
    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') {
            st.push(c);
        } else if (c == ')' || c == ']' || c == '}') {
            if (st.empty()) return false;
            char top = st.top(); st.pop();
            if ((c == ')' && top != '(') ||
                (c == ']' && top != '[') ||
                (c == '}' && top != '{')) return false;
        }
    }
    return st.empty();
}

// Evaluate arithmetic expression using stack (simplified integer)
int precedence(char op) {
    return (op == '*' || op == '/') ? 2 : 1;
}
int applyOp(int a, int b, char op) {
    switch(op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return b != 0 ? a / b : 0;
    }
    return 0;
}
int evaluate(const string& expr) {
    stack<int>  vals;
    stack<char> ops;
    for (size_t i = 0; i < expr.size(); i++) {
        if (expr[i] == ' ') continue;
        if (isdigit(expr[i])) {
            int num = 0;
            while (i < expr.size() && isdigit(expr[i])) num = num * 10 + (expr[i++] - '0');
            i--;
            vals.push(num);
        } else if (expr[i] == '(') {
            ops.push(expr[i]);
        } else if (expr[i] == ')') {
            while (ops.top() != '(') {
                int b = vals.top(); vals.pop();
                int a = vals.top(); vals.pop();
                char op = ops.top(); ops.pop();
                vals.push(applyOp(a, b, op));
            }
            ops.pop();
        } else if (expr[i] == '+' || expr[i] == '-' || expr[i] == '*' || expr[i] == '/') {
            while (!ops.empty() && ops.top() != '(' && precedence(ops.top()) >= precedence(expr[i])) {
                int b = vals.top(); vals.pop();
                int a = vals.top(); vals.pop();
                char op = ops.top(); ops.pop();
                vals.push(applyOp(a, b, op));
            }
            ops.push(expr[i]);
        }
    }
    while (!ops.empty()) {
        int b = vals.top(); vals.pop();
        int a = vals.top(); vals.pop();
        char op = ops.top(); ops.pop();
        vals.push(applyOp(a, b, op));
    }
    return vals.top();
}

void program2_stack_applications() {
    cout << "\n=== stack Applications ===\n";

    vector<string> tests = {
        "()[]{}",
        "([{}])",
        "([)]",
        "{[",
        "",
    };
    for (auto& t : tests) {
        cout << "  \"" << t << "\" → " << (isBalanced(t) ? "balanced" : "NOT balanced") << "\n";
    }

    vector<string> exprs = {"3 + 5", "10 - 3 * 2", "(10 - 3) * 2", "2 * (3 + 4) - 1"};
    cout << "Expression evaluation:\n";
    for (auto& e : exprs) {
        cout << "  \"" << e << "\" = " << evaluate(e) << "\n";
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 3 (BASIC): queue — Core API
// ─────────────────────────────────────────────
void program3_queue_basics() {
    cout << "\n=== queue (FIFO) ===\n";

    queue<string> q;
    q.push("Request-A");
    q.push("Request-B");
    q.push("Request-C");
    q.push("Request-D");

    cout << "  Queue size=" << q.size() << " front=" << q.front() << " back=" << q.back() << "\n";

    cout << "Processing requests:\n";
    while (!q.empty()) {
        cout << "  Processing: " << q.front() << "\n";
        q.pop();
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 4 (MEDIUM): queue as Task Scheduler
// ─────────────────────────────────────────────
struct Task {
    int    id;
    string name;
    int    duration;  // ms
};

void program4_task_queue() {
    cout << "\n=== Queue: Task Scheduler Simulation ===\n";

    queue<Task> taskQueue;
    taskQueue.push({1, "Parse request",    10});
    taskQueue.push({2, "Validate input",    5});
    taskQueue.push({3, "Query database",   20});
    taskQueue.push({4, "Format response",   8});
    taskQueue.push({5, "Send response",     3});

    int currentTime = 0;
    cout << "Task execution:\n";
    while (!taskQueue.empty()) {
        Task t = taskQueue.front();
        taskQueue.pop();
        cout << "  t=" << currentTime << "ms | Task[" << t.id << "] "
             << t.name << " (+" << t.duration << "ms)\n";
        currentTime += t.duration;
    }
    cout << "  Total time: " << currentTime << "ms\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 5 (MEDIUM): priority_queue — Max-Heap & Min-Heap
// ─────────────────────────────────────────────
void program5_priority_queue() {
    cout << "\n=== priority_queue (Heap) ===\n";

    // Default: MAX-heap
    priority_queue<int> maxHeap;
    for (int x : {3, 1, 4, 1, 5, 9, 2, 6}) maxHeap.push(x);

    cout << "Max-heap (top=max):\n";
    while (!maxHeap.empty()) {
        cout << "  " << maxHeap.top() << " ";
        maxHeap.pop();
    }
    cout << "\n";

    // MIN-heap: use greater<int> as comparator
    priority_queue<int, vector<int>, greater<int>> minHeap;
    for (int x : {3, 1, 4, 1, 5, 9, 2, 6}) minHeap.push(x);

    cout << "Min-heap (top=min):\n";
    while (!minHeap.empty()) {
        cout << "  " << minHeap.top() << " ";
        minHeap.pop();
    }
    cout << "\n";
}

// ─────────────────────────────────────────────
//  PROGRAM 6 (HARD): priority_queue with Custom Objects
// ─────────────────────────────────────────────
struct Job {
    int    priority;
    string name;
    int    estimatedMs;

    // Comparator: higher priority number = runs first
    bool operator<(const Job& other) const {
        return priority < other.priority;  // lower value = worse priority
    }
};

void program6_pq_custom() {
    cout << "\n=== priority_queue with Custom Objects ===\n";

    priority_queue<Job> jobQueue;  // uses Job::operator<
    jobQueue.push({3, "Reindex database",     500});
    jobQueue.push({9, "Send alert email",      50});
    jobQueue.push({5, "Generate report",      200});
    jobQueue.push({9, "Notify on-call team",   80});
    jobQueue.push({1, "Archive old logs",    1000});
    jobQueue.push({7, "Backup database",      300});

    cout << "Executing jobs (by priority, highest first):\n";
    int t = 0;
    while (!jobQueue.empty()) {
        auto& j = jobQueue.top();
        cout << "  [P" << j.priority << "] " << j.name
             << " (" << j.estimatedMs << "ms)\n";
        t += j.estimatedMs;
        jobQueue.pop();
    }
    cout << "  Total: " << t << "ms\n";

    // Lambda comparator version
    auto cmp = [](const Job& a, const Job& b) {
        return a.estimatedMs > b.estimatedMs;  // shortest job first
    };
    priority_queue<Job, vector<Job>, decltype(cmp)> sjf(cmp);
    sjf.push({3, "Task A", 100});
    sjf.push({3, "Task B",  40});
    sjf.push({3, "Task C", 200});
    sjf.push({3, "Task D",  10});

    cout << "\nShortest Job First:\n";
    while (!sjf.empty()) {
        cout << "  " << sjf.top().name << " (" << sjf.top().estimatedMs << "ms)\n";
        sjf.pop();
    }
}

// ─────────────────────────────────────────────
//  PROGRAM 7 (GOOGLE LEVEL): Message Bus (queue with producer/consumer)
// ─────────────────────────────────────────────
/*
   Simple message bus using queue to decouple producers and consumers.
   Real systems (Kafka, RabbitMQ) are built on this principle.
*/
class MessageBus {
public:
    struct Message {
        string topic;
        string data;
        int    timestamp;
    };

    void publish(const string& topic, const string& data, int ts) {
        messages_.push({topic, data, ts});
        cout << "  [PUBLISH] topic=" << topic << " data=\"" << data << "\"\n";
    }

    bool consume(const string& topic, Message& out) {
        // Scan queue for matching topic (simplified)
        queue<Message> temp;
        bool found = false;
        while (!messages_.empty()) {
            auto msg = messages_.front(); messages_.pop();
            if (!found && msg.topic == topic) {
                out = msg;
                found = true;
            } else {
                temp.push(msg);
            }
        }
        messages_ = move(temp);
        return found;
    }

    int pending() const { return messages_.size(); }

private:
    queue<Message> messages_;
};

void program7_message_bus() {
    cout << "\n=== Simple Message Bus ===\n";

    MessageBus bus;
    bus.publish("user.signup",  R"({"email":"alice@google.com"})", 1000);
    bus.publish("order.created",R"({"orderId":101})",              1001);
    bus.publish("user.signup",  R"({"email":"bob@google.com"})",   1002);
    bus.publish("email.sent",   R"({"to":"alice@google.com"})",    1003);

    cout << "  Pending messages: " << bus.pending() << "\n";

    MessageBus::Message msg;
    while (bus.consume("user.signup", msg)) {
        cout << "  [CONSUME] user.signup: " << msg.data << "\n";
    }
    while (bus.consume("order.created", msg)) {
        cout << "  [CONSUME] order.created: " << msg.data << "\n";
    }
    cout << "  Remaining: " << bus.pending() << "\n";
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: What is the difference between stack, queue, and priority_queue?
      → stack: LIFO. Access only top. push/pop from same end.
        queue: FIFO. push back, access/pop front.
        priority_queue: always gives the highest-priority element first (max-heap).

  Q2: How do you make a min-heap using priority_queue?
      → priority_queue<int, vector<int>, greater<int>> minHeap;

  Q3: What is the underlying container for each adaptor?
      → stack/queue default: deque. priority_queue default: vector.
        Can change: stack<int, vector<int>>.

  Q4: What is the time complexity of push/pop in priority_queue?
      → push: O(log N) — insert and bubble up.
        pop:  O(log N) — remove top and heapify.
        top:  O(1)     — just return reference to first element.

  Q5: Can you iterate over a stack or queue?
      → No — they do NOT have begin()/end() iterators by design.
        They are restricted interfaces. Use vector or deque directly for iteration.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=========================================\n";
    cout << "  TOPIC 20: STL — STACK, QUEUE, PQ       \n";
    cout << "=========================================\n";

    program1_stack_basics();
    program2_stack_applications();
    program3_queue_basics();
    program4_task_queue();
    program5_priority_queue();
    program6_pq_custom();
    program7_message_bus();

    return 0;
}
