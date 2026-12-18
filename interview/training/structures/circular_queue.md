# Circular queue — ring buffer

A FIFO queue with fixed storage and an explicit full-buffer policy.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Bounded streaming buffers and predictable-memory work queues.
- Applying backpressure instead of allowing an unbounded queue to grow.

**Choose something else:** Use std::queue for unbounded FIFO needs or a purpose-built concurrent queue for cross-thread work.

## Representation and guarantees

A contiguous array is reused modulo its capacity. Store a head index and live count; the next insertion is at (head + count) % capacity. No shifting or growth is needed.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| Construct capacity C | O(C) |
| push / pop / front / size / full / empty | O(1) |
| Storage | O(C) |

## Specifications and pitfalls

- Head and tail being equal is ambiguous unless you also store a count, reserve one slot, or track a full flag.
- The exercise rejects negative capacity; zero capacity is both empty and full. It never evaluates modulo zero.
- push returns false when full without overwriting old data; pop/front return optional when empty.
- This is a single-threaded queue. Fixed storage does not make it safe for concurrent producers and consumers.

## Example

API example using the implementation in [circular_queue.cc](../../data_structures/queues/circular_queue.cc).
This is a usage fragment, not a standalone program; see [running examples](../README.md#running-examples).

```cpp
CircularQueue queue(2);
assert(queue.push(1) && queue.push(2));
assert(!queue.push(3));
assert(queue.pop() == 1);
assert(queue.push(3));
assert(queue.pop() == 2 && queue.pop() == 3);
assert(!queue.pop());
```

## Practice

- [data_structures/queues/circular_queue.cc](../../data_structures/queues/circular_queue.cc)

## Interview checkpoint

**How do you distinguish full from empty after the indices wrap?**

**Short answer:** Keep a live count as well as a head index: zero means empty and count
== capacity means full. Push/pop are O(1), a zero-capacity queue accepts nothing, and a
deque is simpler when bounded capacity is unnecessary.

## Acronyms

| Acronym | Meaning |
| --- | --- |
| API | Application Programming Interface — the contract exposed to callers. |
| FIFO | First In, First Out — process the oldest queued entry first. |
