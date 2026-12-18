/*
 * Goal: Decide whether a nonnegative integer reads the same forward and backward in decimal.
 * Example: 363 is a palindrome; 36 and negative integers are not.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 numeric_palindrome.cpp -o /tmp/numeric_palindrome
 * Run: /tmp/numeric_palindrome
 */
#include <algorithm>
#include <iostream>
#include <ranges>
#include <string>

using namespace std;

// O(D) time and space, where D is the number of digits.
bool number_is_palindrome(long long input_val)
{
    if (input_val < 0)
        return false;

    const auto digits = to_string(input_val);
    return ranges::equal(digits, digits | views::reverse);
}

// Compare only half the digits; the string still requires O(D) space.
bool number_is_palindrome_2(long long input_val)
{
    if (input_val < 0)
        return false;

    const auto digits = to_string(input_val);
    return ranges::equal(digits | views::take(digits.size() / 2),
                         digits | views::reverse | views::take(digits.size() / 2));
}

int main()
{
    int val = 3;
    cout << "is pal " << number_is_palindrome(val) << endl;
    cout << "is pal " << number_is_palindrome_2(val) << endl;
    val = 36;
    cout << "is pal " << number_is_palindrome(val) << endl;
    cout << "is pal " << number_is_palindrome_2(val) << endl;
    val = 363;
    cout << "is pal " << number_is_palindrome(val) << endl;
    cout << "is pal " << number_is_palindrome_2(val) << endl;
    val = 123;
    cout << "is pal " << number_is_palindrome(val) << endl;
    cout << "is pal " << number_is_palindrome_2(val) << endl;
    val = 39993;
    cout << "is pal " << number_is_palindrome(val) << endl;
    cout << "is pal " << number_is_palindrome_2(val) << endl;
    val = 39997;
    cout << "is pal " << number_is_palindrome(val) << endl;
    cout << "is pal " << number_is_palindrome_2(val) << endl;
	return 0;
}

