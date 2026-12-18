# Fixed-size array — std::array

A contiguous sequence whose size is known at compile time. Choose it when the number of elements is part of the type.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- A 256-entry byte-frequency table.
- Coordinates, fixed-size matrices, or three-value tuples.

**Choose something else:** Use vector for runtime-sized ownership, or span to borrow an existing sequence without copying.

## Representation and guarantees

`std::array<T, N>` owns exactly N elements inline. It does not allocate its element storage dynamically or resize. Like a built-in array, it supports constant-time indexed access, but also has size(), iterators, and value-copy semantics.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| Index / front / back | O(1) |
| Find a value in unsorted data | O(n) |
| Fill / copy the whole array | O(n) |
| Storage | O(n) |

## Specifications and pitfalls

- `std::array<int, 3> a{};` zero-initializes integers; `std::array<int, 3> a;` does not initialize them.
- `operator[]` is unchecked; `at()` throws `std::out_of_range`. `array<T, 0>` is valid, but front(), back(), and indexing are not.
- There is no structural growth to invalidate iterators. They still become dangling when the owner dies; swap keeps iterator addresses but swaps the values at them.

## Example

Standalone C++20 example:

```cpp
#include <array>
#include <cassert>

int main() {
    std::array<int, 3> coordinates{2, 4, 6};
    assert(coordinates.size() == 3);
    coordinates.at(1) = 8;
    assert(coordinates[1] == 8);
}

```

## Practice

- [arrays/three_sum.cc](../../arrays/three_sum.cc)

## Interview checkpoint

**Why use a fixed-size array instead of a vector?**

**Short answer:** Contiguous storage gives O(1) indexing with a size fixed by the type
and no dynamic growth. Use a vector when the size changes; check indices and keep
borrowed views within the array's lifetime.
