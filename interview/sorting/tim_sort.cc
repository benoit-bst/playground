/*
 * Goal: Practice a simplified Timsort: insertion-sort small runs, then merge them.
 * Example: {12,11,13,5,6,7} becomes {5,6,7,11,12,13}.
 * This fixed-run teaching version omits natural-run detection, adaptive merge
 * scheduling, and galloping used by full Timsort implementations.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 tim_sort.cc -o /tmp/tim_sort
 * Run: /tmp/tim_sort
 */
#include <algorithm>
#include <array>
#include <iostream>
#include <span>
#include <vector>
using namespace std;

// Sort one small run by shifting larger elements to the right.
void insertionSortRun(span<int> run)
{
    for (size_t i = 1; i < run.size(); i++)
    {
        const int key = run[i];
        size_t j = i;
        while (j > 0 && run[j - 1] > key)
        {
            run[j] = run[j - 1];
            j--;
        }
        run[j] = key;
    }
}

// Stable sort. Time: O(N log N), extra space: O(N).
void timSort(span<int> arr)
{
    constexpr size_t runSize = 32;
    const size_t n = arr.size();
    if (n < 2)
        return;

    // First, sort small runs independently.
    for (size_t start = 0; start < n;)
    {
        const size_t length = min(runSize, n - start);
        insertionSortRun(arr.subspan(start, length));
        start += length;
    }

    vector<int> buffer(n);
    // Merge adjacent runs, doubling their size after each pass.
    for (size_t width = runSize; width < n;)
    {
        for (size_t start = 0; start < n;)
        {
            const size_t mid = start + min(width, n - start);
            const size_t end = mid + min(width, n - mid);
            auto left = arr.subspan(start, mid - start);
            auto right = arr.subspan(mid, end - mid);

            merge(left.begin(), left.end(),
                  right.begin(), right.end(), buffer.begin());
            copy_n(buffer.begin(), end - start, arr.begin() + start);
            start = end;
        }

        // The last pass is done; avoid overflowing when doubling width.
        if (width >= n - width)
            break;
        width *= 2;
    }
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

    timSort(arr);

    cout << "Sorted array is\n";
    printArray(arr);
    return 0;
}
