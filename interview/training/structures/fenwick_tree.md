# Fenwick tree — Binary Indexed Tree

Support point additions and prefix/range sums using a compact array of partial sums.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Dynamic cumulative frequencies and inversion counting.
- Point updates with repeated range-sum queries.

**Choose something else:** Use static prefix sums when there are no updates; use a segment tree for more general associative summaries.

## Representation and guarantees

Internally use one-based indices. tree[i] stores the block ending at i of length lowbit(i) = i & -i. Queries remove that bit; updates add it to visit covering ancestors.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| Build from n values in this exercise | O(n) |
| Point add / prefix sum / range sum | O(log(n + 1)) |
| Storage | O(n) |

## Specifications and pitfalls

- Public indices are zero-based, and ranges are half-open [begin,end). prefix_sum(end) sums [0,end), not an inclusive endpoint.
- add(index,delta) adds a difference; assignment requires knowing and subtracting the previous value.
- The exercise validates indices/ranges with out_of_range. Empty prefix_sum(0) is valid; no update is valid on empty input.
- Negative values are allowed. All stored/queried sums and update intermediates must fit long long; input length fits int.
- Range sums use subtraction of prefixes. This structure is not a drop-in arbitrary range-minimum tree.

## Example

API example using the implementation in [fenwick_tree.cc](../../data_structures/trees/fenwick_tree.cc).
This is a usage fragment, not a standalone program; see [running examples](../README.md#running-examples).

```cpp
const std::array values{1, 2, 3, 4};
FenwickTree sums(values);
assert(sums.range_sum(1, 4) == 9);
sums.add(1, 5);
assert(sums.prefix_sum(3) == 11);
assert(sums.range_sum(1, 4) == 14);
```

## Practice

- [data_structures/trees/fenwick_tree.cc](../../data_structures/trees/fenwick_tree.cc)

## Interview checkpoint

**Why can a Fenwick tree answer sums without scanning the interval?**

**Short answer:** Each indexed entry covers a low-bit-sized block, so prefix sums and
point additions touch O(log n) blocks. Range sums subtract two prefixes; use a prefix
array for immutable data or a segment tree for more general aggregates.

## Acronyms

| Acronym | Meaning |
| --- | --- |
| API | Application Programming Interface — the contract exposed to callers. |
