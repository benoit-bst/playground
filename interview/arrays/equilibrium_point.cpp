/*
 * Goal: Find an index where the sum to its left equals the sum to its right.
 * Example: {-7, 1, 5, 2, -4, 3, 0} returns index 3: both sums are -1.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 equilibrium_point.cpp -o /tmp/equilibrium_point
 * Run: /tmp/equilibrium_point
 */
#include <bits/stdc++.h>

using namespace std;

/*
Input: A[] = {-7, 1, 5, 2, -4, 3, 0}
Output: 3
3 is an equilibrium index, because:
A[0] + A[1] + A[2] = A[4] + A[5] + A[6]

Input: A[] = {1, 2, 3}
Output: -1
 */

// time : O(N^2)
// space : O(1)
int equilibrium(span<const int> arr)
{
    const int n = static_cast<int>(arr.size());
    int i, j;
    long long leftsum, rightsum;

    /* Check for indexes one by one until
    an equilibrium index is found */
    for (i = 0; i < n; ++i)
    {

        /* get left sum */
        leftsum = 0;
        for (j = 0; j < i; j++)
            leftsum += arr[j];

        /* get right sum */
        rightsum = 0;
        for (j = i + 1; j < n; j++)
            rightsum += arr[j];

        /* if leftsum and rightsum
        are same, then we are done */
        if (leftsum == rightsum)
            return i;
    }

    /* return -1 if no equilibrium
    index is found */
    return -1;
}

// time : O(N)
// space : O(1)
int fast_equilibrium(span<const int> arr)
{
    const int n = static_cast<int>(arr.size());
    long long sum = 0; // initialize sum of whole array
    long long leftsum = 0; // initialize leftsum

    /* Find sum of the whole array */
    for (const int value : arr)
        sum += value;

    for (int i = 0; i < n; ++i)
    {
        sum -= arr[i]; // sum is now right sum for index i

        if (leftsum == sum)
            return i;

        leftsum += arr[i];
    }

    /* If no equilibrium index found, then return -1 */
    return -1;
}

int main()
{
    auto arr = array{ -7, 1, 5, 2, -4, 3, 0 };

    cout << equilibrium(arr);
    cout << fast_equilibrium(arr);
    return 0;
}

