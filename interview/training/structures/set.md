# Ordered unique keys — std::set

Maintain unique keys in sorted order with logarithmic lookup and updates.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Sorted deduplication and predecessor/successor searches.
- Sweep-line active sets when every key is unique.

**Choose something else:** Use unordered_set for expected O(1) membership without ordering, or a sorted vector for immutable data.

## Representation and guarantees

Usually implemented as a balanced search tree. The standard specifies ordered behavior and complexity, not a particular red-black-tree implementation. Iterators visit keys according to Compare.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| find / insert / erase(key) / lower_bound / upper_bound | O(log(n + 1)) |
| erase(iterator) | Amortized O(1) |
| Advance an iterator by k positions | O(k) |
| Storage | O(n), with node overhead |

## Specifications and pitfalls

- Uniqueness uses comparator equivalence: !comp(a,b) && !comp(b,a), not necessarily operator==.
- Keys cannot be modified in place through iterators. Erase/reinsert or use node handles if changing a key.
- Insertion preserves iterators/references; erase invalidates only the erased element.
- Use set.lower_bound(value), not generic std::lower_bound on set iterators: generic binary search still needs linear iterator movement.
- There is no standard O(log n) kth-element or rank API.

## Example

Standalone C++20 example:

```cpp
#include <set>
#include <iterator>
#include <cassert>

int main() {
    std::set<int> keys{7, 2, 7, 4};
    assert(keys.size() == 3);
    auto next = keys.lower_bound(3);
    assert(next != keys.end() && *next == 4);
}

```

## Practice

- [arrays/remove_duplicates_from_sorted_array.cc](../../arrays/remove_duplicates_from_sorted_array.cc)

## Interview checkpoint

**Why choose set over unordered_set?**

**Short answer:** Set maintains unique keys in comparator order with O(log n) lookup and
updates, enabling bounds queries. Use unordered_set for expected O(1) membership when
order is unnecessary, or a sorted vector for mostly static data.

## Acronyms

| Acronym | Meaning |
| --- | --- |
| API | Application Programming Interface — the contract exposed to callers. |
