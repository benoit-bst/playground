/*
 * Goal: Practice splitting, trimming, case conversion, counting, reversing, and finding text.
 * Example: trimy("<hello'>") returns "hello"; counting '_' in "a_b_c" gives 2.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 basic_string_algorithm.cc -o /tmp/basic_string_algorithm
 * Run: /tmp/basic_string_algorithm
 */
#include <bits/stdc++.h>

using namespace std;
using namespace std::literals;

// Return views into the input: the caller must keep the original string alive.
constexpr string_view WHITESPACE = "<>'";
string_view ltrim1(string_view text)
{
    const auto start = text.find_first_not_of(WHITESPACE);
    return start == string_view::npos ? string_view{} : text.substr(start);
}

string_view rtrim1(string_view text)
{
    const auto end = text.find_last_not_of(WHITESPACE);
    return end == string_view::npos ? string_view{} : text.substr(0, end + 1);
}

string_view trimy(string_view text)
{
    return rtrim1(ltrim1(text));
}

char asciitolower(char character)
{
    if (character >= 'A' && character <= 'Z')
        return static_cast<char>(character + ('a' - 'A'));
    return character;
}

int main()
{
    // SPLIT: non-owning tokens, without repeatedly erasing the input prefix.
    const auto text = "one;two"sv;
    cout << "split " << text.substr(0, text.find(';')) << '\n';
    const auto words = "scott>=tiger>=mushroom"sv;
    for (const auto token : words | views::split(">="sv))
        cout << "split " << string_view(token.begin(), token.end()) << '\n';

    // TRIM / ERASE: only the owned string is modified.
    string greeting = "Hello and Welcome Hello and Welcome";
    const auto unwanted = "Hello "sv;
    for (auto position = greeting.find(unwanted); position != string::npos;
         position = greeting.find(unwanted)) {
        greeting.erase(position, unwanted.size());
    }
    cout << "trim " << greeting << '\n';
    const auto padded = " Hello "sv;
    cout << "trim " << padded.substr(1, padded.size() - 2) << '\n';
    cout << "trim " << trimy("<Hello < kikou'") << '\n';

    // TO LOWER: unsigned char avoids undefined behavior in the <cctype> API.
    const auto lowercase = [](unsigned char character) {
        return static_cast<char>(tolower(character));
    };
    string phrase = "HELLO, WORLD!";
    ranges::transform(phrase, phrase.begin(), lowercase);
    cout << "to_lower " << phrase << '\n';
    string lower_copy;
    ranges::transform("HELLO, WORLD!"sv, back_inserter(lower_copy), lowercase);
    cout << "to_lower " << lower_copy << '\n';

    string data = "ABC";
    ranges::transform(data, data.begin(), lowercase);
    cout << "to lower " << data << '\n';
    data = "ABC";
    ranges::transform(data, data.begin(), asciitolower);
    cout << "to lower " << data << '\n';
    ranges::transform(data, data.begin(), [](unsigned char character) {
        return static_cast<char>(toupper(character));
    });
    cout << "to upper " << data << '\n';

    // COUNT / REVERSE / FIND
    string value = "a_b_c";
    cout << "count " << ranges::count(value, '_') << '\n';
    ranges::reverse(value);
    cout << "reverse " << value << '\n';
    cout << "reverse ";
    for (const auto character : "a_b_c"sv | views::reverse)
        cout << character;
    cout << '\n';

    const auto sentence = "this is text"sv;
    if (const auto index = sentence.find('i'); index != string_view::npos) {
        cout << "find " << index << '\n';
        if (const auto next = sentence.find('i', index + 1); next != string_view::npos)
            cout << "find " << next << '\n';
    }
    return 0;
}
