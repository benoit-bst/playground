/*
 * Goal: Compute n! recursively and with dynamic programming; inputs 0-12 fit a 32-bit int.
 * Example: 5! = 5 * 4 * 3 * 2 * 1 = 120; 0! = 1.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 factorial.cc -o /tmp/factorial
 * Run: /tmp/factorial
 */
#include<bits/stdc++.h>

using namespace std;

// Precondition: 0 <= n <= 12, so factorial fits in int.
// O(N)
int rec_fac(int n)
{
    if (n == 0)
        return 1;
    return n * rec_fac(n-1);
}

// O(N)
// O(N)
int dp_fac(int n)
{
    if (n == 0)
        return 1;

    // n + 1 entries include f[n]; standard C++ has no variable-length arrays.
    vector<int> f(n + 1);
    int i;

    f[0] = 1;

    for(i = 1; i <= n; i++)
    {
       f[i] = i * f[i - 1];
    }
    return f[n];
}

int main ()
{
    int n = 9;
    cout << rec_fac(n) << endl;
    cout << dp_fac(n) << endl;
    return 0;
}

