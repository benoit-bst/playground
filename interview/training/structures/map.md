# Ordered key/value dictionary — std::map

Associate unique keys with values while keeping keys sorted.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Sorted reports, ordered configuration, timestamp predecessor lookups.
- A time-based value history that accepts out-of-order writes.

**Choose something else:** Use unordered_map for expected constant-time exact lookup without ordering, or vector for dense integer keys.

## Representation and guarantees

An ordered associative container, commonly a balanced search tree. It supports lower_bound/upper_bound and ordered iteration, unlike unordered_map.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| find / insert / erase(key) / lower_bound / operator[] | O(log(n + 1)) |
| Ordered traversal | O(n) |
| Storage | O(n) entries plus key/value storage |

## Specifications and pitfalls

- operator[] inserts a default mapped value when a key is absent. Use find()/contains() for non-inserting queries, or at() to throw on a miss.
- Insertion preserves existing iterators/references. Erasure invalidates only those to removed elements.
- The key part of pair<const Key,T> is immutable through iterators; mapped values can change.
- Comparator equivalence defines uniqueness, and comparison cost multiplies tree costs for expensive keys such as long strings.

## Example

Standalone C++20 example:

```cpp
#include <map>
#include <string>
#include <cassert>

int main() {
    std::map<int, std::string> versions{{1, "old"}, {4, "new"}};
    auto after = versions.upper_bound(3);
    assert(after != versions.begin());
    --after;
    assert(after->second == "old");
}

```

## Practice

- [data_structures/hash_tables/time_based_key_value_store.cc](../../data_structures/hash_tables/time_based_key_value_store.cc)

## Interview checkpoint

**When does ordered map justify its lookup cost?**

**Short answer:** Map keeps unique keys ordered, supporting O(log n) lookup/updates and
bounds queries with stable references except to erased elements. Use unordered_map for
expected O(1) lookup without order, or a sorted vector for read-heavy fixed data.
