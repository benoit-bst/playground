# Randomized set

Combine unique membership updates with uniform random selection of a current member.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Random sampling from a frequently updated pool.
- Interview design combining a hash table with an indexed array.

**Choose something else:** Use reservoir sampling for streams that cannot fit in memory; use weighted-sampling structures for unequal probabilities.

## Representation and guarantees

A dense vector gives random indexed access; a hash map records each value's vector index. Erase swaps the last value into the removed slot and updates the index map.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| insert / erase / contains | Expected O(1); insert amortized, worst O(n) |
| get_random | Expected O(1) including sampling |
| Storage | O(n) |

## Specifications and pitfalls

- The order of stored elements deliberately changes on erase. No stable index or iterator API is exposed.
- Always update the moved last element's index, including the case where the removed element is already last.
- Use uniform_int_distribution, not generator() % size, to avoid modulo bias.
- Empty random selection returns nullopt. The supplied seed supports repeatable tests, but generator/distribution output is not a portable cross-library sequence or cryptographic randomness.

## Example

API example using the implementation in [randomized_set.cc](../../data_structures/hash_tables/randomized_set.cc).
This is a usage fragment, not a standalone program; see [running examples](../README.md#running-examples).

```cpp
RandomizedSet choices(42);
assert(choices.insert(10));
assert(!choices.insert(10));
assert(choices.insert(20));
assert(choices.erase(10));
assert(choices.get_random() == 20);
```

## Practice

- [data_structures/hash_tables/randomized_set.cc](../../data_structures/hash_tables/randomized_set.cc)

## Interview checkpoint

**How can deletion and random selection both stay efficient?**

**Short answer:** A dense vector gives O(1) indexed sampling; a hash map locates
deletions, which swap in the last element and repair its index. Updates are expected
amortized O(1), order is not preserved, and empty sampling returns optional.

## Acronyms

| Acronym | Meaning |
| --- | --- |
| API | Application Programming Interface — the contract exposed to callers. |
