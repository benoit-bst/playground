/*
 * Goal: Count islands of '1' cells in a rectangular '0'/'1' grid using DFS.
 * Cells connect horizontally or vertically, never diagonally.
 * Example: {"11000", "11000", "00100", "00011"} contains 3 islands.
 * Difficulty: Medium. Time: O(rows * columns). Extra space: O(rows * columns).
 * Contract: The grid is not modified; empty grids return 0. Ragged rows and
 * nonbinary characters throw invalid_argument. The island count fits in int.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 number_of_islands.cc -o /tmp/number_of_islands
 * Run: /tmp/number_of_islands
 */
#include <bits/stdc++.h>

using namespace std;

int number_of_islands(span<const string> grid)
{
    if (grid.empty())
        return 0;
    const size_t columns = grid.front().size();
    for (const auto& row : grid) {
        if (row.size() != columns)
            throw invalid_argument("grid must be rectangular");
        for (const char cell : row)
            if (cell != '0' && cell != '1')
                throw invalid_argument("grid must contain only 0 and 1");
    }

    vector<vector<bool>> visited(grid.size(), vector<bool>(columns, false));
    vector<pair<size_t, size_t>> pending;
    const auto visit = [&](size_t row, size_t column) {
        if (!visited[row][column] && grid[row][column] == '1') {
            visited[row][column] = true; // Mark on insertion, not on removal.
            pending.emplace_back(row, column);
        }
    };

    int islands = 0;
    for (size_t row = 0; row < grid.size(); ++row) {
        for (size_t column = 0; column < columns; ++column) {
            if (visited[row][column] || grid[row][column] == '0')
                continue;
            ++islands;
            visit(row, column);
            // An explicit stack avoids overflowing the call stack on large islands.
            while (!pending.empty()) {
                const auto [r, c] = pending.back();
                pending.pop_back();
                if (r > 0) visit(r - 1, c);
                if (r + 1 < grid.size()) visit(r + 1, c);
                if (c > 0) visit(r, c - 1);
                if (c + 1 < columns) visit(r, c + 1);
            }
        }
    }
    return islands;
}

int main()
{
    const vector<string> grid{"11000", "11000", "00100", "00011"};
    cout << number_of_islands(grid) << '\n'; // 3
    return 0;
}
