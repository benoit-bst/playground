/*
 * Goal: Count apples and oranges landing on a house at positions [s, t].
 * Each fruit's landing position is its tree's position plus its displacement.
 * Example: house [7, 11], apple tree 5, orange tree 15, displacements
 * {-2, 2, 1} and {5, -6}: one apple and one orange land on the house.
 *
 * Compile from this directory: g++ -std=c++11 apples_oranges.cc -o apples_oranges
 * Run: ./apples_oranges
 */
#include <bits/stdc++.h>

using namespace std;

void countApplesAndOranges(int s, int t, int a, int b, vector<int> apples, vector<int> oranges) {

    int count_apple = 0;
    for (int i = 0; i < apples.size(); ++i) {
        if ((apples[i] + a >= s) && (apples[i] + a <= t)) {
            count_apple++;
        }
    }
    cout << count_apple << endl;
    int count_orange = 0;
    for (int i = 0; i < oranges.size(); ++i) {
        if ((oranges[i] + b >= s) && (oranges[i] + b <= t)) {
            count_orange++;
        }
    }
    cout << count_orange << endl;

}

int main()
{
    countApplesAndOranges(7, 11, 5, 15 , {-2, 2, 1}, {5, -6});

    return 0;
}
