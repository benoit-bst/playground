/*
 * Goal: Find a target in a rotated sorted array of distinct values using binary search.
 * Example: In {5,6,7,8,9,10,1,2,3}, target 3 is at index 8.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 search_an_elem_in_sorted_and_rotated_array.cc -o /tmp/search_an_elem_in_sorted_and_rotated_array
 * Run: /tmp/search_an_elem_in_sorted_and_rotated_array
 */
#include <bits/stdc++.h>
using namespace std;

/* Standard Binary Search function*/
int binarySearch(span<const int> arr, int low,
                 int high, int key)
{
    if (high < low)
        return -1;

    int mid = low + (high - low) / 2;
    if (key == arr[mid])
        return mid;

    if (key > arr[mid])
        return binarySearch(arr, (mid + 1), high, key);

    // else
    return binarySearch(arr, low, (mid - 1), key);
}

/* Function to get pivot. For array 3, 4, 5, 6, 1, 2
   it returns 3 (index of 6) */
int findPivot(span<const int> arr, int low, int high)
{
    // base cases
    if (high < low)
        return -1;
    if (high == low)
        return low;

    int mid = low + (high - low) / 2;
    if (mid < high && arr[mid] > arr[mid + 1])
        return mid;

    if (mid > low && arr[mid] < arr[mid - 1])
        return (mid - 1);

    if (arr[low] >= arr[mid])
        return findPivot(arr, low, mid - 1);

    return findPivot(arr, mid + 1, high);
}

/* Input values are distinct.
   Searches an element key in a pivoted
   sorted array arr[] of size n */
int pivotedBinarySearch(span<const int> arr, int key)
{
    const int n = static_cast<int>(arr.size());
    int pivot = findPivot(arr, 0, n - 1);

    // If we didn't find a pivot,
    // then array is not rotated at all
    if (pivot == -1)
        return binarySearch(arr, 0, n - 1, key);

    // If we found a pivot, then first compare with pivot
    // and then search in two subarrays around pivot
    if (arr[pivot] == key)
        return pivot;

    if (arr[0] <= key)
        return binarySearch(arr, 0, pivot - 1, key);

    return binarySearch(arr, pivot + 1, n - 1, key);
}


int main()
{
    // Let us search 3 in below array
    auto arr1 = array{ 5, 6, 7, 8, 9, 10, 1, 2, 3 };
    int key = 3;

    // Function calling
    cout << "Index of the element is : "
         << pivotedBinarySearch(arr1, key);

    return 0;
}
