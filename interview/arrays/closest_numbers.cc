/*
 * Goal: Print all pairs with the smallest absolute difference after sorting.
 * Example: {9, 6, 4, 2, 1} gives pair (1,2), whose difference is 1.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 closest_numbers.cc -o /tmp/closest_numbers
 * Run: /tmp/closest_numbers
 */
#include <bits/stdc++.h>

using namespace std;


// O(4*N + N*logN)
// O(N)
void closest_numbers(vector<int>& input) {

    if (input.size() < 2) {
        cout << '\n';
        return;
    }

    map<int,int> answer;
    for (const int value : input) {
        answer.try_emplace(value, 0);
    }

    ranges::sort(input);

    // Find the smallest difference
    int smallestDifference = INT_MAX;
    for (size_t i = 0; i + 1 < input.size(); ++i) {
    	if(input[i + 1] - input[i] < smallestDifference) {
    		smallestDifference = input[i + 1] - input[i];
    	}
    }

    // Iterate over the map and find smallest diff pairs
    for(auto it = answer.begin(); it != answer.end(); it++) {
    	int key = it->first;
    	auto it2 = answer.find(key+smallestDifference);
    	if(it2 != answer.end()) {
    		// Found SD pair, increment both indices
    		it->second++;
    		it2->second++;
    	}
    }

    // Print solution
    for (const auto& [value, count] : answer) {
        for (int i = 0; i < count; ++i) {
            cout << value << " ";
        }
    }
    cout << endl;
}

int main() {

	vector<int> in = {5, 4, 3, 2, 1}; // smallest 1 - pair 1 2, 2 3, 3 4, 4 5
    closest_numbers(in); //

	in = {9, 6, 4, 2, 1};
    closest_numbers(in); // smallest 1 - pair 1 2


	return 0;
}
