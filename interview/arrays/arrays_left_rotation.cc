/*
 * Goal: Rotate an array left by a given number of positions, in place.
 * Example: {0, 1, 2, 3}, rotated left by 2, becomes {2, 3, 0, 1}.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 arrays_left_rotation.cc -o /tmp/arrays_left_rotation
 * Run: /tmp/arrays_left_rotation
 */
#include <array>
#include <cstddef>
#include <iostream>
#include <span>
#include <utility>

using namespace std;

// In-place reversal with explicit swaps, used by the rotation algorithm.
void reverse_segment(span<int> values)
{
    for (size_t left = 0; left < values.size() / 2; ++left) {
        const auto right = values.size() - 1 - left;
        swap(values[left], values[right]);
    }
}

// O(N) time, O(1) extra space. Modifies the input without allocating.
// Nonpositive rotations leave the input unchanged.
void array_left_rotation(span<int> values, int count)
{
    if (values.empty() || count <= 0)
        return;

    const auto offset = static_cast<size_t>(count) % values.size();
    if (offset == 0)
        return;

    // AB | CDE -> BA | CDE -> BA | EDC -> CDE | AB
    reverse_segment(values.first(offset));
    reverse_segment(values.subspan(offset));
    reverse_segment(values);
}

// Rotate right by count positions. Nonpositive rotations leave the input unchanged.
void array_right_rotation(span<int> values, int count)
{
    if (values.empty() || count <= 0)
        return;

    const auto offset = static_cast<size_t>(count) % values.size();
    if (offset == 0)
        return;

    // ABC | DE -> EDC | BA -> DE | ABC
    reverse_segment(values);
    reverse_segment(values.first(offset));
    reverse_segment(values.subspan(offset));
}

void print(span<const int> values)
{
    for (const auto value : values)
        cout << value << ' ';
    cout << '\n';
}

int main()
{
    for (const auto count : {3, 8, 12, 10, 0, -1}) {
        auto values = array{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
        array_left_rotation(values, count);
        print(values);
    }

    array<int, 0> empty{};
    array_left_rotation(empty, 4);
    print(empty);

    auto values = array{0, 1, 2, 3};
    array_left_rotation(values, 2);
    print(values);
    return 0;
}
