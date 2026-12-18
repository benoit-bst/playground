/*
 * Goal: Practice insertion sort by shifting larger prefix elements; despite the filename, this is not quicksort.
 * Example: {12,11,13,5,6} becomes {5,6,11,12,13}.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 quick_sort.cc -o /tmp/quick_sort
 * Run: /tmp/quick_sort
 */
#include <bits/stdc++.h>
using namespace std;

// The original exercise implements insertion sort despite the filename.
// time: O(N^2)
// space: O(1)
void insertionSort(span<int> arr)
{
    const int n = static_cast<int>(arr.size());
    int i, key, j;
    for (i = 1; i < n; i++)
    {
        key = arr[i];
        j = i - 1;

        /* Move elements of arr[0..i-1], that are
        greater than key, to one position ahead
        of their current position */
        while (j >= 0 && arr[j] > key)
        {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

// A utility function to print an array of size n
void printArray(span<const int> arr)
{
    for (const int value : arr)
        cout << value << " ";
    cout << endl;
}

int main()
{
    auto arr = array{ 12, 11, 13, 5, 6 };


    insertionSort(arr);
    printArray(arr);

    return 0;
}
