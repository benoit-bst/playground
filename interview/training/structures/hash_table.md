# Implementing a hash table

Understand what happens underneath unordered_map: buckets, collisions, load factor and rehashing.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Interview implementation of a dictionary without associative STL containers.
- Understanding performance failures caused by collisions or repeated rehashing.

**Choose something else:** Prefer std::unordered_map in ordinary application code; use std::map for ordering or logarithmic lookup guarantees.

## Representation and guarantees

Separate chaining stores colliding keys in a list per bucket. Open addressing instead probes slots in one array and needs a deletion/tombstone strategy. Rehashing redistributes entries when the bucket count changes.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| Lookup / erase, well-distributed keys | Expected O(1), worst O(n) |
| Insert with geometric growth | Expected amortized O(1), worst O(n + b) |
| Storage for chaining | O(n + b), b buckets |

## Specifications and pitfalls

- Load factor is n / bucket_count. Low load factor cannot prevent collisions caused by a poor or adversarial hash.
- Hash equality is not key equality. Check the original keys within a bucket.
- The exercise maps int to int, returns optional on missing keys, and doubles buckets before load factor would exceed 1.
- Initial bucket count must be positive. Copying produces an independent map; returned values are copies, not exposed node handles.
- For custom key types, equality and hashing must agree: equivalent keys must have equal hashes.

## Example

API example using the implementation in [hash_map.cc](../../data_structures/hash_tables/hash_map.cc).
This is a usage fragment, not a standalone program; see [running examples](../README.md#running-examples).

```cpp
IntHashMap values(2);
assert(values.put(-1, 10));
assert(!values.put(-1, 20));
assert(values.get(-1) == 20);
assert(values.erase(-1));
assert(!values.get(-1));
```

## Practice

- [data_structures/hash_tables/hash_map.cc](../../data_structures/hash_tables/hash_map.cc)

## Interview checkpoint

**What makes this hash map fast, and what can break that bound?**

**Short answer:** Separate chains plus controlled load factor give expected O(1)
lookup/update; collisions or a rehash can require O(n) work. Equal keys overwrite
values, and missing keys return optional; use an ordered map when bounds queries or
ordering matter.

## Acronyms

| Acronym | Meaning |
| --- | --- |
| API | Application Programming Interface — the contract exposed to callers. |
| STL | Standard Template Library — commonly used shorthand for C++ standard containers, algorithms and iterators. |
