/*
Goal: Count nonempty contiguous subarrays whose sum equals a target.
Example: [1, 1, 1], target 2 -> 2; [1, -1, 0], target 0 -> 3.
Difficulty: Medium. Expected time: O(n). Extra space: O(n).
Contract: Negative values and zeros are allowed. Empty input gives 0.
          Input length fits int; prefix sums and counts use long long.
Approach: If current prefix sum is s, each earlier prefix s - target starts
          a matching subarray. Seed prefix 0 once, and query before inserting
          the current prefix so an empty subarray is never counted.
Compile (from this directory): g++ -std=c++20 subarray_sum_equals_k.cc -o /tmp/subarray_sum_equals_k
Run: /tmp/subarray_sum_equals_k
*/
#include <bits/stdc++.h>
using namespace std;

long long count_subarrays_with_sum(span<const int> values, int target) {
    unordered_map<long long, long long> frequencies{{0, 1}};
    long long prefix = 0;
    long long count = 0;
    for (const int value : values) {
        prefix += value;
        const auto found = frequencies.find(prefix - target);
        if (found != frequencies.end()) count += found->second;
        ++frequencies[prefix];
    }
    return count;
}

int main() {
    const array values{1, 1, 1};
    cout << count_subarrays_with_sum(values, 2) << '\n'; // 2
    return 0;
}
