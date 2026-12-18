/*
 * Goal: Find the minimum deletions needed to leave only equal array values.
 * Example: {2, 2, 2, 3, 1} needs 2 deletions, removing 3 and 1.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 frequency_and_max.cc -o /tmp/frequency_and_max
 * Run: /tmp/frequency_and_max
 */
#include <bits/stdc++.h>

using namespace std;

struct comp
{
    bool operator()(const pair<int, int>& left, const pair<int, int>& right) const
    {
        if (left.second != right.second)
            return left.second > right.second;
        return left.first > right.first;
    }
};

int equalizeArray(span<const int> arr)
{
    if (arr.empty())
        return 0;

    map<int, int> freq;
    for (const int value : arr)
        ++freq[value];
    for (const auto& [value, count] : freq)
        cout << "Element " << value << " occurs " << count << " times\n";

    // Project on the key, then on the frequency.
    const auto max_key = ranges::max_element(freq, {}, [](const auto& entry) {
        return entry.first;
    });
    cout << "max val : " << max_key->first << " - " << max_key->second << '\n';

    const auto max_frequency = ranges::max_element(freq, {}, [](const auto& entry) {
        return entry.second;
    });
    cout << "max val : " << max_frequency->first << " - " << max_frequency->second << '\n';

    const set<pair<int, int>, comp> ordered(freq.begin(), freq.end());
    for (const auto& [value, count] : ordered)
        cout << '{' << value << "," << count << "}\n";

    return static_cast<int>(arr.size()) - max_frequency->second;
}

int main()
{
    vector<int> input = {2, 2, 2, 3, 1};
    cout << equalizeArray(input) << endl;
    // 1 occur 1
    // 2 occur 3
    // 3 occur 1
    // max val : 3 - 1
    // max val : 2 - 3
    // {2,3}
    // {3,1}
    // {1,1}
    // 2

    return 0;
}
