# Stack with constant-time minimum

Extend LIFO behavior with get_min() without scanning the stack.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Undo/backtracking with a minimum aggregate at each state.
- A building block for a minimum queue using two augmented stacks.

**Choose something else:** Use a heap for arbitrary-priority extraction; use a deque for monotonic sliding-window processing.

## Representation and guarantees

Store (value, minimum_so_far) for every stack entry, or maintain a second stack of minima. The extra metadata must be removed in sync with ordinary entries.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| top / pop / get_min | O(1) |
| push with vector storage | Amortized O(1), worst O(n) |
| Storage | O(n) |

## Specifications and pitfalls

- Repeated minimum values must be tracked correctly; popping one 1 from [3,1,1] must leave minimum 1.
- Avoid arithmetic-encoding tricks unless overflow is handled. Saving minima explicitly works for INT_MIN and INT_MAX.
- The exercise returns optional<int> on empty reads/pops; a stored -1 is not an empty marker.
- There is no arbitrary removal or efficient rank query. A min stack is still a stack.

## Example

API example using the implementation in [min_stack.cc](../../data_structures/stacks/min_stack.cc).
This is a usage fragment, not a standalone program; see [running examples](../README.md#running-examples).

```cpp
MinStack stack;
stack.push(3);
stack.push(1);
stack.push(1);
assert(stack.pop() == 1);
assert(stack.get_min() == 1);
assert(stack.pop() == 1);
assert(stack.get_min() == 3);
```

## Practice

- [data_structures/stacks/min_stack.cc](../../data_structures/stacks/min_stack.cc)

## Interview checkpoint

Explain the invariant, justify the bounds above, and name an input where your
alternative structure would be a better choice. Check empty data, duplicates,
and ownership/lifetime assumptions before implementing.
