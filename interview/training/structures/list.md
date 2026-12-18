# Doubly linked list — std::list

A node-based sequence optimized for insertion, deletion and relinking at already-known positions.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- An LRU cache combined with a hash map from keys to list iterators.
- Stable handles to elements that are frequently reordered.

**Choose something else:** Prefer vector for indexing, memory locality, or small records scanned frequently. Linked lists often have worse real-world constants.

## Representation and guarantees

Each node links to its predecessor and successor. Nodes need not be adjacent in memory. An iterator identifies a node, so unrelated insertions do not move it.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| Insert / erase at a known iterator | O(1) |
| Find a value / reach index i | O(n) |
| Splice one node between compatible lists | O(1) |
| size / front / back | O(1) |
| Storage | O(n), with links and per-node allocation overhead |

## Specifications and pitfalls

- Finding the position is not free: erase(find(...)) is O(n), even though erase(iterator) is O(1). There is no operator[].
- Insertion does not invalidate existing iterators/references. Erasure invalidates only those referring to removed nodes.
- Single-node splice preserves the transferred node's iterators/references; source and destination allocators must compare equal. A same-list splice can implement LRU promotion.
- Not every splice overload is constant-time: transferring a range between different lists may be linear in the transferred range.

## Example

Standalone C++20 example:

```cpp
#include <list>
#include <iterator>
#include <cassert>

int main() {
    std::list<int> recent{1, 2, 3};
    auto second = std::next(recent.begin());
    recent.splice(recent.begin(), recent, second);
    assert(*second == 2 && recent.front() == 2);
}

```

## Practice

- [data_structures/caches/lru.cc](../../data_structures/caches/lru.cc)
- [data_structures/linked_lists/reverse_list.cc](../../data_structures/linked_lists/reverse_list.cc)

## Interview checkpoint

Explain the invariant, justify the bounds above, and name an input where your
alternative structure would be a better choice. Check empty data, duplicates,
and ownership/lifetime assumptions before implementing.
