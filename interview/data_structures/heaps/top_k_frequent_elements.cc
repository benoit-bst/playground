/*
 * Goal: Return the k most frequent distinct values using a frequency map and
 * a min-heap of at most k entries.
 * Example: {1, 1, 1, 2, 2, 3}, k = 2 gives {1, 2}.
 * Difficulty: Medium. Expected time: O(n + u * log(k + 1)), where u is the
 * distinct count; O(n log k) for k >= 2. Space: O(u + k). Hashing is average-case.
 * Contract: Return decreasing frequency, then decreasing value for ties.
 * k = 0 returns {}; negative k or k > distinct count throws invalid_argument.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 top_k_frequent_elements.cc -o /tmp/top_k_frequent_elements
 * Run: /tmp/top_k_frequent_elements
 */
#include <bits/stdc++.h>

using namespace std;

vector<int> top_k_frequent_elements(span<const int> values, int k)
{
    if (k < 0)
        throw invalid_argument("k must be nonnegative");
    if (k == 0)
        return {};

    unordered_map<int, size_t> frequencies;
    for (const int value : values)
        ++frequencies[value];
    if (static_cast<size_t>(k) > frequencies.size())
        throw invalid_argument("k exceeds distinct value count");

    using Entry = pair<size_t, int>; // Higher (frequency, value) ranks better.
    priority_queue<Entry, vector<Entry>, greater<>> best;
    for (const auto& [value, frequency] : frequencies) {
        best.emplace(frequency, value);
        if (best.size() > static_cast<size_t>(k))
            best.pop(); // Discard the weakest candidate.
    }

    vector<int> result(best.size());
    for (size_t end = result.size(); end > 0; --end) {
        result[end - 1] = best.top().second;
        best.pop();
    }
    return result;
}

int main()
{
    const auto values = array{1, 1, 1, 2, 2, 3};
    for (const int value : top_k_frequent_elements(values, 2))
        cout << value << ' ';
    cout << '\n'; // 1 2
    return 0;
}
