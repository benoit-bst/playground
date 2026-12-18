/*
 * Goal: Find the length of the longest contiguous substring containing at most k distinct characters.
 * Example: "eceba", k = 2 gives 3 from "ece".
 *
 * Compile (GCC, from this directory): g++ -std=c++20 longest_substring_with_at_most_K_distinct_characters.cc -o /tmp/longest_substring_with_at_most_K_distinct_characters
 * Run: /tmp/longest_substring_with_at_most_K_distinct_characters
 */
#include <bits/stdc++.h>

using namespace std;

// time  : O(N)
// space : O(C) qhere C is the lowercase alphabet size (26)
int lengthOfLongestSubstringKDistinct(string s, int k) {
    int longest = 0, start = 0, distinct_count = 0;
    array<int, 256> visited = {0};
    for (int i = 0; i < s.length(); ++i) {
        if (visited[s[i]] == 0) {
            ++distinct_count;
        }
        ++visited[s[i]];
        while (distinct_count > k) {
            --visited[s[start]];
            if (visited[s[start]] == 0) {
                --distinct_count;
            }
            ++start;
        }
        longest = max(longest, i - start + 1);
    }
    return longest;
}

int main()
{
    string in = "eceba";
    int k = 2;
    cout << lengthOfLongestSubstringKDistinct(in, k) << endl; // 3 - ece

    in = "aabbcc";
    k = 1;
    cout << lengthOfLongestSubstringKDistinct(in, k) << endl; // 2 - {"aa" , "bb" , "cc"}

    in = "aabbcc";
    k = 2;
    cout << lengthOfLongestSubstringKDistinct(in, k) << endl; // 4 - {"aabb" , "bbcc"}.

    in = "aabbcc";
    k = 3;
    cout << lengthOfLongestSubstringKDistinct(in, k) << endl; // 6 - {"aabbcc" , "abbcc" , "aabbc" , "abbc" }

    return 0;
}
