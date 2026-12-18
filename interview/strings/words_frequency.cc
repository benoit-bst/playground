/*
 * Goal: Count how many times each word occurs; output ordering is unspecified.
 * Example: {"aa", "bb", "aa"} gives counts aa: 2 and bb: 1.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 words_frequency.cc -o /tmp/words_frequency
 * Run: /tmp/words_frequency
 */
#include <bits/stdc++.h>

using namespace std;

unordered_map<string, int> count_words(vector<string> words) {


    unordered_map<string, int> hash;
    // for each word
    for (auto& word: words) {
        //auto it = hash.find(word);
        //if (it != hash.end()) {
        //    it->second++;
        //} else {
        //    hash[word] = 1;
        //}
        ++hash[word];
    }
    return hash;
}

// g++ -std=c++11 frequency_max.cc
int main()
{
    vector<string> input = {"aa", "bb", "aa", "dd", "dd", "ff"};
    auto result = count_words(input);
    for (auto val : result) {
        cout << "key " << val.first << " - " << val.second << endl;
    }

    return 0;
}
