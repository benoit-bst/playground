# Hash-based duplicate keys — std::unordered_multiset

An unordered collection that stores each repeated occurrence separately.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Maintain an unordered bag of items while retaining each occurrence.
- Model repeated tokens when individual occurrences, not just counts, are needed.

**Choose something else:** Use unordered_map<Key,count> for frequency tables; it usually expresses multiplicity more directly.

## Representation and guarantees

Uses hashing and equality like unordered_set, but does not collapse equivalent keys. Multiplicity contributes to size() and storage.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| insert / find | Expected O(1), worst O(n) |
| count / visit equivalent values / erase(key) | Expected O(k + 1), worst O(n), for k matches |
| rehash | Average O(n), worst O(n²) |
| Storage | O(n + bucket count) |

## Specifications and pitfalls

- erase(key) removes all equivalent occurrences; erase(iterator) removes one.
- Rehash invalidates iterators but not references/pointers to surviving elements. No sorted iteration or lower_bound exists.
- Hash and equality must agree for equivalent keys. Duplicate storage can be wasteful when only counts are needed.

## Example

Standalone C++20 example:

```cpp
#include <unordered_set>
#include <cassert>

int main() {
    std::unordered_multiset<int> bag{3, 3, 8};
    assert(bag.count(3) == 2);
    bag.erase(bag.find(3));
    assert(bag.count(3) == 1);
}

```

## Interview checkpoint

**What does unordered_multiset add to unordered_set?**

**Short answer:** It retains duplicate keys: finding one is expected O(1), while
enumerating k matches costs expected O(1 + k). There is no sorted order; use a frequency
map when only counts matter.
