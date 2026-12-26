/*
 * Goal: Find a target's zero-based index in a sorted array using binary search; return -1 if absent.
 * Example: In {10,12,13,16}, target 13 is at index 2.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 binary_search.cc -o /tmp/binary_search
 * Run: /tmp/binary_search
 */
#include <iostream>
#include <array>
#include <span>
using namespace std;

// time : O(log(n))
// space : O(log(n)) because of the stack
int binarySearch(span<const int> array, int x, int low, int high) {
  if (high >= low) {
    int mid = low + (high - low) / 2;

    // If found at mid, then return it
    if (array[mid] == x)
      return mid;

    // Search the left half
    if (array[mid] > x)
      return binarySearch(array, x, low, mid - 1);

    // Search the right half
    return binarySearch(array, x, mid + 1, high);
  }

  return -1;
}

// time : O(log(n))
// space : O(1)
int iterative_binarySearch(span<const int> arr, int l, int r, int x)
{
    while (l <= r) {
        int m = l + (r - l) / 2;

        // Check if x is present at mid
        if (arr[m] == x)
            return m;

        // If x greater, ignore left half
        if (arr[m] < x)
            l = m + 1;

        // If x is smaller, ignore right half
        else
            r = m - 1;
    }

    // if we reach here, then element was
    // not present
    return -1;
}

// Recursive alternative: search a smaller view instead of passing bounds.
// Time: O(log N), extra space: O(log N) for the call stack.
int binarySearch(span<const int> values, int target)
{
    if (values.empty())
        return -1;

    const int middle = static_cast<int>(values.size() / 2);
    if (values[middle] == target)
        return middle;
    if (target < values[middle])
        return binarySearch(values.first(middle), target);

    const int found = binarySearch(values.subspan(middle + 1), target);
    // Convert the right half's local index back to this span's index.
    return found == -1 ? -1 : middle + 1 + found;
}

int main()
{
    auto arr = array{ 10, 12, 13, 16, 18, 19, 20, 21,
                  22, 23, 24, 33, 35, 42, 47 };
    const int n = static_cast<int>(arr.size());

    int x = 13;
    cout << "index : " << binarySearch(arr, x, 0, n -1) << endl; // 2
    cout << "index : " << iterative_binarySearch(arr, 0, n -1, x) << endl; // 2
    cout << "index : " << binarySearch(arr, x) << endl; // 2
    return 0;
}
