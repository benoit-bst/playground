/*
 * Goal: Print all pairs with the smallest absolute difference after sorting.
 * Example: {9, 6, 4, 2, 1} gives pair (1,2), whose difference is 1.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 closest_numbers.cc -o /tmp/closest_numbers
 * Run: /tmp/closest_numbers
 */
#include <algorithm>
#include <climits>
#include <cstddef>
#include <iostream>
#include <map>
#include <vector>

using namespace std;


// O(N log N) time, O(N) auxiliary space.
void closest_numbers(vector<int>& input) {

    if (input.size() < 2) {
        cout << '\n';
        return;
    }

    ranges::sort(input);

    // Widen before subtracting so integer extremes cannot overflow.
    long long smallestDifference = LLONG_MAX;
    for (size_t i = 0; i + 1 < input.size(); ++i) {
        smallestDifference = min(
            smallestDifference,
            static_cast<long long>(input[i + 1]) - input[i]);
    }

    // Count both endpoints of each closest adjacent pair, including duplicates.
    map<int, size_t> answer;
    for (size_t i = 0; i + 1 < input.size(); ++i) {
        if (static_cast<long long>(input[i + 1]) - input[i] == smallestDifference) {
            ++answer[input[i]];
            ++answer[input[i + 1]];
        }
    }

    // The map prints the pair endpoints in sorted order.
    for (const auto& [value, count] : answer) {
        for (size_t i = 0; i < count; ++i) {
            cout << value << " ";
        }
    }
    cout << endl;
}

// Alternative implementation: sorted neighbors contain all closest pairs.
// Time: O(N*log(N)); auxiliary space: O(1), excluding sort's stack space.
void closest_numbers_adjacent(vector<int>& input)
{
    if (input.size() < 2) {
        cout << '\n';
        return;
    }

    ranges::sort(input);

    long long smallestDifference = LLONG_MAX;
    for (size_t i = 0; i + 1 < input.size(); ++i) {
        smallestDifference = min(
            smallestDifference,
            static_cast<long long>(input[i + 1]) - input[i]);
    }

    for (size_t i = 0; i + 1 < input.size(); ++i) {
        if (static_cast<long long>(input[i + 1]) - input[i]
            == smallestDifference) {
            cout << input[i] << ' ' << input[i + 1] << ' ';
        }
    }
    cout << '\n';
}

int main() {

	vector<int> in = {5, 4, 3, 2, 1}; // smallest 1 - pair 1 2, 2 3, 3 4, 4 5
    closest_numbers(in); //
    closest_numbers_adjacent(in);

	in = {9, 6, 4, 2, 1};
    closest_numbers(in); // smallest 1 - pair 1 2
    closest_numbers_adjacent(in);


	return 0;
}
