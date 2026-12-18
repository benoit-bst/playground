/*
 * Goal: Decide whether every character in a string occurs at most once.
 * Example: "tesr" is an isogram; "test" is not because t repeats.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 is_isogram.cc -o /tmp/is_isogram
 * Run: /tmp/is_isogram
 */
#include <bits/stdc++.h>

using namespace std;

// O(N log N) time, O(N) space for the input copy.
bool is_isogram(string str)
{
    ranges::sort(str);
    return ranges::adjacent_find(str) == str.end();
}

// Expected O(N) time, O(U) space for U distinct characters.
bool fast_is_isogram(string_view str)
{
    unordered_set<char> seen;
    return ranges::all_of(str, [&seen](char character) {
        return seen.insert(character).second;
    });
}

int main()
{
    string str = "test";
    cout << "Is isogram " << is_isogram(str) << endl;
    cout << "Is isogram " << fast_is_isogram(str) << endl;

    str = "tesr";
    cout << "Is isogram " << is_isogram(str) << endl;
    cout << "Is isogram " << fast_is_isogram(str) << endl;
    return 0;
}
