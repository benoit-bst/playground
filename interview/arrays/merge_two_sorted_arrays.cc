/*
 * Goal: Merge two ascending sorted arrays, retaining duplicates, in one scan.
 * Example: {1, 3, 5} and {2, 3, 6} become {1, 2, 3, 3, 5, 6}.
 * Difficulty: Easy. Time: O(n + m). Output space: O(n + m); extra space: O(1).
 * Contract: Inputs are already sorted and are not modified; either may be empty.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 merge_two_sorted_arrays.cc -o /tmp/merge_two_sorted_arrays
 * Run: /tmp/merge_two_sorted_arrays
 */
#include <bits/stdc++.h>

using namespace std;

vector<int> merge_two_sorted_arrays(span<const int> first, span<const int> second)
{
    vector<int> merged;
    merged.reserve(first.size() + second.size());
    size_t left = 0;
    size_t right = 0;

    // The smaller unconsumed head is always the next output value.
    while (left < first.size() && right < second.size()) {
        if (first[left] <= second[right])
            merged.push_back(first[left++]);
        else
            merged.push_back(second[right++]);
    }
    while (left < first.size())
        merged.push_back(first[left++]);
    while (right < second.size())
        merged.push_back(second[right++]);
    return merged;
}

int main()
{
    const auto first = array{1, 3, 5};
    const auto second = array{2, 3, 6};
    for (const int value : merge_two_sorted_arrays(first, second))
        cout << value << ' ';
    cout << '\n'; // 1 2 3 3 5 6
    return 0;
}
