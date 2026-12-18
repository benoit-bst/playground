/*
Goal: Find the shortest substring containing every target character, including
      its multiplicity. This is a substring, not a subsequence.
Example: text = "ADOBECODEBANC", target = "ABC" -> "BANC".
Difficulty: Hard. Time: O(n + m). Extra space: O(256), excluding output.
Contract: Byte strings (not Unicode code points). Empty target or no solution
          returns "". Equal-length answers choose the earliest occurrence.
Approach: Expand until all required occurrences are present, then shrink the
          left end while valid. Each boundary advances at most n times.
Compile (from this directory): g++ -std=c++20 minimum_window_substring.cc -o /tmp/minimum_window_substring
Run: /tmp/minimum_window_substring
*/
#include <bits/stdc++.h>
using namespace std;

string minimum_window_substring(string_view text, string_view target) {
    if (target.empty() || target.size() > text.size()) return "";
    array<size_t, 256> required{};
    array<size_t, 256> present{};
    for (const unsigned char character : target) ++required[character];
    size_t missing = target.size();
    size_t left = 0;
    size_t best_start = 0;
    size_t best_length = string_view::npos;
    for (size_t right = 0; right < text.size(); ++right) {
        const auto added = static_cast<unsigned char>(text[right]);
        if (present[added] < required[added]) --missing;
        ++present[added];
        while (missing == 0) {
            const size_t length = right - left + 1;
            if (length < best_length) {
                best_start = left;
                best_length = length;
            }
            const auto removed = static_cast<unsigned char>(text[left++]);
            --present[removed];
            if (present[removed] < required[removed]) ++missing;
        }
    }
    return best_length == string_view::npos
         ? "" : string(text.substr(best_start, best_length));
}

int main() {
    cout << minimum_window_substring("ADOBECODEBANC", "ABC") << '\n'; // BANC
    return 0;
}
