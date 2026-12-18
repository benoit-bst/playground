/*
 * Goal: Rearrange a binary array so all zeros precede all ones.
 * Example: {0, 1, 0, 1, 1, 1} becomes {0, 0, 1, 1, 1, 1}.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 segregate_0_1.cc -o /tmp/segregate_0_1
 * Run: /tmp/segregate_0_1
 */
#include <bits/stdc++.h>
using namespace std;

// time: O(N*log(N))
// space: O(1)
void segregate0and1_sort(span<int> arr)
{
    sort(arr.begin(), arr.end());
}

// time: O(2*N)
// space: O(1)
void segregate0and1(span<int> arr)
{
    const int n = static_cast<int>(arr.size());
    int count = 0; // Counts the no of zeros in arr

    for (const int value : arr) {
        if (value == 0)
            count++;
    }

    // Loop fills the arr with 0 until count
    for (int i = 0; i < count; i++)
        arr[i] = 0;

    // Loop fills remaining arr space with 1
    for (int i = count; i < n; i++)
        arr[i] = 1;
}

// time: O(N)
// space: O(1)
void segregate0and1_fast(span<int> arr)
{
    int type0 = 0;
    int type1 = static_cast<int>(arr.size()) - 1;

    while(type0 < type1)
    {
        if(arr[type0] == 1)
        {
            swap(arr[type0],
                 arr[type1]);
            type1--;
        }
        else
        type0++;
    }
}

void print(span<const int> arr)
{
    cout << "Array after segregation is ";

    for (const int value : arr)
        cout << value << " ";
    cout << endl;
}

// Driver function
int main()
{
    {
        auto arr = array{ 0, 1, 0, 1, 1, 1 };


        segregate0and1_sort(arr);
        print(arr);
    }
    {
        auto arr = array{ 0, 1, 0, 1, 1, 1 };


        segregate0and1(arr);
        print(arr);
    }
    {
        auto arr = array{ 0, 1, 0, 1, 1, 1 };


        segregate0and1_fast(arr);
        print(arr);
    }
    return 0;
}
