# Fixed-size bit collection — std::bitset

Represent a compile-time-sized collection of Boolean flags compactly and combine many flags with bitwise operations.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Small finite-state membership, permissions, and board occupancy.
- Bit-parallel subset DP or reachability for fixed limits.

**Choose something else:** Use unordered_set for sparse, very large integer domains; use vector<char> when ordinary element references simplify code.

## Representation and guarantees

bitset<N> stores exactly N logical bits. It offers set/reset/flip, tests, shifts, count(), and bitwise &, |, ^. It is a bit collection, not an ordered or hashed set of arbitrary values.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| Test / set a specified bit | Typically O(1) |
| Whole-set bitwise operations / count / shifts | Typically O(ceil(n / machine-word bits)) |
| Storage | O(n) bits, rounded/padded by the implementation |

## Specifications and pitfalls

- The standard does not prescribe universal complexity guarantees for every bitset operation; word-parallel bounds describe common implementations.
- N must be a compile-time constant. For runtime-sized packed bits use vector<bool> with proxy caveats, or implement a vector of integer words.
- test(position) checks bounds and throws; operator[] requires a valid position. Bit 0 is the least-significant/rightmost bit in string conversions.
- A mutable indexed access is a proxy, not bool&. Conversion to a built-in integer can throw overflow_error if significant bits do not fit.

## Example

Standalone C++20 example:

```cpp
#include <bitset>
#include <cassert>

int main() {
    std::bitset<8> flags;
    flags.set(1);
    flags.set(3);
    assert(flags.count() == 2);
    const auto shifted = flags << 1;
    assert(shifted.test(2) && shifted.test(4));
}

```

## Interview checkpoint

**When is bitset better than a set of integers?**

**Short answer:** A fixed universe of N flags is stored compactly and supports indexed
tests plus bulk bitwise operations. N is compile-time fixed; use dynamic packed storage
for a runtime-sized universe or a set for sparse unbounded keys.

## Acronyms

| Acronym | Meaning |
| --- | --- |
| DP | Dynamic Programming — reuse solutions to overlapping subproblems. |
