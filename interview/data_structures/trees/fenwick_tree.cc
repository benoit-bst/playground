/*
Goal: Maintain an integer array under point additions and answer prefix/range sums.
Example: [1, 2, 3, 4] -> prefix_sum(3) = 6, range_sum(1, 4) = 9;
         add(1, 5) makes [1, 7, 3, 4], so range_sum(1, 4) = 14.

What this container is:
  A Fenwick tree (Binary Indexed Tree) stores overlapping partial sums in O(n)
  space. It is smaller and simpler than a segment tree for additive queries.

Operations and complexity:
  Construction from a span: O(n). add(index, delta): O(log(n + 1)).
  prefix_sum(end), range_sum(begin, end): O(log(n + 1)).
  size(): O(1). Storage: O(n). Empty valid ranges sum to 0.

Invariants and implementation:
  Public indices are ZERO-based; internal storage is ONE-based.
  tree[i] covers the last lowbit(i) elements ending at internal index i.
  lowbit(i) = i & -i. Queries remove that bit; updates add it to visit ancestors.
  A range sum is prefix_sum(end) - prefix_sum(begin); this needs subtraction.

Contract and pitfalls:
  Ranges are half-open [begin, end); prefix_sum(end) means [0, end).
  Invalid indices, reversed ranges or end > size throw out_of_range.
  add changes an element BY delta; it does not assign a replacement value.
  Empty input is supported. Input length fits int. Negative values/deltas are
  allowed; all stored/queried sums and update intermediates must fit long long.
  Input spans are copied into owned storage. Copying is independent.

When to use / STL alternative:
  Dynamic frequency counts and range sums. A static prefix-sum vector queries
  in O(1), but updating it costs O(n). STL has no Fenwick tree.
  Follow-up: order statistics for nonnegative frequencies, or range additions.
  A standard Fenwick sum tree does not directly support arbitrary range minima.

Compile (from this directory): g++ -std=c++20 fenwick_tree.cc -o /tmp/fenwick_tree
Run: /tmp/fenwick_tree
*/
#include <bits/stdc++.h>
using namespace std;

class FenwickTree {
    vector<long long> tree;

public:
    explicit FenwickTree(span<const int> values) : tree(values.size() + 1, 0) {
        for (size_t index = 1; index < tree.size(); ++index) {
            tree[index] += values[index - 1];
            const size_t parent = index + (index & -index);
            if (parent < tree.size()) tree[parent] += tree[index];
        }
    }

    size_t size() const { return tree.size() - 1; }

    void add(size_t index, int delta) {
        if (index >= size()) throw out_of_range("invalid Fenwick index");
        for (++index; index < tree.size(); index += index & -index) tree[index] += delta;
    }

    long long prefix_sum(size_t end) const {
        if (end > size()) throw out_of_range("invalid Fenwick prefix endpoint");
        long long total = 0;
        for (size_t index = end; index > 0; index -= index & -index) total += tree[index];
        return total;
    }

    long long range_sum(size_t begin, size_t end) const {
        if (begin > end || end > size()) throw out_of_range("invalid Fenwick range");
        return prefix_sum(end) - prefix_sum(begin);
    }
};

int main() {
    const array values{1, 2, 3, 4};
    FenwickTree sums(values);
    cout << sums.prefix_sum(3) << ' ' << sums.range_sum(1, 4) << '\n'; // 6 9
    sums.add(1, 5);
    cout << sums.range_sum(1, 4) << '\n'; // 14
    return 0;
}
