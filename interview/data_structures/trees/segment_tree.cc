/*
Goal: Maintain an integer array under point assignment and answer range sums.
Example: [1, 2, 3, 4] -> range_sum(1, 4) = 9;
         set(1, 7) makes [1, 7, 3, 4], so range_sum(1, 4) = 14.

What this container is:
  A segment tree combines summaries of disjoint intervals. This version uses
  sum, whose associative operation and identity 0 also handle empty intervals.
  Other variants can store minima, maxima, or richer mergeable summaries.

Operations and complexity:
  Construction: O(n). set(index, value), range_sum(begin, end): O(log(n + 1)).
  size(): O(1). Storage: O(n), using 2*n slots; no power-of-two padding needed.

Invariants and implementation:
  Leaves are at offsets [n, 2*n); each internal entry sums its two children.
  Assignment changes a leaf and recomputes ancestors. For a query, move two
  boundaries upward; consume a left boundary when it is a right child and a
  right boundary when it excludes a right-side segment. Never double-count.
  For non-power-of-two n, not every internal node maps to a conventional
  contiguous interval, but this iterative query still combines the right leaves.

Contract and pitfalls:
  Public indices are zero-based; ranges are half-open [begin, end).
  Invalid indices, reversed ranges or end > size throw out_of_range.
  set assigns a NEW value, unlike FenwickTree::add, which adds a delta.
  Empty construction and range_sum(0, 0) are valid; no update is valid when empty.
  Input length fits int; values/assignments are int and sums use long long.
  Input spans are copied into owned storage. Copying is independent.

When to use / STL alternative:
  Dynamic range queries, especially when prefix subtraction is unavailable
  (for example range minima). A Fenwick tree is simpler for sums alone.
  STL has no segment tree. This version has point updates, NOT lazy propagation.
  Follow-up: add lazy range updates or parameterize the associative operation.

Compile (from this directory): g++ -std=c++20 segment_tree.cc -o /tmp/segment_tree
Run: /tmp/segment_tree
*/
#include <bits/stdc++.h>
using namespace std;

class SegmentTree {
    size_t length;
    vector<long long> tree;

public:
    explicit SegmentTree(span<const int> values)
        : length(values.size()), tree(2 * values.size(), 0) {
        for (size_t index = 0; index < length; ++index) tree[length + index] = values[index];
        for (size_t index = length; index > 1; --index) {
            const size_t parent = index - 1;
            tree[parent] = tree[2 * parent] + tree[2 * parent + 1];
        }
    }

    size_t size() const { return length; }

    void set(size_t index, int value) {
        if (index >= length) throw out_of_range("invalid segment-tree index");
        size_t position = length + index;
        tree[position] = value;
        while (position > 1) {
            position /= 2;
            tree[position] = tree[2 * position] + tree[2 * position + 1];
        }
    }

    long long range_sum(size_t begin, size_t end) const {
        if (begin > end || end > length) throw out_of_range("invalid segment-tree range");
        long long total = 0;
        for (begin += length, end += length; begin < end; begin /= 2, end /= 2) {
            if (begin % 2 == 1) total += tree[begin++];
            if (end % 2 == 1) total += tree[--end];
        }
        return total;
    }
};

int main() {
    const array values{1, 2, 3, 4};
    SegmentTree sums(values);
    cout << sums.range_sum(1, 4) << '\n'; // 9
    sums.set(1, 7);
    cout << sums.range_sum(1, 4) << '\n'; // 14
    return 0;
}
