/*
Goal: Maximize the money taken from a row of houses without taking from two
      adjacent houses. This is the linear variant, not the circular variant.
Example: [2, 7, 9, 3, 1] -> 12 (2 + 9 + 1).
Difficulty: Medium. Time: O(n). Extra space: O(1).
Contract: Amounts are nonnegative; negatives throw invalid_argument.
          Empty input gives 0. Input length fits int; result uses long long.
Approach: For each house, choose between skipping it (best through previous
          house) and taking it (amount + best through two houses ago).
Compile (from this directory): g++ -std=c++20 house_robber.cc -o /tmp/house_robber
Run: /tmp/house_robber
*/
#include <bits/stdc++.h>
using namespace std;

long long rob_houses(span<const int> amounts) {
    long long previous = 0;
    long long two_back = 0;
    for (const int amount : amounts) {
        if (amount < 0) throw invalid_argument("amounts must be nonnegative");
        const long long current = max(previous, two_back + amount);
        two_back = previous;
        previous = current;
    }
    return previous;
}

int main() {
    const array amounts{2, 7, 9, 3, 1};
    cout << rob_houses(amounts) << '\n'; // 12
    return 0;
}
