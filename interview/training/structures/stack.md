# LIFO adapter — std::stack

Expose only last-in, first-out operations when older elements should be processed after newer ones.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Matching nested brackets.
- Iterative DFS, undo stacks, expression evaluation, and monotonic-stack problems.

**Choose something else:** Use queue for FIFO processing. A normal stack does not support constant-time minimum queries without extra metadata.

## Representation and guarantees

std::stack is a container adapter, not its own storage implementation. By default it wraps deque; vector and list can also be suitable backing containers.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| top / empty / size | O(1) |
| push / pop with default deque | O(1) |
| push with vector backing | Amortized O(1); worst O(n) |
| Storage | O(n) |

## Specifications and pitfalls

- top() reads the most recent element; pop() removes it and returns void. Read before popping if you need the value.
- Calling top() or pop() when empty is invalid; check empty() first.
- There is no general iterator interface. Use a vector/deque directly when traversal or random access is needed.
- References returned by top() obey the backing container's invalidation rules; removing that element invalidates them.

## Example

Standalone C++20 example:

```cpp
#include <stack>
#include <cassert>

int main() {
    std::stack<char> brackets;
    brackets.push('(');
    brackets.push('[');
    assert(brackets.top() == '[');
    brackets.pop();
    assert(brackets.top() == '(');
}

```

## Practice

- [data_structures/stacks/valid_parentheses.cc](../../data_structures/stacks/valid_parentheses.cc)
- [data_structures/stacks/min_stack.cc](../../data_structures/stacks/min_stack.cc)

## Interview checkpoint

Explain the invariant, justify the bounds above, and name an input where your
alternative structure would be a better choice. Check empty data, duplicates,
and ownership/lifetime assumptions before implementing.
