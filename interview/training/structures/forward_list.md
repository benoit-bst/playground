# Singly linked list — std::forward_list

A minimal forward-only linked sequence. Useful for learning pointer manipulation and low-overhead node chains.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Singly linked list reversal, merging, and cycle-detection training.
- Bucket chains where insertion at the front is sufficient.

**Choose something else:** Use list for bidirectional traversal and known-node arbitrary deletion; vector is usually better for general sequences.

## Representation and guarantees

Each node links only to its successor. The container exposes before_begin(), insert_after(), and erase_after() because changing a link requires the predecessor.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| push_front / pop_front | O(1) |
| Insert / erase after a known iterator | O(1) |
| Search / count elements | O(n) |
| Storage | O(n), one next-link per node |

## Specifications and pitfalls

- There is no random indexing, back(), push_back(), or size() member. Counting with distance is linear.
- erase_after(position) removes the following node, not position itself. before_begin() is a sentinel position, not a dereferenceable element.
- Insertion preserves existing iterators/references; erasure invalidates only the removed elements. Splicing ranges can require traversal.
- An iterator to a node is insufficient for O(1) arbitrary deletion when you need its predecessor.

## Example

Standalone C++20 example:

```cpp
#include <forward_list>
#include <cassert>

int main() {
    std::forward_list<int> values{2, 3};
    values.insert_after(values.before_begin(), 1);
    values.erase_after(values.begin());
    auto it = values.begin();
    assert(*it++ == 1 && *it == 3);
}

```

## Practice

- [data_structures/linked_lists/reverse_list.cc](../../data_structures/linked_lists/reverse_list.cc)
- [data_structures/linked_lists/detect_cycle_list.cc](../../data_structures/linked_lists/detect_cycle_list.cc)

## Interview checkpoint

**What does forward_list save, and what does it give up?**

**Short answer:** One next pointer per node supports O(1) insertion/erasure after a
known predecessor. It gives up backward traversal and direct indexing; choose vector for
scans or list when backward links are needed.
