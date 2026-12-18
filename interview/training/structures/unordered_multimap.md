# Hash-based keys with multiple values — std::unordered_multimap

Associate multiple independent values with each key, without sorted-key ordering.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Index several independent records under one identifier.
- Store many-to-one relationships when individual associations need erasing.

**Choose something else:** unordered_map<Key,vector<Value>> often provides a clearer and more cache-friendly grouped representation.

## Representation and guarantees

A hash table retaining duplicate-key records. equal_range(key) identifies all equivalent records; their group can be visited without scanning unrelated records.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| insert / find | Expected O(1), worst O(n) |
| Visit k equivalent records / erase(key) | Expected O(k + 1), worst O(n) |
| rehash | Average O(n), worst O(n²) |
| Storage | O(n + bucket count), plus payloads |

## Specifications and pitfalls

- No operator[] exists because one key may have several mapped values.
- find() locates one match; equal_range() gives the complete matching group.
- erase(key) removes every equivalent record. Rehash invalidates iterators but preserves references/pointers to surviving records.
- Hash and equality must agree. Do not rely on global iteration order or use this container for sorted range queries.

## Example

Standalone C++20 example:

```cpp
#include <unordered_map>
#include <string>
#include <iterator>
#include <cassert>

int main() {
    std::unordered_multimap<std::string, int> tags;
    tags.emplace("cpp", 1);
    tags.emplace("cpp", 2);
    const auto [first, last] = tags.equal_range("cpp");
    assert(std::distance(first, last) == 2);
}

```

## Interview checkpoint

**When is unordered_multimap useful?**

**Short answer:** It stores several values per key with expected O(1) lookup plus O(k)
to enumerate k matches. Order is unspecified; choose map/multimap for sorted traversal
or a map of vectors for explicit value groups.
