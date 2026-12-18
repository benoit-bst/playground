/*
Goal: Implement a binary min-heap with insertion and minimum extraction.
Example: build from [5, 1, 4], push(0); repeated pop() -> 0, 1, 4, 5.

What this container is:
  A priority queue exposes the smallest value, not insertion order and not a
  fully sorted array. A complete binary tree fits compactly inside a vector.

Operations and complexity:
  peek(), size(), empty(): O(1).
  push(value): amortized O(log(n + 1)); worst O(n) on vector reallocation.
  pop(): O(log(n + 1)); construction from a span: O(n), not O(n log n).
  Storage: O(n); sifting uses O(1) extra space.

Invariants and implementation:
  Parent (i - 1) / 2 has value <= children 2*i + 1 and 2*i + 2.
  Push appends and sifts upward. Pop replaces the root with the last element
  and sifts downward through the smaller child. Bottom-up construction starts
  at the final internal node; most nodes are near leaves, giving O(n) work.

Contract and pitfalls:
  Duplicates and all int values are supported. peek()/pop() on empty return
  nullopt, never a magic value. Input spans are copied; caller data is unchanged.
  No stable ordering is promised between equal values. Returned values are copies.

When to use / STL alternative:
  Repeatedly process the next smallest task/event. std::priority_queue defaults
  to a max-heap; use greater<int> for a min-heap. Here sifting is implemented
  explicitly rather than hidden behind make_heap/push_heap/pop_heap.
  Follow-up: support decrease-key with an index map, or custom comparators.

Compile (from this directory): g++ -std=c++20 binary_min_heap.cc -o /tmp/binary_min_heap
Run: /tmp/binary_min_heap
*/
#include <bits/stdc++.h>
using namespace std;

class BinaryMinHeap {
    vector<int> values;

    void sift_down(size_t parent) {
        while (parent < values.size() / 2) {
            size_t child = 2 * parent + 1;
            if (child + 1 < values.size() && values[child + 1] < values[child]) ++child;
            if (values[parent] <= values[child]) break;
            swap(values[parent], values[child]);
            parent = child;
        }
    }

public:
    explicit BinaryMinHeap(span<const int> input = {}) : values(input.begin(), input.end()) {
        for (size_t parent = values.size() / 2; parent > 0; --parent) sift_down(parent - 1);
    }

    size_t size() const { return values.size(); }
    bool empty() const { return values.empty(); }

    optional<int> peek() const {
        if (empty()) return nullopt;
        return values.front();
    }

    void push(int value) {
        values.push_back(value);
        size_t child = values.size() - 1;
        while (child > 0) {
            const size_t parent = (child - 1) / 2;
            if (values[parent] <= values[child]) break;
            swap(values[parent], values[child]);
            child = parent;
        }
    }

    optional<int> pop() {
        if (empty()) return nullopt;
        const int result = values.front();
        values.front() = values.back();
        values.pop_back();
        if (!empty()) sift_down(0);
        return result;
    }
};

int main() {
    const array input{5, 1, 4};
    BinaryMinHeap heap(input);
    heap.push(0);
    while (const auto value = heap.pop()) cout << *value << ' ';
    cout << '\n'; // 0 1 4 5
    return 0;
}
