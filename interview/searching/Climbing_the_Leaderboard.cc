/*
 * Goal: Compute dense leaderboard ranks for new scores; equal existing scores share a rank.
 * Example: Ranked {100,100,50,40,40,20,10}, player {5,25,50,120} gives ranks {6,4,2,1}.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 Climbing_the_Leaderboard.cc -o /tmp/Climbing_the_Leaderboard
 * Run: /tmp/Climbing_the_Leaderboard
 */
#include <bits/stdc++.h>

using namespace std;


vector<int> climbingLeaderboard(vector<int> ranked, span<const int> player) {

    vector<int> position(player.size());
    ranges::sort(ranked);

    for (size_t i = 0; i < player.size(); ++i) {

        // erase duplicate
        const auto duplicates = ranges::unique(ranked);
        ranked.erase(duplicates.begin(), duplicates.end());

        for (auto val : ranked)
            cout << val << " ";
        cout << endl;

        auto upper1 = ranges::upper_bound(ranked, player[i]);
        position[i] = ranked.size() - (upper1 - ranked.begin()) + 1;
        cout << position[i]<< endl;
        ranked.insert (upper1, player[i] );
    }
    return position;
}

// c++ -std=c++20 Climbing_the_Leaderboard.cc
int main()
{
    vector<int> ranked = {100, 100, 50, 40, 40, 20, 10};
    vector<int> player = {5, 25, 50, 120};
    auto position = climbingLeaderboard(ranked, player);

    // corresponding Positions for the vector player
    // 6 -> 4 -> 2 -> 1
    return 0;
}

