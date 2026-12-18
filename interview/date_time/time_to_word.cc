/*
 * Goal: Express an hour and minute in words using past/to phrasing.
 * Example: (3,30) is "half past three"; (8,59) is "one minute to nine".
 *
 * Compile (GCC, from this directory): g++ -std=c++20 time_to_word.cc -o /tmp/time_to_word
 * Run: /tmp/time_to_word
 */
#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);

/*
 * Complete the 'timeInWords' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. INTEGER h
 *  2. INTEGER m
 */

void timeInWords(int h, int m) {
    char nums[][64] = { "zero", "one", "two", "three", "four",
                        "five", "six", "seven", "eight", "nine",
                        "ten", "eleven", "twelve", "thirteen",
                        "fourteen", "fifteen", "sixteen", "seventeen",
                        "eighteen", "nineteen", "twenty", "twenty one",
                        "twenty two", "twenty three", "twenty four",
                        "twenty five", "twenty six", "twenty seven",
                        "twenty eight", "twenty nine",
                      };

    if (m == 0)
        printf("%s o' clock\n", nums[h]);

    else if (m == 1)
        printf("one minute past %s\n", nums[h]);

    else if (m == 59)
        printf("one minute to %s\n", nums[(h % 12) + 1]);

    else if (m == 15)
        printf("quarter past %s\n", nums[h]);

    else if (m == 30)
        printf("half past %s\n", nums[h]);

    else if (m == 45)
        printf("quarter to %s\n", nums[(h % 12) + 1]);

    else if (m <= 30)
        printf("%s minutes past %s\n", nums[m], nums[h]);

    else if (m > 30)
        printf("%s minutes to %s\n", nums[60 - m],
                                     nums[(h % 12) + 1]);

}

int main()
{
    timeInWords(3, 30);
    timeInWords(8, 59);

    return 0;
}
