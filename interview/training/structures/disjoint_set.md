# Disjoint-set union — Union-Find

Maintain a partition of elements into disjoint connected components as new connections arrive.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Undirected cycle detection and Kruskal's minimum spanning tree.
- Incremental connectivity and grouping accounts with shared identities.

**Choose something else:** Use BFS/DFS when you need paths or one static connectivity pass; use specialized dynamic-connectivity techniques for removals.

## Representation and guarantees

Each element has a parent; roots identify components. Union by size/rank attaches a smaller tree under a larger one. Path compression shortens future find paths. This is a structure for connectivity, not a representation of all graph edges.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| Initialize V elements | O(V) |
| find / unite with both optimizations | Amortized O(α(V)), inverse Ackermann |
| One operation without amortized averaging | Can exceed O(1); logarithmic-height trees before compression |
| Storage | O(V) |

## Specifications and pitfalls

- A failed union means both endpoints were already connected; adding that undirected edge closes a cycle.
- Union-Find does not retrieve the actual path between nodes and does not handle arbitrary edge deletions without different algorithms.
- Directed-cycle detection needs another approach, such as DFS colors or topological sorting.
- The linked exercise uses labels 1..V, validates endpoints and returns the first cycle-closing edge. Repeated edges and self-loops also count.

## Example

API example using the implementation in [redundant_connection.cc](../../data_structures/graphs/redundant_connection.cc).
This is a usage fragment, not a standalone program; see [running examples](../README.md#running-examples).

```cpp
const std::array edges{std::pair{1, 2}, std::pair{2, 3}, std::pair{1, 3}};
const auto redundant = redundant_connection(3, edges);
assert((redundant == std::pair{1, 3}));
```

## Practice

- [data_structures/graphs/redundant_connection.cc](../../data_structures/graphs/redundant_connection.cc)

## Interview checkpoint

**Why are Union-Find operations almost constant time?**

**Short answer:** Parent forests with path compression and union by size/rank give
amortized O(α(n)) operations. They answer incremental connectivity, not paths or general
edge deletion; use BFS/DFS for one static traversal and validate vertex IDs.

## Acronyms

| Acronym | Meaning |
| --- | --- |
| API | Application Programming Interface — the contract exposed to callers. |
| BFS | Breadth-First Search — traversal one distance/level at a time. |
| DFS | Depth-First Search — traversal exploring a branch before backtracking. |
