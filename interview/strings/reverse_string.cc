/*
 * Goal: Reverse a string in place using two pointers, without a reversal helper.
 * Example: "hello" becomes "olleh"; the empty string stays empty.
 * Difficulty: Easy. Time: O(n). Extra space: O(1).
 * Contract: Reverse bytes (ASCII text), not Unicode code points.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 reverse_string.cc -o /tmp/reverse_string
 * Run: /tmp/reverse_string
 */
#include <bits/stdc++.h>

using namespace std;

void reverse_string(string& text)
{
    size_t left = 0;
    size_t right = text.size(); // Exclusive bound avoids size() - 1 on empty input.
    while (left < right) {
        --right;
        swap(text[left], text[right]);
        ++left;
    }
}

int main()
{
    string text = "hello";
    reverse_string(text);
    cout << text << '\n'; // olleh
    return 0;
}
