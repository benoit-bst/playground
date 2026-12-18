/*
 * Goal: Decide whether two distinct array elements sum to a target.
 * Compare a quadratic scan with sorting followed by a two-pointer search.
 * Example: {1, 4, 45, 6, 10, -8}, target 16 returns true (6 + 10);
 * target 8 returns false.
 *
 * Compile from this directory: g++ -std=c++20 sum_of_two_values.cc -o sum_of_two_values
 * Run: ./sum_of_two_values
 */
#include <bits/stdc++.h>

using namespace std;

// O(N^2)
bool sum_of_two_values(span<const int> in, int sum) {

    const auto n = ssize(in);
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (in[i] + in[j] == sum) {
                return true;
            }
        }
    }
    return false;
}

// O(N + N*log(N)) -> O(N*log(N))
bool sum_of_two_values_2(vector<int> in, int sum) {

    ranges::sort(in);

    int l_idx = 0;
    auto r_idx = ssize(in) - 1;

    while (l_idx < r_idx) {
        if (in[l_idx] + in[r_idx] == sum) {
            return true;
        } else if (in[l_idx] + in[r_idx] < sum) {
            l_idx++;

        } else {
            r_idx--;
        }
    }
    return false;
}

int main()
{
    vector<int> in = { 1, 4, 45, 6, 10, -8 };
    int sum = 16;
    cout << sum_of_two_values(in, sum) << endl; // Yes
    cout << sum_of_two_values_2(in, sum) << endl; // Yes
    sum = 8;
    cout << sum_of_two_values(in, sum) << endl; // No
    cout << sum_of_two_values_2(in, sum) << endl; // No

    return 0;
}
