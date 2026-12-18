/*
 * Goal: Sort strings lexicographically, except that a longer string precedes its own prefix.
 * Example: {"bat", "batman", "apple"} becomes {"apple", "batman", "bat"}; this is not numeric filename sorting.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 overloading_sort.cpp -o /tmp/overloading_sort
 * Run: /tmp/overloading_sort
 */
// c++ -std=c++20 overloading_sort.cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <string_view>

using namespace std;

bool my_compare(string_view a, string_view b)
{
    // Check if a string is present as
    // prefix in another string, then
    // compare the size of the string
    // and return the larger size
    if (a.starts_with(b) || b.starts_with(a))

        return a.size() > b.size();

    // Else return lexicographically
    // smallest string
    else
        return a < b;
}

// Sort lexicographically, but place a longer string before its prefix.
// time complexity : O(N log N) comparisons
void sort_files(vector<string>& files)
{
    // The comparator accepts string_view to avoid copying strings.
    ranges::sort(files, my_compare);
}

// Driver program
int main()
{
    vector<string> files = {"IMG2.img", "IMG10.img", "IMG5.img", "IMG23.img", "IMG3.img", "IMG4.img", "IMG1.img"};
    sort_files(files);

    for (const auto& file : files)
        cout << file << " ";
    cout << endl;

    files = {"batman", "bat", "apple", "titi", "zerz"};
    sort_files(files);

    for (const auto& file : files)
        cout << file << " ";
    cout << endl;
    return 0;
}
