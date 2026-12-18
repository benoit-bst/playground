/*
 * Goal: Decide whether two distinct array elements sum to a target; compare three approaches.
 * Example: {3, 7, 2, 9, 1}, target 10 returns true because 3 + 7 = 10.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 sum_pairs.cc -o /tmp/sum_pairs
 * Run: /tmp/sum_pairs
 */
#include <bits/stdc++.h>

using namespace std;

// O(N^2)
// O(1)
bool sum_pairs(int sum, span<const int> s) {

    const auto n = ssize(s);
    for(int i = 0; i < n; i++) {
        for(int j = i + 1; j < n; j++) {
            if((s[i] + s[j]) == sum) {
               return true;
            }
        }
    }
    return false;
}

// O(N*log(N) + N) -> O(N*log(N))
// O(1)
bool sum_pairs_with_sort(int sum, vector<int>& s) {
    // Sorting is intentional: this variant modifies its input.
    ranges::sort(s);

    /* Now look for the two candidates in
       the sorted array*/
    auto l = 0;
    auto r = ssize(s) - 1;
    while (l < r) {
        if (s[l] + s[r] == sum)
            return true;
        else if (s[l] + s[r] < sum)
            l++;
        else // A[i] + A[j] > sum
            r--;
    }
    return false;
}

// O(N)
// O(N)
bool sum_pairs_with_hash(int sum, span<const int> s)
{
    unordered_set<int> h;
    for (const int value : s) {
        const int temp = sum - value;

        if (h.contains(temp)) {
            return true;
        }

        h.insert(value);
    }
    return false;
}

int main()
{
    std::vector<int> input = {3, 7, 2, 9, 1};
    int k = 10;
    cout << sum_pairs(k, input) << endl;             // 1
    cout << sum_pairs_with_sort(k, input) << endl;   // 1
    cout << sum_pairs_with_hash(k, input) << endl;   // 1

    input = {3, 7, 2};
    k = 6;
    cout << sum_pairs(k, input) << endl;             // 0
    cout << sum_pairs_with_sort(k, input) << endl;   // 0
    cout << sum_pairs_with_hash(k, input) << endl;   // 0

    return 0;
}
