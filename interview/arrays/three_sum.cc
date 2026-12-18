/*
Goal: Return all unique value triplets whose sum is zero, using distinct indices.
Example: [-1, 0, 1, 2, -1, -4] -> [[-1, -1, 2], [-1, 0, 1]].
Difficulty: Medium. Time: O(n^2). Extra space: O(n), excluding output.
Contract: Input is preserved. Triplets and output are sorted lexicographically;
          duplicates appear once. Widen addition before summing int values.
Approach: Sort a copy, fix the first value, then move two pointers inward.
          Skip equal values so different index choices do not repeat triplets.
Compile (from this directory): g++ -std=c++20 three_sum.cc -o /tmp/three_sum
Run: /tmp/three_sum
*/
#include <bits/stdc++.h>
using namespace std;

vector<array<int, 3>> three_sum(span<const int> values) {
    vector<int> sorted(values.begin(), values.end());
    sort(sorted.begin(), sorted.end());
    vector<array<int, 3>> result;
    for (size_t first = 0; first + 2 < sorted.size(); ++first) {
        if (first > 0 && sorted[first] == sorted[first - 1]) continue;
        size_t left = first + 1;
        size_t right = sorted.size() - 1;
        while (left < right) {
            const long long sum = static_cast<long long>(sorted[first])
                                + sorted[left] + sorted[right];
            if (sum < 0) {
                ++left;
            } else if (sum > 0) {
                --right;
            } else {
                result.push_back({sorted[first], sorted[left], sorted[right]});
                const int low = sorted[left];
                const int high = sorted[right];
                while (left < right && sorted[left] == low) ++left;
                while (left < right && sorted[right] == high) --right;
            }
        }
    }
    return result;
}

int main() {
    const array values{-1, 0, 1, 2, -1, -4};
    for (const auto& triplet : three_sum(values)) {
        cout << triplet[0] << ' ' << triplet[1] << ' ' << triplet[2] << '\n';
    }
    return 0;
}
