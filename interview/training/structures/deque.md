# Double-ended queue — std::deque

An indexed sequence with efficient insertion and removal at both ends.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- A monotonic deque for sliding-window maxima.
- Workloads that consume from the front and append at the back.

**Choose something else:** Prefer vector for contiguous memory and append-heavy scanning. A deque is not a substitute for list when retaining iterators across arbitrary mutations.

## Representation and guarantees

A deque is typically segmented into blocks. It provides random access, but its elements are not guaranteed to occupy one contiguous allocation. It is the usual backing container for std::queue and std::stack.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| Index / front / back | O(1) |
| push_front / push_back / pop_front / pop_back | O(1) |
| Insert / erase in the middle | O(n) |
| Storage | O(n), with block-management overhead |

## Specifications and pitfalls

- Do not treat deque as a span or pass &d[0] as an n-element contiguous buffer.
- End insertions preserve references/pointers to existing elements, but invalidate iterators. Middle insertion invalidates both references and iterators.
- End removals invalidate references/iterators to removed elements; middle erase has broader invalidation. The past-the-end iterator has special rules—do not cache it across mutations.
- Empty front(), back(), and pop operations are invalid. at() checks bounds; operator[] does not.

## Example

Standalone C++20 example:

```cpp
#include <deque>
#include <cassert>

int main() {
    std::deque<int> work{2, 3};
    work.push_front(1);
    work.push_back(4);
    work.pop_front();
    assert(work.front() == 2 && work[2] == 4);
}

```

## Practice

- [data_structures/queues/sliding_window_maximum.cc](../../data_structures/queues/sliding_window_maximum.cc)

## Interview checkpoint

**Why choose deque rather than vector?**

**Short answer:** Segmented storage supports O(1) indexing and efficient growth at both
ends without moving existing elements. It is not contiguous, and iterator invalidation
differs from reference invalidation; use vector for contiguous scans and borrowed spans.
