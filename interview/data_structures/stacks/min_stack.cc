/*
Goal: Implement a stack that also returns its minimum in constant time.
Example: push(3), push(1), push(1), pop() -> 1; get_min() -> 1;
         pop() -> 1; get_min() -> 3.

What this container is:
  A LIFO stack: the last value pushed is the first removed. A normal stack
  cannot find its minimum in O(1) without maintaining additional information.

Operations and complexity:
  push(value): amortized O(1), worst O(n) if the vector reallocates.
  pop(), top(), get_min(), size(), empty(): O(1).
  Storage: O(n), including one saved minimum per entry.

Invariants and implementation:
  Each vector entry holds (value, minimum of every entry up to this one).
  On push, save min(value, previous minimum). On pop, remove both together.
  Repeated minima therefore survive until the final matching entry is popped.
  The explicit metadata avoids an O(n) scan and arithmetic-encoding overflow.

Contract and pitfalls:
  pop(), top(), and get_min() return nullopt on an empty stack.
  All int values, including INT_MIN, are valid; -1 is not an empty sentinel.
  Queries return values, not references that vector growth could invalidate.
  Copying creates an independent stack.

When to use / STL alternative:
  Constant-time minimum queries during stack processing and backtracking.
  std::stack supplies LIFO operations but no get_min(). A second minimum stack
  is another solution; duplicate minima must still be tracked correctly.
  Follow-up: support get_max(), or build a queue with constant-time minimum.

Compile (from this directory): g++ -std=c++20 min_stack.cc -o /tmp/min_stack
Run: /tmp/min_stack
*/
#include <bits/stdc++.h>
using namespace std;

class MinStack {
    vector<pair<int, int>> entries;

public:
    size_t size() const { return entries.size(); }
    bool empty() const { return entries.empty(); }

    void push(int value) {
        const int minimum = entries.empty() ? value : min(value, entries.back().second);
        entries.emplace_back(value, minimum);
    }

    optional<int> top() const {
        if (empty()) return nullopt;
        return entries.back().first;
    }

    optional<int> get_min() const {
        if (empty()) return nullopt;
        return entries.back().second;
    }

    optional<int> pop() {
        if (empty()) return nullopt;
        const int value = entries.back().first;
        entries.pop_back();
        return value;
    }
};

int main() {
    MinStack values;
    values.push(3);
    values.push(1);
    values.push(1);
    cout << *values.pop() << ' ' << *values.get_min() << '\n'; // 1 1
    values.pop();
    cout << *values.get_min() << '\n'; // 3
    return 0;
}
