/*
 * Goal: Use a sieve to generate primes smaller than the fixed upper bound N.
 * Example: Below 10 the primes are 2, 3, 5, 7; this demo uses N = 100.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 sieve_of_eratosthenes.cc -o /tmp/sieve_of_eratosthenes
 * Run: /tmp/sieve_of_eratosthenes
 */
// Use Sieve of Eratosthenes to generate a list of primes up to N:
// https://en.wikipedia.org/wiki/Sieve_of_Eratosthenes

#include <bits/stdc++.h>

using namespace std;

static const int N = 100;

// Driver program to test above function
int main()
{
    vector<bool> prime;
    prime.resize(N);
    std::fill(prime.begin(), prime.end(), true);

    // Perform sieve
    for(long long i = 2; i*i < N; i++) {
        if(prime[i]) {
            for(long long j = i*i; j < N; j+=i) {
                prime[j] = false;
            }
        }
    }
    // Print primes
    for(long long i = 2; i < N; i++) {
        if(prime[i]) {
            cout<<i<<" is prime!\n";
        }
    }
}
