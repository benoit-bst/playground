/*
 * Goal: Find the minimum and maximum values in an unsorted array.
 * Example: {5, 2, 7, 9, 3} has minimum 2 and maximum 9.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 smallest_largest_elements_unsorted_array.cc -o /tmp/smallest_largest_elements_unsorted_array
 * Run: /tmp/smallest_largest_elements_unsorted_array
 */
#include <bits/stdc++.h>

using namespace std;

// O(N log N) time, O(N) space for the input copy.
void smallest_largest_elem_sort(vector<int> arr)
{
    if (arr.empty())
        return;

    ranges::sort(arr);
    cout << "first  : " << arr.front() << '\n';
    cout << "second : " << arr.back() << '\n';
}

// O(N) time, O(1) extra space.
void smallest_largest_elem(span<const int> arr)
{
    if (arr.empty())
        return;

    const auto [smallest, largest] = ranges::minmax_element(arr);
    cout << "first  : " << *smallest << '\n';
    cout << "second : " << *largest << '\n';
}

int main()
{
    vector<int> arr = { 5, 2, 7, 2, 9, 3, 4, 7, 8, 8 };
    smallest_largest_elem_sort(arr); // 2, 9
    smallest_largest_elem(arr); // 2, 9

    return 0;
}

