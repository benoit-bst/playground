# Hash-based dictionary — std::unordered_map

The usual choice for frequency tables and exact key-to-value lookup without ordering.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Prefix-sum frequencies and anagram counts.
- LRU key-to-list-iterator indexes and graph node metadata.

**Choose something else:** Use map for ordered predecessor queries or stable logarithmic worst-case lookup. Use an array/vector for dense small keys.

## Representation and guarantees

A hash table combines Hash and KeyEqual to locate unique keys. Values can change without altering the key; iteration order is unspecified.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| find / contains / erase(key) | Expected O(1), worst O(n) |
| insert / try_emplace / operator[] | Expected amortized O(1), worst O(n) |
| rehash | Average O(n), worst O(n²) |
| Storage | O(n + bucket count), plus payloads |

## Specifications and pitfalls

- operator[] inserts a default value on a miss. This is useful for ++frequency[key], but dangerous for read-only lookup.
- Rehash invalidates iterators but preserves references/pointers to surviving elements. Avoid keeping an iterator across an insertion that may rehash.
- Equal keys must hash equally; collisions are resolved with equality, not treated as identical keys.
- Expected O(1) assumes reasonable hashing and constant-size key operations. String hashing takes time proportional to the key length.

## Example

Standalone C++20 example:

```cpp
#include <unordered_map>
#include <string>
#include <cassert>

int main() {
    std::unordered_map<std::string, int> frequency;
    ++frequency["cat"];
    ++frequency["cat"];
    const auto found = frequency.find("cat");
    assert(found != frequency.end() && found->second == 2);
    assert(!frequency.contains("dog"));
}

```

## Practice

- [arrays/subarray_sum_equals_k.cc](../../arrays/subarray_sum_equals_k.cc)
- [data_structures/hash_tables/hash_map.cc](../../data_structures/hash_tables/hash_map.cc)
- [data_structures/caches/lru.cc](../../data_structures/caches/lru.cc)

## Interview checkpoint

Explain the invariant, justify the bounds above, and name an input where your
alternative structure would be a better choice. Check empty data, duplicates,
and ownership/lifetime assumptions before implementing.
