/*
 * Goal: Sort an array containing only 0, 1, and 2 using three-way partitioning.
 * Example: {2, 0, 1, 0} becomes {0, 0, 1, 2}.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 dutch_national_flag.cc -o /tmp/dutch_national_flag
 * Run: /tmp/dutch_national_flag
 */
// C++ program to sort an array
#include<bits/stdc++.h>
using namespace std;

// Function to sort the input array,
// the array is assumed
// to have values in {0, 1, 2}
//
// Consider this problem on an array;
// the task is to sort arrays of 0, 1, and 2 in linear time
// without any extra space.
// Since the array is only traversed once,
// the time complexity of the algorithm given below is O(n).
void DNFS(span<int> arr)
{
    int low = 0;
    int high = static_cast<int>(arr.size()) - 1;
    int mid = 0;

    // Iterate till all the elements
    // are sorted
    while (mid <= high)
    {
        switch (arr[mid])
        {

            // mid is 0
        case 0:
            swap(arr[low++], arr[mid++]);
            break;

            // mid is 1 .
        case 1:
            mid++;
            break;

            // mid is 2
        case 2:
            swap(arr[mid], arr[high--]);
            break;
        default:
            throw invalid_argument("DNFS requires values in {0, 1, 2}");
        }
    }
}

// Function to print array arr[]
void printArray(span<const int> arr)
{
    // Iterate and print every element
    for (const int value : arr)
        cout << value << " ";

}

// Driver Code
int main()
{
    auto arr = array{0,0,1,2,0,1,2};


    cout << "Array before running the algorithm: ";

    printArray(arr);

    DNFS(arr);

    cout << "\nArray after DNFS algorithm: ";

    printArray(arr);

    return 0;
}
