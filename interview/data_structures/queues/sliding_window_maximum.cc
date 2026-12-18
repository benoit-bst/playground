/*
Goal: Return the maximum of every consecutive window of exactly k elements.
Example: [1, 3, -1, -3, 5, 3, 6, 7], k = 3 -> [3, 3, 5, 5, 6, 7].
Difficulty: Hard. Time: O(n). Extra space: O(k), excluding output.
Contract: 1 <= k <= input size; otherwise throw invalid_argument.
Approach: Keep candidate indices in a deque with decreasing values. Expire
          indices outside the window, then discard smaller/equal candidates
          from the back. Each index enters and leaves at most once.
Compile (from this directory): g++ -std=c++20 sliding_window_maximum.cc -o /tmp/sliding_window_maximum
Run: /tmp/sliding_window_maximum
*/
#include <bits/stdc++.h>
using namespace std;

vector<int> sliding_window_maximum(span<const int> values, int k) {
    if (k <= 0 || static_cast<size_t>(k) > values.size()) {
        throw invalid_argument("window size must be in [1, input size]");
    }
    const size_t width = static_cast<size_t>(k);
    deque<size_t> candidates;
    vector<int> result;
    for (size_t index = 0; index < values.size(); ++index) {
        while (!candidates.empty() && index >= width
               && candidates.front() <= index - width) {
            candidates.pop_front();
        }
        while (!candidates.empty() && values[candidates.back()] <= values[index]) {
            candidates.pop_back();
        }
        candidates.push_back(index);
        if (index >= width - 1) result.push_back(values[candidates.front()]);
    }
    return result;
}

int main() {
    const array values{1, 3, -1, -3, 5, 3, 6, 7};
    for (const int value : sliding_window_maximum(values, 3)) cout << value << ' ';
    cout << '\n';
    return 0;
}
