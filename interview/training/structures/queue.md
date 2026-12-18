# FIFO adapter — std::queue

Process elements in arrival order: first in, first out.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Breadth-first search and binary-tree level traversal.
- Kahn's topological sort or simulation of arriving work.

**Choose something else:** Use priority_queue to process by priority, or a circular queue for explicitly bounded capacity.

## Representation and guarantees

std::queue is a container adapter, defaulting to deque. It pushes at the back and removes from the front; it does not offer indexing or iteration.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| push / pop / front / back with default deque | O(1) |
| size / empty | O(1) |
| Storage | O(n) |

## Specifications and pitfalls

- pop() returns void. Copy/move front() before popping if the value is needed afterward.
- front(), back(), and pop() require a nonempty queue.
- std::queue has no fixed capacity or built-in overflow policy, and is not automatically thread-safe.
- A vector is not a valid general backing container because it lacks pop_front(). Element reference stability follows the selected backing container.

## Example

Standalone C++20 example:

```cpp
#include <queue>
#include <cassert>

int main() {
    std::queue<int> work;
    work.push(10);
    work.push(20);
    const int first = work.front();
    work.pop();
    assert(first == 10 && work.front() == 20);
}

```

## Practice

- [data_structures/trees/binary_tree_level_order.cc](../../data_structures/trees/binary_tree_level_order.cc)
- [data_structures/graphs/course_schedule.cc](../../data_structures/graphs/course_schedule.cc)
- [data_structures/queues/circular_queue.cc](../../data_structures/queues/circular_queue.cc)

## Interview checkpoint

**When is a queue preferable to a stack?**

**Short answer:** A queue removes the oldest inserted element, so it fits BFS and
arrival-order processing. Check empty before front/pop; use a deque directly if both
ends must be accessible.

## Acronyms

| Acronym | Meaning |
| --- | --- |
| BFS | Breadth-First Search — traversal one distance/level at a time. |
| FIFO | First In, First Out — process the oldest queued entry first. |
