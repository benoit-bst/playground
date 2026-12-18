# Hash-based unique keys — std::unordered_set

Fast expected-time membership checks when sorted order is unnecessary.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Visited membership, deduplication, and Two Sum lookup.
- Cycle or repeated-state detection when states have hashable representations.

**Choose something else:** Use set when order or logarithmic worst-case lookup matters; use vector<bool>/vector<char> for a small dense index domain.

## Representation and guarantees

A hash table stores unique keys in buckets. Hashing narrows the search; equality resolves collisions. Iteration order is unspecified and may change after rehashing.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| contains / find / erase(key) | Expected O(1), worst O(n) |
| insert | Expected amortized O(1), worst O(n) |
| rehash | Average O(n), worst O(n²) |
| Storage | O(n + bucket count) |

## Specifications and pitfalls

- Equal keys MUST have equal hashes; custom Hash and KeyEqual must agree. Distinct keys may legitimately collide.
- Rehash invalidates iterators, not references/pointers to surviving elements. Erase invalidates only the erased element.
- reserve(expected_count) provisions buckets according to max_load_factor; it does not create elements or guarantee no collisions.
- Keys cannot be mutated through iterators. Expensive string hashing adds key-length costs to the table-operation bounds.

## Example

Standalone C++20 example:

```cpp
#include <unordered_set>
#include <cassert>

int main() {
    std::unordered_set<int> seen;
    assert(seen.insert(7).second);
    assert(!seen.insert(7).second);
    assert(seen.contains(7));
    seen.erase(7);
    assert(!seen.contains(7));
}

```

## Practice

- [arrays/sum_pairs.cc](../../arrays/sum_pairs.cc)

## Interview checkpoint

Explain the invariant, justify the bounds above, and name an input where your
alternative structure would be a better choice. Check empty data, duplicates,
and ownership/lifetime assumptions before implementing.
