# Dynamic array — std::vector

The default owning sequence for most interview problems: fast indexing, compact memory, and efficient iteration.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Two-pointer array algorithms and DP tables.
- A binary heap's backing array or an adjacency list's neighbor storage.

**Choose something else:** Use deque for frequent front operations, or list when stable node identity and known-position splicing are essential.

## Representation and guarantees

A vector owns contiguous storage with a logical size and a possibly larger capacity. Growing beyond capacity allocates a new buffer and moves or copies elements. It is not a linked list.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| Index / back / pop_back | O(1) |
| push_back | Amortized O(1); worst O(n) |
| Insert / erase in the middle or at the front | O(n) |
| Linear search / copy | O(n) |
| Storage | O(capacity) |

## Specifications and pitfalls

- `reserve(k)` increases capacity, not size; `resize(k)` changes the number of live elements. Never index into merely reserved storage.
- Reallocation invalidates all element pointers, references and iterators. Without reallocation, insertion invalidates iterators at/after the insertion; erase invalidates those at/after the erased position.
- `operator[]` is unchecked; `at()` checks bounds. pop_back()/back() require a nonempty vector.
- `vector<bool>` is a packed specialization with proxy references, not an ordinary contiguous bool array. Prefer vector<char> for simple visited flags.
- These costs assume constant-time element operations. An individual push may relocate every existing element.

## Example

Standalone C++20 example:

```cpp
#include <vector>
#include <cassert>

int main() {
    std::vector<int> values;
    values.reserve(4);
    assert(values.empty());
    values.push_back(10);
    values.push_back(20);
    assert(values.at(1) == 20);
}

```

## Practice

- [arrays/three_sum.cc](../../arrays/three_sum.cc)
- [dynamic_programming/edit_distance.cc](../../dynamic_programming/edit_distance.cc)

## Interview checkpoint

**Why is vector a good default, and when is it a poor fit?**

**Short answer:** Contiguous storage gives O(1) indexing and amortized O(1) append, but
middle edits are O(n). Reallocation invalidates references and views; choose deque for
both-end growth or list for frequent edits at known nodes.

## Acronyms

| Acronym | Meaning |
| --- | --- |
| DP | Dynamic Programming — reuse solutions to overlapping subproblems. |
