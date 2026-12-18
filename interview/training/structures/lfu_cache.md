# Least-frequently-used cache — LFU

Evict the least frequently accessed item, using an explicit tie-breaking rule when several frequencies match.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Workloads with recurring popular items whose recency alone is insufficient.
- Advanced cache-design interviews after mastering LRU.

**Choose something else:** Prefer LRU for a simpler policy and implementation unless frequency-based eviction is justified.

## Representation and guarantees

An optimized design uses a key-to-entry hash map plus frequency-to-list buckets. Every access moves an entry from frequency f to f+1. Track the smallest occupied frequency; use recency within a bucket to break ties.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| Optimized get / put | Expected O(1), subject to hash-table assumptions |
| Legacy linked exercise miss/insertion/eviction | O(capacity), scanning a vector |
| Legacy hit | Expected O(1), worst O(capacity) hash lookup |
| Storage | O(capacity) |

## Specifications and pitfalls

- Specify whether reads and writes count as accesses, how ties are broken, and how counters age or avoid overflow.
- A common policy evicts the least-recently-used item among entries with the minimum frequency. That requires ordering within each frequency bucket.
- The existing exercise is a legacy scan-based reference-count demo, NOT the optimized design above. It does not implement an explicit LRU tie-break.
- Its zero-capacity path is unsafe, negative capacity is not validated, and signed frequency counters can overflow. Do not treat it as a production cache or copy its edge-case behavior.
- LFU and LRU optimize different locality assumptions. Aging/decay is often needed so old popularity does not dominate forever.

## Example

A policy trace (not C++):

```text
capacity = 2; increment frequency on each access; LRU breaks frequency ties
put A:1 -> A(f=1)
put B:2 -> A(f=1), B(f=1)
get A   -> A(f=2), B(f=1)
put C:3 -> evict B, keep A(f=2), C(f=1)
This is the specified policy, not a claim that the legacy demo implements it.
```

## Practice

- [data_structures/caches/lfu.cc](../../data_structures/caches/lfu.cc)

## Interview checkpoint

**Does the repository's LFU example provide O(1) eviction?**

**Short answer:** No: the legacy example scans O(capacity) entries on a full-cache miss
and lacks an LRU tie-break. An optimized LFU uses frequency buckets and recency lists
for expected O(1) operations; choose LRU when recency alone is sufficient.

## Acronyms

| Acronym | Meaning |
| --- | --- |
| LFU | Least Frequently Used — eviction policy preferring the lowest access count. |
| LRU | Least Recently Used — evicts the entry unused for the longest time. |
