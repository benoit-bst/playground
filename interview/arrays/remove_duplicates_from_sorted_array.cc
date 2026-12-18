/*
 * Goal: Remove repeated values; the in-place variant keeps a unique prefix of a sorted array.
 * Example: {1, 2, 2, 3} has unique prefix {1, 2, 3} and new length 3.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 remove_duplicates_from_sorted_array.cc -o /tmp/remove_duplicates_from_sorted_array
 * Run: /tmp/remove_duplicates_from_sorted_array
 */
#include <bits/stdc++.h>

using namespace std;

// O(N) time, O(1) extra space. The unique prefix is followed by unspecified values.
int inplace_remove_duplicates(span<int> arr)
{
    if (arr.empty())
        return 0;
    return static_cast<int>(ranges::unique(arr).begin() - arr.begin());
}

// O(N log N) time, O(N) space. Sort the input and return a unique copy.
vector<int> remove_duplicates(vector<int>& arr)
{
    ranges::sort(arr);
    auto result = arr;
    const auto duplicates = ranges::unique(result);
    result.erase(duplicates.begin(), duplicates.end());
    return result;
}

int main()
{
    {
        vector<int> arr = {1, 2, 2, 3, 4, 4, 4, 5, 5};

        int n = inplace_remove_duplicates(arr);

        for (const int value : arr | views::take(n))
            cout << value << " ";
        cout << endl;
    }
    {
        vector<int> arr = {2, 1, 2, 3, 4, 5, 4, 5, 4};
        auto res = remove_duplicates(arr);
        for (const int value : res)
            cout << value << " ";
        cout << endl;
    }
	return 0;
}
