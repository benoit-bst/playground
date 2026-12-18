/*
 * Goal: Find the kth largest element using a min-heap containing k candidates.
 * Example: {3, 2, 1, 5, 6, 4}, k = 2 gives 5.
 * Difficulty: Medium. Time: O(n log(k + 1)), O(n log k) for k >= 2.
 * Extra space: O(k). Input is not modified. Duplicates count separately.
 * Contract: k is one-based; k <= 0 or k > input size throws invalid_argument.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 kth_largest_element.cc -o /tmp/kth_largest_element
 * Run: /tmp/kth_largest_element
 */
#include <bits/stdc++.h>

using namespace std;

int kth_largest_element(span<const int> values, int k)
{
    if (k <= 0 || static_cast<size_t>(k) > values.size())
        throw invalid_argument("k must be between 1 and input size");

    priority_queue<int, vector<int>, greater<>> largest;
    for (const int value : values) {
        if (largest.size() < static_cast<size_t>(k)) {
            largest.push(value);
        } else if (value > largest.top()) {
            largest.pop();
            largest.push(value);
        }
    }
    // The smallest of the k largest values has exactly the desired rank.
    return largest.top();
}

int main()
{
    const auto values = array{3, 2, 1, 5, 6, 4};
    cout << kth_largest_element(values, 2) << '\n'; // 5
    return 0;
}
