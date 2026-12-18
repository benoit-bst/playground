# Segment tree

Maintain associative summaries of intervals under updates. The linked implementation supports sums and point assignment.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Dynamic range minimum/maximum/sum queries.
- More complex interval summaries that cannot be computed by subtracting prefixes.

**Choose something else:** Use Fenwick for simple sums with point additions; use static prefix sums for unchanging data.

## Representation and guarantees

Leaves store individual values and internal nodes combine child summaries. The iterative implementation uses 2*n slots, with leaves starting at n; no power-of-two padding is required.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| Build | O(n) |
| Point assignment / range query | O(log(n + 1)) |
| Storage | O(n) |

## Specifications and pitfalls

- Public ranges are half-open [begin,end); an empty sum is 0, the operation's identity.
- set(index,value) assigns a replacement, unlike FenwickTree::add. Invalid indices/ranges throw out_of_range.
- The exercise accepts int elements/assignments and int-sized input lengths, and stores sums in long long.
- For non-power-of-two input, some internal nodes in this compact layout do not correspond to conventional contiguous intervals; use the documented iterative query.
- Range updates need an additional design such as lazy propagation. Noncommutative operations also require preserving query-combination order.

## Example

API example using the implementation in [segment_tree.cc](../../data_structures/trees/segment_tree.cc).
This is a usage fragment, not a standalone program; see [running examples](../README.md#running-examples).

```cpp
const std::array values{1, 2, 3, 4};
SegmentTree sums(values);
assert(sums.range_sum(1, 4) == 9);
sums.set(1, 7);
assert(sums.range_sum(1, 4) == 14);
assert(sums.range_sum(2, 2) == 0);
```

## Practice

- [data_structures/trees/segment_tree.cc](../../data_structures/trees/segment_tree.cc)

## Interview checkpoint

**Why use a segment tree rather than a prefix-sum array?**

**Short answer:** Stored interval sums let both point assignment and range-sum queries
run in O(log n), whereas a prefix array needs O(n) repair after an update. This API uses
half-open ranges; a Fenwick tree is smaller for simple additive updates and prefix sums.

## Acronyms

| Acronym | Meaning |
| --- | --- |
| API | Application Programming Interface — the contract exposed to callers. |
