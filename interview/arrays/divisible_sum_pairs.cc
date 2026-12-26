/*
 * Goal: Count index pairs i < j whose values sum to a multiple of k.
 * Example: {3, 7, 2, 9, 1}, k = 3 gives 3 pairs: (3,9), (7,2), (2,1).
 *
 * Compile (GCC, from this directory): g++ -std=c++20 divisible_sum_pairs.cc -o /tmp/divisible_sum_pairs
 * Run: /tmp/divisible_sum_pairs
 */
#include <iostream>
#include <stdexcept>
#include <vector>

using namespace std;

// O(N + K) time, O(K) auxiliary space.
long long divisible_sum_pairs(int k, const vector<int>& values) {
    if (k <= 0)
        throw invalid_argument("k must be positive");
    vector<long long> remainder_count(k, 0);
    long long pairs = 0;

    for (const int value : values) {
        int remainder = value % k;
        if (remainder < 0) remainder += k;
        const int complement = (k - remainder) % k;

        pairs += remainder_count[complement];
        ++remainder_count[remainder];
    }

    return pairs;
}

// Original brute-force implementation: O(N^2) time, O(1) auxiliary space.
long long divisible_sum_pairs_brute_force(int k, const vector<int>& values) {
    if (k <= 0)
        throw invalid_argument("k must be positive");
    long long pairs = 0;
    for (size_t i = 0; i < values.size(); ++i) {
        for (size_t j = i + 1; j < values.size(); ++j) {
            if ((static_cast<long long>(values[i]) + values[j]) % k == 0) {
                ++pairs;
            }
        }
    }
    return pairs;
}

int main()
{
    std::vector<int> input = {3, 7, 2, 9, 1};
    int k = 3;
    cout << divisible_sum_pairs(k, input) << endl;   // 3 + 9, 7 + 2, 2 + 1

    input = {3, 7, 2};
    k = 2;
    cout << divisible_sum_pairs(k, input) << endl;   // 7 + 3

    return 0;
}
