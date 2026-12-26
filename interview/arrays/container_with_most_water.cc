/*
Goal: Choose two vertical lines that hold the most water between them.
Example: [1, 8, 6, 2, 5, 4, 8, 3, 7] -> 49 (indices 1 and 8).
Difficulty: Medium. Time: O(n). Extra space: O(1).
Contract: Heights are nonnegative; negative heights throw invalid_argument.
          Fewer than two lines give 0. Input length fits int; area fits long long.
          This is NOT the sum of trapped rain water between all bars.
Approach: Start at both ends. Only moving the shorter line can improve the
          limiting height enough to compensate for a smaller width.
Compile (from this directory): g++ -std=c++20 container_with_most_water.cc -o /tmp/container_with_most_water
Run: /tmp/container_with_most_water

We maximize -> The area is width × shorter height = (8 - 1) × min(8, 7) = 7 × 7 = 49
*/
#include <bits/stdc++.h>
using namespace std;

long long max_container_area(span<const int> heights) {
    for (const int height : heights) {
        if (height < 0) throw invalid_argument("heights must be nonnegative");
    }
    if (heights.size() < 2) return 0;
    size_t left = 0;
    size_t right = heights.size() - 1;
    long long best = 0;
    while (left < right) {
        const long long area = static_cast<long long>(right - left)
                             * min(heights[left], heights[right]);
        best = max(best, area);
        if (heights[left] <= heights[right]) ++left;
        else --right;
    }
    return best;
}

int main() {
    const array heights{1, 8, 6, 2, 5, 4, 8, 3, 7};
    cout << max_container_area(heights) << '\n'; // 49
    return 0;
}
