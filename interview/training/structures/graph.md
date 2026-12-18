# Graphs: adjacency list, matrix and edge list

Represent arbitrary relationships, including cycles, directed edges, weights and disconnected components.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Dependency scheduling, routing, social networks and grid connectivity.
- Sparse graph traversal with adjacency lists; dense edge tests with a matrix.

**Choose something else:** Use a tree representation only if single-parent, acyclic hierarchy is a genuine invariant.

## Representation and guarantees

An adjacency list stores each vertex's outgoing neighbors. A matrix stores edge existence/weight for every vertex pair. An edge list stores explicit (from,to[,weight]) records. Let V be vertices and E stored directed edges; undirected lists usually store each edge twice.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| Adjacency-list storage / BFS / DFS | O(V + E) |
| Adjacency-list edge lookup from u | O(outdegree(u)) with vector neighbors |
| Adjacency-matrix storage / full traversal | O(V²) |
| Adjacency-matrix edge test / insertion | O(1) |
| Edge-list storage / edge lookup | O(V + E) including vertices / O(E) |

## Specifications and pitfalls

- Choose directed vs undirected and weighted vs unweighted before implementing. Parallel edges and self-loops may or may not be allowed.
- In BFS, mark a vertex visited when enqueuing, not after dequeuing, to avoid repeated queue entries.
- BFS finds shortest edge-count paths in unweighted graphs. Dijkstra requires nonnegative weights. DFS alone does not solve general shortest paths.
- Use a separate visited structure for cycles and run from every unvisited vertex when all components matter.
- A zero matrix entry cannot mean both 'no edge' and 'zero-weight edge' without an explicit convention.

## Example

Standalone C++20 example:

```cpp
#include <vector>
#include <queue>
#include <cassert>

int main() {
    const std::vector<std::vector<int>> graph{{1, 2}, {2}, {}};
    std::vector<char> seen(graph.size(), false);
    std::queue<int> pending;
    seen[0] = true;
    pending.push(0);
    while (!pending.empty()) {
        const int vertex = pending.front();
        pending.pop();
        for (const int neighbor : graph[vertex]) {
            if (!seen[neighbor]) {
                seen[neighbor] = true;
                pending.push(neighbor);
            }
        }
    }
    assert(seen[2]);
}

```

## Practice

- [data_structures/graphs/course_schedule.cc](../../data_structures/graphs/course_schedule.cc)
- [data_structures/graphs/dijkstra_shortest_path.cc](../../data_structures/graphs/dijkstra_shortest_path.cc)
- [matrices/number_of_islands.cc](../../matrices/number_of_islands.cc)

## Interview checkpoint

**When should a graph use adjacency lists instead of a matrix?**

**Short answer:** Lists store O(V + E) entries and support O(V + E) BFS/DFS, so they
suit sparse graphs. A matrix uses O(V²) space but gives O(1) edge tests; define
direction, duplicate edges and visited-state handling.

## Acronyms

| Acronym | Meaning |
| --- | --- |
| BFS | Breadth-First Search — traversal one distance/level at a time. |
| DFS | Depth-First Search — traversal exploring a branch before backtracking. |
