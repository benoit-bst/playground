/*
 * Goal: Return each element's product of all OTHER elements, without division.
 * Example: {1, 2, 3, 4} gives {24, 12, 8, 6}; {0, 2, 3} gives {6, 0, 0}.
 * Difficulty: Medium. Time: O(n). Extra space: O(1), excluding the output.
 * Contract: All prefix/suffix products and answers fit in long long.
 * Empty input returns {}; a singleton returns {1} (the empty product).
 *
 * Compile (GCC, from this directory): g++ -std=c++20 product_except_self.cc -o /tmp/product_except_self
 * Run: /tmp/product_except_self
 */
#include <bits/stdc++.h>

using namespace std;

vector<long long> product_except_self(span<const int> values)
{
    vector<long long> products(values.size(), 1);
    // Store the product strictly to the left of each position.
    for (size_t i = 1; i < values.size(); ++i)
        products[i] = products[i - 1] * values[i - 1];

    // Multiply by the product strictly to the right; zeros need no special case.
    long long suffix = 1;
    for (size_t end = values.size(); end > 0; --end) {
        products[end - 1] *= suffix;
        if (end > 1)
            suffix *= values[end - 1];
    }
    return products;
}

int main()
{
    const auto values = array{1, 2, 3, 4};
    for (const auto product : product_except_self(values))
        cout << product << ' ';
    cout << '\n'; // 24 12 8 6
    return 0;
}
