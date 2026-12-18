# Time-based key/value store

Look up the latest value for a key at or before a specified timestamp.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Historical configuration and snapshot-like reads.
- Versioned values with append-heavy, time-ordered ingestion.

**Choose something else:** Use map<timestamp,value> per key when out-of-order writes are required; add separate expiration/retention logic for unbounded histories.

## Representation and guarantees

A hash table maps each key to a sorted vector of (timestamp,value). Append monotonic writes and use upper-bound-style binary search for historical reads.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| set with monotonic writes | Expected amortized O(1) container work |
| get with h versions for a key | Expected O(log(h + 1)) container work |
| Storage | O(all keys + all versions), plus string bytes |

## Specifications and pitfalls

- Key hashing/copying and copying the returned string add length-dependent costs; pathological hashing can scan many keys.
- The exercise requires nondecreasing write timestamps per key. Equal latest timestamps replace the value; earlier writes throw invalid_argument.
- Different keys may be interleaved freely. Query timestamps can be in any order, including before the first write.
- Missing key/version returns nullopt; a stored empty string remains a valid result. This is not a concurrent transactional database.

## Example

API example using the implementation in [time_based_key_value_store.cc](../../data_structures/hash_tables/time_based_key_value_store.cc).
This is a usage fragment, not a standalone program; see [running examples](../README.md#running-examples).

```cpp
TimeMap history;
history.set("feature", "off", 1);
history.set("feature", "on", 4);
assert(history.get("feature", 3) == "off");
assert(history.get("feature", 4) == "on");
assert(!history.get("feature", 0));
```

## Practice

- [data_structures/hash_tables/time_based_key_value_store.cc](../../data_structures/hash_tables/time_based_key_value_store.cc)

## Interview checkpoint

**How do you return the latest value at or before a timestamp?**

**Short answer:** Keep each key's versions ordered and use upper_bound, then take its
predecessor: O(log m) search over m versions after key lookup. Writes must be
nondecreasing per key; use an ordered tree if out-of-order insertion is required.

## Acronyms

| Acronym | Meaning |
| --- | --- |
| API | Application Programming Interface — the contract exposed to callers. |
