/*
 * Goal: Decide whether two arrays can be permuted so every paired sum is at least K.
 * Example: Input "1 3 10 2 1 3 7 8 9" gives YES: pair {1,2,3} with {9,8,7}.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 permuting_two_arrays.cc -o /tmp/permuting_two_arrays
 * Run: /tmp/permuting_two_arrays
 */
#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;

// Helper function to sort an array lexicographically decreasing
bool comp(int i, int j) {
	return i > j;
}

// Algorithm: Sort the first array lexicographically increasing, the second array lexicographically decreasing
// This will maximize the value of array1[i] + array2[i] for all i, which is what we're after
int main() {
	int T;
	cin>>T;
	while(T > 0) {
		int N, K;
		cin>>N>>K;
		int *array1 = new int[N], *array2 = new int[N];
		for(int i = 0; i < N; i++) {
			cin>>array1[i];
		}
		for(int i = 0; i < N; i++) {
			cin>>array2[i];
		}

        // algo
		sort(array1, array1+N);
		sort(array2, array2+N, comp);
		bool possible = true;
		for(int i = 0; i < N; i++) {
			if(array1[i] + array2[i] < K) {
				possible = false;
				break;
			}
		}
		if(possible) {
			cout<<"YES\n";
		} else {
			cout<<"NO\n";
		}
		T--;
	}
    return 0;
}
