/*
 * Goal: Sort values into ascending order by repeatedly swapping adjacent out-of-order values.
 * Example: {3,1,2} becomes {1,2,3}.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 bubble_sort.cc -o /tmp/bubble_sort
 * Run: /tmp/bubble_sort
 */
#include <bits/stdc++.h>
using namespace std;

// O(N^2) time, O(1) space. Adjacent swaps keep the sort stable.
void bubbleSort(span<int> values)
{
    for (size_t pass = 0; pass + 1 < values.size(); ++pass) {
        for (size_t i = 1; i < values.size() - pass; ++i) {
            if (values[i - 1] > values[i])
                ranges::swap(values[i - 1], values[i]);
        }
    }
}

// Stop after a pass without swaps: O(N) for already-sorted input.
void op_bubbleSort(span<int> values)
{
    for (size_t pass = 0; pass + 1 < values.size(); ++pass) {
        bool swapped = false;
        for (size_t i = 1; i < values.size() - pass; ++i) {
            if (values[i - 1] > values[i]) {
                ranges::swap(values[i - 1], values[i]);
                swapped = true;
            }
        }
        if (!swapped)
            break;
    }
}

void printArray(span<const int> values)
{
    for (const auto value : values)
        cout << value << ' ';
    cout << '\n';
}

int main()
{
    auto values = array{64, 34, 25, 12, 22, 11, 90};
    bubbleSort(values);
    cout << "Sorted array: \n";
    printArray(values);

    values = {64, 34, 25, 12, 22, 11, 90};
    op_bubbleSort(values);
    cout << "Sorted array: \n";
    printArray(values);
    return 0;
}
