/*
 * Goal: Check that (), [] and {} are balanced AND correctly nested.
 * Example: "{[()]}" is valid; "([)]" is invalid despite matching bracket counts.
 * Difficulty: Easy. Time: O(n). Extra space: O(n).
 * Contract: Only bracket characters are accepted; other characters return false.
 * The empty string is valid.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 valid_parentheses.cc -o /tmp/valid_parentheses
 * Run: /tmp/valid_parentheses
 */
#include <bits/stdc++.h>

using namespace std;

bool valid_parentheses(string_view text)
{
    stack<char> expected;
    for (const char bracket : text) {
        // Store the closer required by each opening bracket.
        switch (bracket) {
        case '(': expected.push(')'); break;
        case '[': expected.push(']'); break;
        case '{': expected.push('}'); break;
        case ')':
        case ']':
        case '}':
            if (expected.empty() || expected.top() != bracket)
                return false;
            expected.pop();
            break;
        default:
            return false;
        }
    }
    return expected.empty();
}

int main()
{
    cout << boolalpha << valid_parentheses("{[()]}") << '\n'; // true
    cout << valid_parentheses("([)]") << '\n'; // false
    return 0;
}
