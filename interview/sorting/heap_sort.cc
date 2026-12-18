/*
 * Goal: Sort values in ascending order by building a max-heap and repeatedly extracting its maximum.
 * Example: {12,11,13,5,6,7} becomes {5,6,7,11,12,13}.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 heap_sort.cc -o /tmp/heap_sort
 * Run: /tmp/heap_sort
 */
#include <iostream>
#include <array>
#include <span>
#include <utility>
using namespace std;

// To heapify a subtree rooted with node i which is
// an index in arr[]. n is size of heap
void heapify(span<int> arr, int i)
{
    const int n = static_cast<int>(arr.size());
    int largest = i; // Initialize largest as root
    int l = 2 * i + 1; // left = 2*i + 1
    int r = 2 * i + 2; // right = 2*i + 2

    // If left child is larger than root
    if (l < n && arr[l] > arr[largest])
        largest = l;

    // If right child is larger than largest so far
    if (r < n && arr[r] > arr[largest])
        largest = r;

    // If largest is not root
    if (largest != i) {
        swap(arr[i], arr[largest]);

        // Recursively heapify the affected sub-tree
        heapify(arr, largest);
    }
}

// Heap sort is an in-place algorithm.
// Time Complexity: Time complexity of heapify is O(Logn).
// Time complexity of createAndBuildHeap() is O(n)
// and the overall time complexity of Heap Sort is O(nLogn).
void heapSort(span<int> arr)
{
    const int n = static_cast<int>(arr.size());
    // Build heap (rearrange array)
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, i);

    // One by one extract an element from heap
    for (int i = n - 1; i >= 0; i--) {
        // Move current root to end
        swap(arr[0], arr[i]);

        // call max heapify on the reduced heap
        heapify(arr.first(i), 0);
    }
}

/* A utility function to print array of size n */
void printArray(span<const int> arr)
{
    for (const int value : arr)
        cout << value << " ";
    cout << "\n";
}

// Driver program
int main()
{
    auto arr = array{ 12, 11, 13, 5, 6, 7 };


    heapSort(arr);

    cout << "Sorted array is \n";
    printArray(arr);
    return 0;
}
