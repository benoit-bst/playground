# Binary heap / std::priority_queue

Repeatedly retrieve the next smallest or largest value without keeping all elements fully sorted.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Top-k selection, merging k sorted sequences, task scheduling.
- Dijkstra with lazy stale-entry rejection when decrease-key is unavailable.

**Choose something else:** Use sort when all sorted values are needed once. Use an indexed heap or tree if arbitrary priority updates are central.

## Representation and guarantees

std::priority_queue normally stores a binary heap in vector. Parent/child relationships are array offsets. The default exposes the largest element; std::greater<T> exposes the smallest.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| top / empty / size | O(1) |
| push with vector backing | Amortized O(log(n + 1)); worst O(n) reallocation |
| pop | O(log(n + 1)) |
| Build a heap from a supplied range | O(n) |
| Storage | O(n) |

## Specifications and pitfalls

- top() returns a const reference; pop() removes the root and returns void. Both require nonempty input.
- Heap order is weaker than sorted order. There is no general iteration, arbitrary erase, or decrease-key API.
- Custom comparison must be a strict weak ordering: do not use <=. Equal-priority elements have no stable insertion order.
- Vector growth can invalidate references to stored elements; any heap mutation may change which value a position holds. Copy the top value before mutating.

## Example

Standalone C++20 example:

```cpp
#include <queue>
#include <vector>
#include <functional>
#include <cassert>

int main() {
    std::priority_queue<int, std::vector<int>, std::greater<int>> pending;
    pending.push(5);
    pending.push(1);
    pending.push(3);
    assert(pending.top() == 1);
    pending.pop();
    assert(pending.top() == 3);
}

```

## Practice

- [data_structures/heaps/binary_min_heap.cc](../../data_structures/heaps/binary_min_heap.cc)
- [data_structures/graphs/dijkstra_shortest_path.cc](../../data_structures/graphs/dijkstra_shortest_path.cc)

## Interview checkpoint

Explain the invariant, justify the bounds above, and name an input where your
alternative structure would be a better choice. Check empty data, duplicates,
and ownership/lifetime assumptions before implementing.
