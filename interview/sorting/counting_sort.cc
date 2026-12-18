/*
 * Goal: Sort integers by counting occurrences; the first variant requires nonnegative inputs.
 * Example: {2,3,1,1,4} becomes {1,1,2,3,4}.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 counting_sort.cc -o /tmp/counting_sort
 * Run: /tmp/counting_sort
 */
#include <bits/stdc++.h>

using namespace std;

// O(N + K) time, O(N + K) space. This variant accepts non-negative values.
vector<int> counting_sort(span<const int> arr)
{
    if (arr.empty())
        return {};
    if (ranges::any_of(arr, [](int value) { return value < 0; }))
        throw invalid_argument("counting_sort requires non-negative values");

    const auto maximum = *ranges::max_element(arr);
    vector<size_t> counts(static_cast<size_t>(maximum) + 1);
    for (const int value : arr)
        ++counts[value];

    vector<int> output;
    output.reserve(arr.size());
    for (size_t value = 0; value < counts.size(); ++value)
        output.insert(output.end(), counts[value], static_cast<int>(value));
    return output;
}

// Stable counting sort, including negative values.
void countSort(vector<int>& arr)
{
    if (arr.empty())
        return;

    const auto [minimum, maximum] = ranges::minmax(arr);
    const auto offset = [minimum](int value) {
        return static_cast<size_t>(static_cast<long long>(value) - minimum);
    };
    vector<size_t> counts(offset(maximum) + 1);
    for (const int value : arr)
        ++counts[offset(value)];
    partial_sum(counts.begin(), counts.end(), counts.begin());

    vector<int> output(arr.size());
    for (const int value : arr | views::reverse)
        output[--counts[offset(value)]] = value;
    arr = std::move(output);
}

int main()
{
    vector<int> c = {4, 3, 5, 1, 2};
    auto res = counting_sort(c); // 1 2 3 4 5
    for (const auto& _val : res) {
        cout << _val << " ";

    }cout << endl;

    c = {2, 3, 1, 1, 4};
    res = counting_sort(c); // 1 1 2 3 4
    for (const auto& _val : res) {
        cout << _val << " ";
    }cout << endl;

    c = {1};
    res = counting_sort(c); // 1
    for (const auto& _val : res) {
        cout << _val << " ";
    }cout << endl;

    c = {};
    res = counting_sort(c); //
    for (const auto& _val : res) {
        cout << _val << " ";
    }cout << endl;

    // WITH NEG
    c = {-2, 3, 1, -1, 4};
    countSort(c); //-2 -1 1 3 4
    for (const auto& _val : c) {
        cout << _val << " ";
    }cout << endl;

    return 0;
}
