/*
 * Goal: Find a cycle visiting each graph vertex exactly once before returning to the start.
 * Example: A triangle with edges 0-1, 1-2, 2-0 has Hamiltonian cycle 0 -> 1 -> 2 -> 0.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 hamiltonian_cycle.cc -o /tmp/hamiltonian_cycle
 * Run: /tmp/hamiltonian_cycle
 */
#include <bits/stdc++.h>

using namespace std;

// Number of vertices in the graph
#define V 5

void printSolution(vector<int>& path);

/* A utility function to check if
the vertex v can be added at index 'pos'
in the Hamiltonian Cycle constructed
so far (stored in 'path[]') */
bool isSafe(int v, vector<vector<bool>>& graph, vector<int> path, int pos)
{
    /* Check if this vertex is an adjacent
    vertex of the previously added vertex. */
    if (graph [path[pos - 1]][ v ] == 0)
        return false;

    /* Check if the vertex has already been included.
    This step can be optimized by creating
    an array of size V */
    for (int i = 0; i < pos; i++)
        if (path[i] == v)
            return false;

    return true;
}

/* A recursive utility function
to solve hamiltonian cycle problem */
bool hamCycleUtil(vector<vector<bool>>& graph, vector<int>& path, int pos)
{
    /* base case: If all vertices are
    included in Hamiltonian Cycle */
    if (pos == graph.size())
    {
        // And if there is an edge from the
        // last included vertex to the first vertex
        if (graph[path[pos - 1]][path[0]] == 1)
            return true;
        else
            return false;
    }

    // Try different vertices as a next candidate
    // in Hamiltonian Cycle. We don't try for 0 as
    // we included 0 as starting point in hamCycle()
    for (int v = 1; v < graph.size(); v++)
    {
        /* Check if this vertex can be added
        // to Hamiltonian Cycle */
        if (isSafe(v, graph, path, pos))
        {
            path[pos] = v;

            /* recur to construct rest of the path */
            if (hamCycleUtil (graph, path, pos + 1) == true)
                return true;

            path[pos] = -1; // BACKTRACK
        }
    }

    /* If no vertex can be added to
    Hamiltonian Cycle constructed so far,
    then return false */
    return false;
}

/* This function solves the Hamiltonian Cycle problem
using Backtracking. It mainly uses hamCycleUtil() to
solve the problem. It returns false if there is no
Hamiltonian Cycle possible, otherwise return true
and prints the path. Please note that there may be
more than one solutions, this function prints one
of the feasible solutions. */
bool hamCycle(vector<vector<bool>>& graph)
{
    std::vector<int> path(graph.size(), -1);

    /* Let us put vertex 0 as the first vertex in the path.
    If there is a Hamiltonian Cycle, then the path can be
    started from any point of the cycle as the graph is undirected */
    path[0] = 0;
    if (hamCycleUtil(graph, path, 1) == false )
    {
        cout << "\nSolution does not exist";
        return false;
    }

    printSolution(path);
    return true;
}

/* A utility function to print solution */
void printSolution(vector<int>& path)
{
    cout << "Solution Exists:"
            " Following is one Hamiltonian Cycle \n";
    for (auto& _val : path)
        cout << _val << " ";

    // Let us print the first vertex again
    // to show the complete cycle
    cout << path[0] << " ";
    cout << endl;
}

// Driver Code
int main()
{
    /* Let us create the following graph
        (0)--(1)--(2)
        |    / \   |
        |   /   \  |
        |  /     \ |
        (3)-------(4) */
    vector<vector<bool>> graph1 = {{0, 1, 0, 1, 0},
                                   {1, 0, 1, 1, 1},
                                   {0, 1, 0, 0, 1},
                                   {1, 1, 0, 0, 1},
                                   {0, 1, 1, 1, 0}};

    // Print the solution
    hamCycle(graph1);

    /* Let us create the following graph
    (0)--(1)--(2)
    |    / \   |
    |   /   \  |
    |  /     \ |
    (3)       (4) */
    vector<vector<bool>> graph2 = {{0, 1, 0, 1, 0},
                                   {1, 0, 1, 1, 1},
                                   {0, 1, 0, 0, 1},
                                   {1, 1, 0, 0, 0},
                                   {0, 1, 1, 0, 0}};

    // Print the solution
    hamCycle(graph2);

    return 0;
}
