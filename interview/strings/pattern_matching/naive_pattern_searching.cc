/*
 * Goal: Find every pattern occurrence by checking each possible starting position.
 * Example: Text "AABAACAADAABAAABAA", pattern "AABA" matches at indices 0, 9, 13.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 naive_pattern_searching.cc -o /tmp/naive_pattern_searching
 * Run: /tmp/naive_pattern_searching
 */
#include <iostream>
#include <string>
#include <algorithm>
#include <span>


using namespace std;

// O(m*(n-m+1)) -> O(N*M)
// O(1)
void search(span<const char> pattern, span<const char> txt)
{
    const int M = static_cast<int>(pattern.size());
    const int N = static_cast<int>(txt.size());

    for (int i = 0; i <= N - M; i++) {
        int j = 0;

        // pattern matching
        for (j = 0; j < M; j++)
            if (txt[i + j] != pattern[j])
                break;

        if (j == M) // if pat[0...M-1] = txt[i, i+1, ...i+M-1]
            cout << "Pattern found at index " << i << " \n";
    }
}

/* Driver program to test above function */
int main()
{
    string txt = "AABAACAADAABAAABAA";
    string pat = "AABA";
    search(pat, txt); // 0 9 13

    txt = "AABAACAADAABAAABAA";
    pat = "OO";
    search(pat, txt); // None

    return 0;
}
