/*
 * Goal: Find every pattern occurrence using the Knuth-Morris-Pratt prefix table, including overlaps.
 * Example: Text "AAAA", pattern "AA" matches at zero-based indices 0, 1, 2.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 kmp_pattern_searching.cc -o /tmp/kmp_pattern_searching
 * Run: /tmp/kmp_pattern_searching
 */
// C++ program for implementation of KMP pattern searching
// algorithm
#include <bits/stdc++.h>

using namespace std;

void computeLPSArray(span<const char> pat, span<int> lps);

// O(N)
// O(M)
void KMPSearch(span<const char> pat, span<const char> txt)
{
    const int M = static_cast<int>(pat.size());
    const int N = static_cast<int>(txt.size());

    // create lps[] that will hold the longest prefix suffix
    // values for pattern
    vector<int> lps(M);

    // Preprocess the pattern (calculate lps[] array)
    computeLPSArray(pat, lps);

    // Print lps table
    cout << "table size " << M << endl;;
    cout << "pattern:   ";
    for (const char value : pat) {
        cout << value << " ";
    } cout << endl;
    cout << "lps table: ";
    for (const int value : lps) {
        cout << value << " ";
    } cout << endl;

    if (pat.empty()) {
        for (int i = 0; i <= N; ++i)
            cout << "Found pattern at index " << i << ' ';
        return;
    }

    int i = 0; // index for txt[]
    int j = 0; // index for pat[]
    while (i < N) {
        if (pat[j] == txt[i]) {
            j++;
            i++;
        }

        if (j == M) {
            cout << "Found pattern at index " << i - j << ' ';
            j = lps[j - 1];
        }

        // mismatch after j matches
        else if (i < N && pat[j] != txt[i]) {
            // Do not match lps[0..lps[j-1]] characters,
            // they will match anyway
            if (j != 0)
                j = lps[j - 1];
            else
                i = i + 1;
        }
    }
}

// Fills lps[] for given patttern pat[0..M-1]
void computeLPSArray(span<const char> pat, span<int> lps)
{
    if (pat.empty())
        return;
    const int M = static_cast<int>(pat.size());
    // length of the previous longest prefix suffix
    int len = 0;

    lps[0] = 0; // lps[0] is always 0

    // the loop calculates lps[i] for i = 1 to M-1
    int i = 1;
    while (i < M) {
        if (pat[i] == pat[len]) {
            len++;
            lps[i] = len;
            i++;
        }
        else // (pat[i] != pat[len])
        {
            // This is tricky. Consider the example.
            // AAACAAAA and i = 7. The idea is similar
            // to search step.
            if (len != 0) {
                len = lps[len - 1];

                // Also, note that we do not increment
                // i here
            }
            else // if (len == 0)
            {
                lps[i] = 0;
                i++;
            }
        }
    }
}

// Driver program to test above function
int main()
{
    {
        string txt = "ABABDABACDABABCABAB";
        string pat = "AAAA";
        KMPSearch(pat, txt);
    }
    {
        string txt = "ABABDABACDABABCABAB";
        string pat = "ABABABAB";
        KMPSearch(pat, txt);
    }
    {
        string txt = "ABABDABACDABABCABAB";
        string pat = "ABABCABAB";
        KMPSearch(pat, txt);
    }

    return 0;
}
