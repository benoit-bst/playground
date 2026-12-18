/*
Goal: Compute the fewest single-character insertions, deletions and replacements
      needed to transform one string into another (Levenshtein distance).
Example: "horse" -> "ros" costs 3; "kitten" -> "sitting" costs 3.
Difficulty: Medium. Time: O(n * m). Extra space: O(min(n, m)).
Contract: Byte strings, not Unicode code points. Each operation costs one;
          transposition is NOT a single operation. Empty-string distance is
          the other length. Both lengths fit int.
Approach: DP over pairs of prefixes. Keep only the previous row and current
          row; matching characters inherit the diagonal without extra cost.
Compile (from this directory): g++ -std=c++20 edit_distance.cc -o /tmp/edit_distance
Run: /tmp/edit_distance
*/
#include <bits/stdc++.h>
using namespace std;

int edit_distance(string_view first, string_view second) {
    if (first.size() < second.size()) swap(first, second);
    vector<int> previous(second.size() + 1);
    vector<int> current(second.size() + 1);
    for (size_t column = 0; column < previous.size(); ++column) {
        previous[column] = static_cast<int>(column);
    }
    for (size_t row = 1; row <= first.size(); ++row) {
        current[0] = static_cast<int>(row);
        for (size_t column = 1; column <= second.size(); ++column) {
            if (first[row - 1] == second[column - 1]) {
                current[column] = previous[column - 1];
            } else {
                // Add only after selecting the minimum, avoiding irrelevant
                // overflowing candidates at the documented int length limit.
                current[column] = 1 + min({previous[column], current[column - 1],
                                           previous[column - 1]});
            }
        }
        previous.swap(current);
    }
    return previous.back();
}

int main() {
    cout << edit_distance("horse", "ros") << '\n'; // 3
    return 0;
}
