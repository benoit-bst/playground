/*
 * Goal: Sort values in ascending order by recursively sorting and merging two halves.
 * Example: {12,11,13,5,6,7} becomes {5,6,7,11,12,13}.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 merge_sort.cc -o /tmp/merge_sort
 * Run: /tmp/merge_sort
 */
#include <algorithm>
#include <array>
#include <iostream>
#include <span>
#include <vector>
using namespace std;

// Time: O(N log N)
// Extra space: O(N)
void mergeSort(span<int> arr)
{
    if (arr.size() < 2)
        return;

    const auto mid = arr.size() / 2;
    auto left = arr.first(mid);
    auto right = arr.subspan(mid);

    mergeSort(left);
    mergeSort(right);

    vector<int> merged;
    merged.reserve(arr.size());
    size_t i = 0, j = 0;

    // Prefer the left element on ties to keep the sort stable.
    while (i < left.size() && j < right.size())
    {
        if (left[i] <= right[j])
            merged.push_back(left[i++]);
        else
            merged.push_back(right[j++]);
    }

    while (i < left.size())
        merged.push_back(left[i++]);
    while (j < right.size())
        merged.push_back(right[j++]);

    for (size_t k = 0; k < arr.size(); k++)
        arr[k] = merged[k];
}

// Alternative: use the standard library to merge the sorted halves.
// Time: O(N log N), extra space: O(N).
void mergeSort_std(span<int> arr)
{
    if (arr.size() < 2)
        return;

    const auto mid = arr.size() / 2;
    auto left = arr.first(mid);
    auto right = arr.subspan(mid);

    mergeSort_std(left);
    mergeSort_std(right);

    vector<int> merged(arr.size());
    merge(left.begin(), left.end(),
          right.begin(), right.end(),
          merged.begin());

    copy(merged.begin(), merged.end(), arr.begin());
}

void printArray(span<const int> arr)
{
    for (const int value : arr)
        cout << value << " ";
    cout << "\n";
}

int main()
{
    auto arr = array{ 12, 11, 13, 5, 6, 7 };

    auto alternative = arr;
    mergeSort(arr);
    mergeSort_std(alternative);

    cout << "Sorted array (manual merge):\n";
    printArray(arr);
    cout << "Sorted array (std::merge):\n";
    printArray(alternative);
    return 0;
}
