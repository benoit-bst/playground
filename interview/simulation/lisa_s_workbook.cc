/*
 * Goal: Count problems whose chapter-local problem number equals their workbook page number.
 * Example: Input "5 3" with chapter sizes "4 2 6 1 10" gives 4 special problems.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 lisa_s_workbook.cc -o /tmp/lisa_s_workbook
 * Run: /tmp/lisa_s_workbook
 */
#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>

using namespace std;

int main() {
    int n, k; // n = # of chapters, k = maximum number of problems per page
    cin>>n>>k;

    int numProblems, specialProblems = 0, pageNumber = 0;
    for(int i = 0; i < n; i++) {
    	cin>>numProblems;
    	pageNumber++; // increase for new chapter
    	int problem = 1;
    	while(numProblems > 0) {
    		numProblems--;
    		if(problem == pageNumber) {
    			specialProblems++;
    		}
    		if(problem%k == 0 && numProblems != 0) {
    			pageNumber++; // increase for full page
    		}
    		problem++;
     	}
    }
    cout<<specialProblems;

    return 0;
}
