/*
Goal: Implement a fixed-capacity FIFO queue with a circular array.
Example: capacity 3; push(10), push(20), push(30), pop() -> 10,
         push(40) wraps around; remaining FIFO order is [20, 30, 40].

What this container is:
  A ring buffer reuses slots at the beginning after consuming older elements.
  FIFO means the first value inserted is the first removed; it is not a stack.

Operations and complexity:
  push(value) -> bool: false when full; otherwise enqueue, O(1).
  pop()/front() -> optional<int>: nullopt when empty, O(1).
  size()/capacity()/empty()/full(): O(1).
  Construction: O(capacity), with O(capacity) storage; no operation reallocates.

Invariants and implementation:
  head is the next readable slot; count is the number of live elements.
  Insert at (head + count) % capacity and advance head modulo capacity on pop.
  Store count explicitly: head alone cannot distinguish full from empty.
  Values are never shifted. Unused array slots may contain stale integers.

Contract and pitfalls:
  Negative capacity throws invalid_argument. Capacity 0 is both full and empty;
  push fails and reads return nullopt without performing modulo zero.
  Full pushes never overwrite unread data. All int values are valid.
  Copying preserves FIFO order in an independent buffer; rvalues also copy.
  This single-threaded exercise is NOT a lock-free producer/consumer queue.

When to use / STL alternative:
  Bounded work queues, streaming buffers, and backpressure. std::queue usually
  uses a growing deque; it does not provide a fixed-capacity overflow policy.
  Follow-up: add overwrite-oldest mode or support arbitrary element types.

Compile (from this directory): g++ -std=c++20 circular_queue.cc -o /tmp/circular_queue
Run: /tmp/circular_queue
*/
#include <bits/stdc++.h>
using namespace std;

class CircularQueue {
    vector<int> buffer;
    size_t head = 0;
    size_t count = 0;

public:
    explicit CircularQueue(int capacity) {
        if (capacity < 0) throw invalid_argument("negative queue capacity");
        buffer.resize(static_cast<size_t>(capacity));
    }
    CircularQueue(const CircularQueue&) = default;
    CircularQueue& operator=(const CircularQueue&) = default;

    size_t size() const { return count; }
    size_t capacity() const { return buffer.size(); }
    bool empty() const { return count == 0; }
    bool full() const { return count == buffer.size(); }

    bool push(int value) {
        if (full()) return false;
        buffer[(head + count) % buffer.size()] = value;
        ++count;
        return true;
    }

    optional<int> front() const {
        if (empty()) return nullopt;
        return buffer[head];
    }

    optional<int> pop() {
        if (empty()) return nullopt;
        const int value = buffer[head];
        head = (head + 1) % buffer.size();
        --count;
        return value;
    }
};

int main() {
    CircularQueue queue(3);
    queue.push(10);
    queue.push(20);
    queue.push(30);
    cout << *queue.pop() << '\n'; // 10
    queue.push(40);
    while (const auto value = queue.pop()) cout << *value << ' ';
    cout << '\n'; // 20 30 40
    return 0;
}
