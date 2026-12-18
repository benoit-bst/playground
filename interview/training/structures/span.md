# Borrowed contiguous sequence — std::span

Pass a contiguous sequence together with its length without copying it. Available since C++20.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Algorithm parameters that accept both vector and array.
- Mutable subarray processing without redundant pointer/length arguments.

**Choose something else:** Use vector to own or resize data. Use iterators/ranges for noncontiguous input.

## Representation and guarantees

span<T> borrows mutable elements; span<const T> borrows read-only elements. It can view arrays, std::array, or vector<T> (except vector<bool>), but not deque or linked lists.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| Construct / copy the view / size / index / subspan | O(1) |
| Copy all viewed elements elsewhere | O(n) |
| Storage of a dynamic-extent view | O(1) |

## Specifications and pitfalls

- A span does not own storage, extend lifetimes, or resize its owner. Owner destruction or vector reallocation can leave it dangling.
- In C++20, operator[] and subspan do not provide checked at()-style bounds handling. Keep indices and slice bounds valid.
- `const span<int>` prevents rebinding the view, not mutation of its ints. `span<const int>` makes access read-only.
- Dynamic extent is checked by your logic; span<T, N> expresses a fixed extent in the type.

## Example

Standalone C++20 example:

```cpp
#include <span>
#include <vector>
#include <cassert>

int main() {
    std::vector<int> values{1, 2, 3, 4};
    std::span<int> middle{values.data() + 1, 2};
    middle[0] = 9;
    const std::span<const int> readonly{values};
    assert(readonly[1] == 9);
}

```

## Practice

- [arrays/merge_two_sorted_arrays.cc](../../arrays/merge_two_sorted_arrays.cc)
- [arrays/product_except_self.cc](../../arrays/product_except_self.cc)

## Interview checkpoint

**When should a function accept span rather than vector?**

**Short answer:** A span borrows a contiguous sequence from an array, vector or other
compatible owner without copying. It provides O(1) indexing but neither owns nor extends
storage lifetime; validate bounds and use vector when the function must own or resize
data.
