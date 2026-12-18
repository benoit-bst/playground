# Least-recently-used cache — LRU

A bounded key/value store that evicts the entry not accessed for the longest time.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Bounded memoization and recently accessed page/object caches.
- Interview design combining hashing, stable iterators and eviction invariants.

**Choose something else:** LRU can perform poorly on one-pass scans or workloads where long-term popularity matters; LFU is a different policy, not an automatic improvement.

## Representation and guarantees

A doubly linked list stores most-recent to least-recent entries. A hash map maps each key to its list iterator. Hits splice the node to the front; overflow removes the back node.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| get / put / refer | Expected O(1), worst O(capacity) from hashing/rehashing |
| Snapshot / display | O(current size) |
| Storage | O(capacity) |

## Specifications and pitfalls

- A successful get and a put both refresh recency. A miss does not. Updating an existing key must not increase cache size.
- std::list preserves node iterators across unrelated changes and supports constant-time splicing. std::deque iterators are not suitable for this index.
- The repaired exercise rejects negative capacity; zero capacity stores nothing. Missing get returns nullopt, so -1 is a valid value.
- The exercise is deliberately noncopyable/nonmovable: blindly copying an index of list iterators would leave references into the wrong list.
- refer(key) preserves the old key-only exercise interface as put(key, key): it also overwrites an existing value with the key.

## Example

API example using the implementation in [lru.cc](../../data_structures/caches/lru.cc).
This is a usage fragment, not a standalone program; see [running examples](../README.md#running-examples).

```cpp
LRUCache cache(2);
cache.put(1, 10);
cache.put(2, 20);
assert(cache.get(1) == 10);
cache.put(3, 30);
assert(!cache.get(2));
assert(cache.get(3) == 30);
```

## Practice

- [data_structures/caches/lru.cc](../../data_structures/caches/lru.cc)

## Interview checkpoint

**How does LRU eviction stay efficient without invalid iterators?**

**Short answer:** A hash map locates stable list nodes, and splice moves a hit to the
MRU front without invalidating its iterator. Lookup/update/eviction are expected O(1);
capacity zero disables storage, and a simpler map suffices when eviction order is
irrelevant.

## Acronyms

| Acronym | Meaning |
| --- | --- |
| API | Application Programming Interface — the contract exposed to callers. |
| LFU | Least Frequently Used — eviction policy preferring the lowest access count. |
| LRU | Least Recently Used — evicts the entry unused for the longest time. |
| MRU | Most Recently Used — the most recently accessed cache position. |
