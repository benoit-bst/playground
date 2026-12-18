/*
Goal: Find shortest distances from one source in a directed weighted graph.
Example: 0->1 (4), 0->2 (1), 2->1 (2), isolated 3; source 0
         -> [0, 3, 1, unreachable].
Difficulty: Medium. Time: O(V + E log(E + 1)). Extra space: O(V + E).
          The lazy heap may hold O(E) entries; for simple graphs the usual
          bound is O((V + E) log(V + 1)).
Contract: Adjacency entries are (destination, weight). Weights are nonnegative
          ints; invalid endpoints, negative weights or an invalid source throw
          invalid_argument, even in unreachable components. Vertex count fits
          int. Distances use long long; nullopt means unreachable.
Approach: A min-heap expands the closest vertex. Push improved distances and
          discard stale entries; negative edges would invalidate this strategy.
Compile (from this directory): g++ -std=c++20 dijkstra_shortest_path.cc -o /tmp/dijkstra_shortest_path
Run: /tmp/dijkstra_shortest_path
*/
#include <bits/stdc++.h>
using namespace std;

vector<optional<long long>> dijkstra_shortest_paths(
        span<const vector<pair<int, int>>> graph, int source) {
    if (source < 0 || static_cast<size_t>(source) >= graph.size()) {
        throw invalid_argument("invalid source");
    }
    for (const auto& edges : graph) {
        for (const auto& [destination, weight] : edges) {
            if (destination < 0 || static_cast<size_t>(destination) >= graph.size()
                || weight < 0) {
                throw invalid_argument("invalid edge endpoint or negative weight");
            }
        }
    }
    vector<optional<long long>> distances(graph.size());
    using Entry = pair<long long, int>;
    priority_queue<Entry, vector<Entry>, greater<Entry>> pending;
    distances[source] = 0;
    pending.emplace(0, source);
    while (!pending.empty()) {
        const auto [distance, vertex] = pending.top();
        pending.pop();
        if (distance != distances[vertex]) continue;
        for (const auto& [next, weight] : graph[vertex]) {
            const long long candidate = distance + weight;
            if (!distances[next] || candidate < *distances[next]) {
                distances[next] = candidate;
                pending.emplace(candidate, next);
            }
        }
    }
    return distances;
}

int main() {
    const vector<vector<pair<int, int>>> graph{{{1, 4}, {2, 1}}, {}, {{1, 2}}, {}};
    for (const auto distance : dijkstra_shortest_paths(graph, 0)) {
        if (distance) cout << *distance << ' ';
        else cout << "unreachable ";
    }
    cout << '\n';
    return 0;
}
