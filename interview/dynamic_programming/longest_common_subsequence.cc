/*
 * Goal: Compute LCS length using recursion or DP; the membership-count variant is not LCS.
 * Example: "AGGTAB" and "GXTXAYB" have LCS "GTAB", length 4.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 longest_common_subsequence.cc -o /tmp/longest_common_subsequence
 * Run: /tmp/longest_common_subsequence
 */
#include <bits/stdc++.h>
using namespace std;


// Time complexity of the above naive recursive approach is O(2^n)
// space complexity : O(N) -> O(N) if the function calling matters
int rec_lcs(span<const char> X, span<const char> Y, int m, int n)
{
    if (m == 0 || n == 0)
        return 0;
    if (X[m-1] == Y[n-1])
        return 1 + rec_lcs(X, Y, m-1, n-1);
    else
        return max(rec_lcs(X, Y, m, n-1), rec_lcs(X, Y, m-1, n));
}

// This original membership-count variant is NOT LCS: it ignores order.
// Time complexity  : O(N + M)
// space complexity : O(N)
int hash_lcs(span<const char> X, span<const char> Y)
{
    int counter = 0;
    unordered_map<char, int> seen;
    for (const char value : X) {
        ++seen[value];
    }
    for (const char value : Y) {
        if (seen.find(value) != seen.end()) {
            counter++;
        }

    }
    return counter;
}

// Time complexity  : O(m*n)
// space complexity : O(m*n)
int dp_lcs(span<const char> X, span<const char> Y)
{
    const int m = static_cast<int>(X.size());
    const int n = static_cast<int>(Y.size());
    vector<vector<int>> L(m + 1, vector<int>(n + 1));
    int i, j;

    /* Following steps build L[m+1][n+1] in bottom up fashion. Note
        that L[i][j] contains length of LCS of X[0..i-1] and Y[0..j-1] */
    for (i=0; i<=m; i++)
    {
        for (j=0; j<=n; j++)
        {
        if (i == 0 || j == 0)
            L[i][j] = 0;

        else if (X[i-1] == Y[j-1])
            L[i][j] = L[i-1][j-1] + 1;

        else
            L[i][j] = max(L[i-1][j], L[i][j-1]);
        }
    }

    /* L[m][n] contains length of LCS for X[0..n-1] and Y[0..m-1] */
    return L[m][n];
}

int main()
{
    {
        string X = "AGGTAB";
        string Y = "GXTXAYB";

        int m = static_cast<int>(X.size());
        int n = static_cast<int>(Y.size());

        cout<<"Length of LCS is "<< rec_lcs( X, Y, m, n ) ;
    }
    {
        string X = "AGGTAB";
        string Y = "GXTXAYB";

        cout<<"Character matches (not LCS): "<< hash_lcs(X, Y);
    }
    {
        string X = "AGGTAB";
        string Y = "GXTXAYB";

        cout<<"Length of LCS is "<< dp_lcs(X, Y) ;
    }
    return 0;
}
