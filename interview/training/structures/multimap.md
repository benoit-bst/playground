# Ordered keys with multiple values — std::multimap

Keep multiple key/value records for the same key, ordered by key.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- An ordered event timeline allowing multiple events at the same timestamp.
- Sorted grouping where each association remains a distinct record.

**Choose something else:** Use map<Key,vector<Value>> when grouped access dominates and per-record tree ordering is unnecessary.

## Representation and guarantees

An ordered associative container that stores each duplicate-key record separately. equal_range(key) returns all records equivalent under the comparator.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| insert / find / lower_bound | O(log(n + 1)) |
| Visit all k records for a key | O(log(n + 1) + k) |
| erase(key) | O(log(n + 1) + number erased) |
| Storage | O(n) records plus payloads |

## Specifications and pitfalls

- There is no operator[]: one key can identify multiple mapped values.
- find() returns one matching record, not all. Use equal_range() to visit the complete group.
- erase(key) removes every equivalent key; erase(iterator) removes just that record.
- Insertion preserves iterators/references; erasure invalidates only those to erased records. The comparator must define a strict weak ordering.

## Example

Standalone C++20 example:

```cpp
#include <map>
#include <string>
#include <iterator>
#include <cassert>

int main() {
    std::multimap<int, std::string> events;
    events.emplace(10, "start");
    events.emplace(10, "checkpoint");
    const auto [first, last] = events.equal_range(10);
    assert(std::distance(first, last) == 2);
}

```

## Interview checkpoint

**When do you need multimap instead of map?**

**Short answer:** Multimap stores multiple ordered entries for equivalent keys;
equal_range finds their range in O(log n + k) including iteration. Use map<Key,
vector<Value>> when grouped values are a better update/access model.
