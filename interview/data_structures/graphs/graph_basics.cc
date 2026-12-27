/*
Goal: Create an undirected, unweighted graph, insert vertices/edges, and search.
Representation: An adjacency list. adj[u] contains the neighbors of vertex u.
                Vertices have IDs 0..V-1; V = vertices, E = inserted edges.

Example in main():
     0 --- 1
     |     |
     2 --- 3 --- 4       5 (isolated)

Adjacency lists (each undirected edge is stored in BOTH directions):
     0: 1 2       1: 0 3       2: 0 3
     3: 1 2 4     4: 3         5: (empty)

Two meanings of search:
  hasEdge(0, 4) -> false: there is no DIRECT edge.
  search(0, 4)  -> true: BFS finds a PATH, such as 0 -> 1 -> 3 -> 4.
  search(0, 5)  -> false: vertex 5 is disconnected.

BFS (breadth-first search) uses a queue; mark visited WHEN enqueuing so cycles
cannot enqueue the same vertex repeatedly. Queue front is on the left:
     Pop     Queue after adding unvisited neighbors
      0      [1, 2]
      1      [2, 3]
      2      [3]       (3 is already marked)
      3      [4]
      4      found!

Complexity:
  Create V vertices: O(V) time and space. Total graph storage: O(V + E).
  addVertex(): amortized O(1); worst O(V) if the outer vector reallocates.
  addEdge(u,v): amortized O(1); worst O(deg(u) + deg(v) + 1) on reallocation.
  hasEdge(u,v): O(deg(u) + 1) time, O(1) extra space.
  search(start,target): O(V + E) worst-case time, O(V) extra space.
  size(): O(1). print(): O(V + E) time, O(1) extra space.

Contract: Invalid vertex IDs throw out_of_range. Duplicate edges and self-loops
are allowed; a self-loop adds two entries. Searching a vertex from itself is
true (a path of length zero). For a directed graph, store only adj[u].push_back(v).
Compile: g++ -std=c++20 graph_basics.cc -o /tmp/graph_basics
Run: /tmp/graph_basics
*/
#include <bits/stdc++.h>
using namespace std;

class Graph {
    vector<vector<size_t>> adj;

    void checkVertex(size_t vertex) const {
        if (vertex >= adj.size()) throw out_of_range("invalid vertex ID");
    }

public:
    explicit Graph(size_t vertices = 0) : adj(vertices) {}

    size_t size() const { return adj.size(); }

    size_t addVertex() {
        adj.emplace_back(); // A new vertex starts with no neighbors.
        return adj.size() - 1;
    }

    void addEdge(size_t u, size_t v) {
        checkVertex(u);
        checkVertex(v);
        adj[u].push_back(v);
        adj[v].push_back(u); // Undirected: connect both ways.
    }

    bool hasEdge(size_t u, size_t v) const {
        checkVertex(u);
        checkVertex(v);
        for (size_t neighbor : adj[u]) {
            if (neighbor == v) return true;
        }
        return false;
    }

    bool search(size_t start, size_t target) const {
        checkVertex(start);
        checkVertex(target);
        vector<bool> visited(adj.size(), false);
        queue<size_t> pending;
        pending.push(start);
        visited[start] = true;

        while (!pending.empty()) {
            const size_t current = pending.front();
            pending.pop();
            if (current == target) return true;

            for (size_t neighbor : adj[current]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    pending.push(neighbor);
                }
            }
        }
        return false;
    }

    void print() const {
        for (size_t vertex = 0; vertex < adj.size(); ++vertex) {
            cout << vertex << ": ";
            for (size_t neighbor : adj[vertex]) cout << neighbor << ' ';
            cout << '\n';
        }
    }
};

int main() {
    Graph graph(5); // Vertices 0, 1, 2, 3, 4.
    const size_t isolated = graph.addVertex(); // Vertex 5.
    graph.addEdge(0, 1);
    graph.addEdge(0, 2);
    graph.addEdge(1, 3);
    graph.addEdge(2, 3);
    graph.addEdge(3, 4);

    graph.print();
    cout << boolalpha
         << "Direct edge 0 -- 4: " << graph.hasEdge(0, 4) << '\n'
         << "Path 0 -> 4: " << graph.search(0, 4) << '\n'
         << "Path 0 -> 5: " << graph.search(0, isolated) << '\n';
    assert(!graph.hasEdge(0, 4));
    assert(graph.search(0, 4));
    assert(!graph.search(0, isolated));
    return 0;
}
