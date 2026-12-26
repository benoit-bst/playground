/*
 * Goal: Find the first and last zero-based positions of a target in a sorted array.
 * Example: In {1, 2, 2, 2, 3}, target 2 occurs first at 1 and last at 3.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 find_first_last.cc -o /tmp/find_first_last
 * Run: /tmp/find_first_last
 */
// C++ program to find first and last occurrence of
// an elements in given sorted array
#include <bits/stdc++.h>
using namespace std;

// Function for finding first and last occurrence
// of an elements
// O(N)
// O(1)
void findFirstAndLast(span<const int> arr, int x)
{
    const int n = static_cast<int>(arr.size());
    int first = -1, last = -1;
    for (int i = 0; i < n; i++) {
        if (x != arr[i])
            continue;
        if (first == -1)
            first = i;
        last = i;
    }
    if (first != -1) {
        cout << "First Occurrence = " << first << endl;
        cout << "Last Occurrence = " << last << endl;
    } else {
        cout << "Not Found";
    }
}

// Driver code
int main()
{
    vector<int> arr = { 1, 2, 2, 2, 2, 3, 4, 7, 8, 8 };
    int x = 2;
    findFirstAndLast(arr, x); // first : 1, 4
    return 0;
}

