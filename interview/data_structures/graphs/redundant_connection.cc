/*
Goal: Find the first undirected edge whose endpoints are already connected.
Example: [(1, 2), (1, 3), (2, 3)] -> (2, 3).
Difficulty: Medium. Time: O(V + E * alpha(V)). Extra space: O(V).
Contract: Labels are [1, vertex_count]. Invalid count/endpoints throw
          invalid_argument. Return nullopt if no cycle-closing edge exists.
          All endpoints are validated first. Self-loops and repeated edges
          close cycles too. For a tree plus one extra edge, this returns the
          last edge in input order that can be removed to restore a tree.
Approach: Union-Find with path compression and union by size. Failed unions
          identify edges that connect vertices already in the same component.
Compile (from this directory): g++ -std=c++20 redundant_connection.cc -o /tmp/redundant_connection
Run: /tmp/redundant_connection
*/
#include <bits/stdc++.h>
using namespace std;

optional<pair<int, int>> redundant_connection(
        int vertex_count, span<const pair<int, int>> edges) {
    if (vertex_count < 0) throw invalid_argument("negative vertex count");
    for (const auto& [first, second] : edges) {
        if (first < 1 || first > vertex_count || second < 1 || second > vertex_count) {
            throw invalid_argument("invalid edge endpoint");
        }
    }
    const size_t slots = static_cast<size_t>(vertex_count) + 1;
    vector<int> parent(slots);
    for (size_t vertex = 0; vertex < slots; ++vertex) {
        parent[vertex] = static_cast<int>(vertex);
    }
    vector<size_t> sizes(slots, 1);
    const auto find = [&](int vertex) {
        while (vertex != parent[vertex]) {
            parent[vertex] = parent[parent[vertex]];
            vertex = parent[vertex];
        }
        return vertex;
    };
    for (const auto& [first, second] : edges) {
        int left = find(first);
        int right = find(second);
        if (left == right) return pair{first, second};
        if (sizes[left] < sizes[right]) swap(left, right);
        parent[right] = left;
        sizes[left] += sizes[right];
    }
    return nullopt;
}

int main() {
    const array edges{pair{1, 2}, pair{1, 3}, pair{2, 3}};
    const auto edge = redundant_connection(3, edges);
    if (edge) cout << edge->first << ' ' << edge->second << '\n'; // 2 3
    return 0;
}
