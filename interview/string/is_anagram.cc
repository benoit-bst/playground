#include <bits/stdc++.h>

using namespace std;

// O(N log N) time, O(N) space for the string copies.
bool areAnagram(string str1, string str2)
{
    if (str1.size() != str2.size())
        return false;

    ranges::sort(str1);
    ranges::sort(str2);
    return str1 == str2;
}

// O(N) time, O(1) extra space. Inputs must contain lowercase ASCII letters.
bool areAnagram1(string_view str1, string_view str2)
{
    if (str1.size() != str2.size())
        return false;

    array<int, 26> counts{};
    for (const char character : str1)
        ++counts[character - 'a'];
    for (const char character : str2)
        --counts[character - 'a'];

    return ranges::all_of(counts, [](int count) { return count == 0; });
}

int main()
{
    string str1 = "test";
    string str2 = "ttew";

    // Function Call
    if (areAnagram(str1, str2))
        cout << "The two strings are anagram of each other" << endl;
    else
        cout << "The two strings are not anagram of each "
                "other" << endl;
    if (areAnagram1(str1, str2))
        cout << "The two strings are anagram of each other" << endl;
    else
        cout << "The two strings are not anagram of each "
                "other" << endl;

    str1 = "test";
    str2 = "ttes";

    // Function Call
    if (areAnagram(str1, str2))
        cout << "The two strings are anagram of each other" << endl;
    else
        cout << "The two strings are not anagram of each "
                "other" << endl;
    if (areAnagram1(str1, str2))
        cout << "The two strings are anagram of each other" << endl;
    else
        cout << "The two strings are not anagram of each "
                "other" << endl;

    return 0;
}
