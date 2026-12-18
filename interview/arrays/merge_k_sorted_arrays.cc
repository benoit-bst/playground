/*
 * Goal: Merge multiple sorted arrays into one sorted output, retaining duplicates.
 * Example: {{1, 4}, {2, 3}, {}} becomes {1, 2, 3, 4}.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 merge_k_sorted_arrays.cc -o /tmp/merge_k_sorted_arrays
 * Run: /tmp/merge_k_sorted_arrays
 */
#include <bits/stdc++.h>

using namespace std;

// O(M log M) time, O(M) output space, where M is the total element count.
void mergeKArrays(span<const vector<int>> arr, vector<int>& output)
{
    output.clear();
    ranges::copy(arr | views::join, back_inserter(output));
    ranges::sort(output);
}

// O(M log K) time, O(K) heap space in addition to the output.
// Each input row must already be sorted.
void mergeKArrays_heap(span<const vector<int>> arr, vector<int>& output)
{
    using Entry = tuple<int, size_t, size_t>; // value, row, column
    priority_queue<Entry, vector<Entry>, greater<>> pending;
    output.clear();

    for (size_t row = 0; row < arr.size(); ++row) {
        if (!arr[row].empty())
            pending.emplace(arr[row].front(), row, 0);
    }

    while (!pending.empty()) {
        const auto [value, row, column] = pending.top();
        pending.pop();
        output.push_back(value);

        if (column + 1 < arr[row].size())
            pending.emplace(arr[row][column + 1], row, column + 1);
    }
}

int main()
{
    {
        vector<vector<int>> arr = {
            {1, 2, 3, 4, 5},
            {6, 7, 8, 9, 10},
            {11, 12, 13}
        };
        vector<int> output;

        mergeKArrays(arr, output);

        for (const int value : output) {
            cout << value << " ";
        } cout << endl;
    }
    {
        vector<vector<int>> arr = {
            {1, 2, 3, 4, 5},
            {6, 7, 8, 9, 10},
            {11, 12, 13}
        };
        vector<int> output;

        mergeKArrays_heap(arr, output);

        for (const int value : output) {
            cout << value << " ";
        } cout << endl;
    }
	return 0;
}
