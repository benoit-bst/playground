/*
 * Goal: Find the k largest array values, comparing sorting and a max-heap.
 * Example: {1, 23, 12, 9, 30, 2, 50}, k = 3 gives 50, 30, 23.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 k_largest_elements_in_an_array.cc -o /tmp/k_largest_elements_in_an_array
 * Run: /tmp/k_largest_elements_in_an_array
 */
// C++ code for k largest elements in an array
#include <bits/stdc++.h>

using namespace std;

// time:  O(n*log(n))
// space: O(1)
void kLargest_sort(span<int> arr, int k)
{
    // Sort the given array arr in reverse
    // order.
    sort(arr.begin(), arr.end(), greater<int>());

    // Print the first kth largest elements
    for (int i = 0; i < min(k, static_cast<int>(arr.size())); i++)
        cout << arr[i] << " ";
    cout << endl;
}

// time:  O((n + k)*log(n))
// space: O(n)
void kLargest_heap(span<const int> arr, int k)
{
    priority_queue<int> q;

    // fill heap
    for (const int value : arr) {
        q.push(value);
    }

    while( !q.empty() && k > 0) {
        cout << q.top() << ' ';
        q.pop();
        k--;
    }
    cout << endl;
}

// driver program
int main()
{
    auto arr = array{ 1, 23, 12, 9, 30, 2, 50 };

    int k = 3;
    kLargest_sort(arr, k); // 50 30 23
    kLargest_heap(arr, k); // 50 30 23
    return 0;
}
