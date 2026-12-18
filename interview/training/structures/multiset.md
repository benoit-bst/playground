# Ordered duplicate keys — std::multiset

A sorted collection that retains repeated values. Useful when every occurrence matters.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Maintain a sliding window with duplicate scores.
- Remove one smallest/largest occurrence while preserving a sorted collection.

**Choose something else:** Use priority_queue when only one extreme is needed, or map<value,count> when multiplicity is large and explicit counts are more compact.

## Representation and guarantees

Like an ordered set, but equivalent keys can coexist. equal_range(value) identifies the contiguous iterator range containing all equivalent occurrences.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| insert / find / lower_bound / upper_bound | O(log(n + 1)) |
| count / equal_range plus visiting matches | O(log(n + 1) + k) for k matches |
| erase(key) | O(log(n + 1) + number erased) |
| erase(iterator) | Amortized O(1) |
| Storage | O(n) |

## Specifications and pitfalls

- erase(value) removes ALL equivalent values. To remove one occurrence, find it and erase that iterator.
- Keys are read-only through iterators; ordering is defined by a strict weak comparator.
- Insertion preserves iterators/references; only erased elements lose theirs.
- Duplicates do not provide efficient rank or kth-element queries; advancing tree iterators is linear.

## Example

Standalone C++20 example:

```cpp
#include <set>
#include <cassert>

int main() {
    std::multiset<int> scores{2, 2, 5};
    auto one = scores.find(2);
    scores.erase(one);
    assert(scores.count(2) == 1);
    scores.erase(2);
    assert(scores.count(2) == 0);
}

```

## Practice

- [data_structures/heaps/kth_largest_element.cc](../../data_structures/heaps/kth_largest_element.cc)

## Interview checkpoint

**How does multiset change the set contract?**

**Short answer:** It preserves equivalent keys in order: lookup is O(log n), while
visiting k matches costs O(log n + k). Erasing an iterator removes one occurrence;
erasing a key removes all equivalents. Use set when duplicates have no meaning.
