/*
 * Goal: Count unordered ways to make a target using unlimited coins of positive, distinct denominations.
 * Example: Coins {1, 2, 3}, target 4 have 4 ways: 1+1+1+1, 1+1+2, 2+2, 1+3.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 coin_change.cc -o /tmp/coin_change
 * Run: /tmp/coin_change
 */
// Recursive C++ program for
// coin change problem.
#include <bits/stdc++.h>
using namespace std;

// Preconditions: positive, distinct coin values; counts fit in int.
// Recursive
// exponential time !!!!!
int rec_count(span<const int> S, int total)
{
    const int m = static_cast<int>(S.size());

    // If n is 0 then there is 1 solution
    // (do not include any coin)
    if (total == 0)
        return 1;

    // If n is less than 0 then no
    // solution exists
    if (total < 0)
        return 0;

    // If there are no coins and total
    // is greater than 0, then no
    // solution exist
    if (m <= 0 && total >= 1)
        return 0;

    // count is sum of solutions (i)
    // including S[m-1] (ii) excluding S[m-1]
    return rec_count(S.first(m - 1), total) +
           rec_count(S, total - S[m - 1]);
}

int count(span<const int> S, int n, int target)
{
    // if the total is 0, return 1 (solution found)
    if (target == 0) {
        return 1;
    }

    // return 0 (solution does not exist) if total becomes negative,
    // no elements are left
    if (target < 0 || n < 0) {
        return 0;
    }

    // Case 1. Include current coin `S[n]` in solution and recur
    // with remaining change `target-S[n]` with the same number of coins
    int include = count(S, n, target - S[n]);

    // Case 2. Exclude current coin `S[n]` from solution and recur
    // for remaining coins `n-1`
    int exclude = count(S, n - 1, target);

    // return total ways by including or excluding current coin
    return include + exclude;
}

// O(m*n)
int dp_count(span<const int> S, int n)
{
     if (n < 0)
         return 0;
     // table[i] will be storing the number of solutions for
     // value i. We need n+1 rows as the table is constructed
     // in bottom up manner using the base case (n = 0)
     vector<int> table(n + 1, 0);
     // Base case (If given value is 0)
     table[0] = 1;
     // Pick all coins one by one and update the table[] values
     // after the index greater than or equal to the value of the
     // picked coin
     for (const int coin : S) {
        for (int j = coin; j <= n; j++) {
            table[j] += table[j - coin];
        }
     }
     return table[n];
}


int main()
{
    vector<int> arr = { 1, 2, 3 };
    int m = static_cast<int>(arr.size());
    cout << " " << rec_count(arr, 4) << endl;
    cout << " " << count(arr, m - 1, 4) << endl;
    cout << " " << dp_count(arr, 4) << endl;

    arr = { 1, 2 };
    cout << " " << rec_count(arr, 20) << endl;
    cout << " " << dp_count(arr, 20) << endl;

    return 0;
}

