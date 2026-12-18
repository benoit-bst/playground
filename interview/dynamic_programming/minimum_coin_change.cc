/*
 * Goal: Find the minimum coins needed to make an amount, with unlimited reuse.
 * Unlike coin_change.cc, this minimizes the count instead of counting combinations.
 * Example: Coins {1, 2, 5}, amount 11 need 3 coins (5 + 5 + 1).
 * Coins {2}, amount 3 return -1 because no solution exists.
 * Difficulty: Medium. Time: O(amount * coin_count). Extra space: O(amount).
 * Contract: Amount is nonnegative, coin values are positive; otherwise throw
 * invalid_argument. Amount zero needs 0 coins, even with no denominations.
 * The DP table must fit in memory. Duplicate denominations are allowed.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 minimum_coin_change.cc -o /tmp/minimum_coin_change
 * Run: /tmp/minimum_coin_change
 */
#include <bits/stdc++.h>

using namespace std;

int minimum_coin_change(span<const int> coins, int amount)
{
    if (amount < 0)
        throw invalid_argument("amount must be nonnegative");
    for (const int coin : coins)
        if (coin <= 0)
            throw invalid_argument("coin values must be positive");

    // -1 marks unreachable amounts, avoiding an amount + 1 integer sentinel.
    vector<int> minimum(static_cast<size_t>(amount) + 1, -1);
    minimum[0] = 0;
    for (size_t total = 1; total < minimum.size(); ++total) {
        for (const int coin : coins) {
            const auto value = static_cast<size_t>(coin);
            if (value <= total && minimum[total - value] != -1) {
                const int candidate = minimum[total - value] + 1;
                if (minimum[total] == -1 || candidate < minimum[total])
                    minimum[total] = candidate;
            }
        }
    }
    return minimum.back();
}

int main()
{
    const auto coins = array{1, 2, 5};
    cout << minimum_coin_change(coins, 11) << '\n'; // 3
    return 0;
}
