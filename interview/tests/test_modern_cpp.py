#!/usr/bin/env python3
# Goal: Compile all C++ exercises and run regression assertions for selected examples.
# Example: An anagram regression verifies that "listen" and "silent" match.
# Compile: No Python build; this runner invokes GCC with -std=c++20.
# Syntax check (from this directory): python3 -m py_compile test_modern_cpp.py
# Run (from this directory): CXX=g++ python3 test_modern_cpp.py
"""Compile and exercise the modernized standalone C++20 examples with GCC.

Run: CXX=g++-15 python3 interview/tests/test_modern_cpp.py
No third-party Python packages are needed. Build artifacts stay in a temp dir.
"""

import os
import shlex
import subprocess
import tempfile
import unittest
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from classic_cases import CASES as CLASSIC_CASES
from container_cases import CASES as CONTAINER_CASES
from essential_cases import CASES as ESSENTIAL_CASES
from extra_cases import CASES as EXTRA_CASES
from tree_cases import CASES as TREE_CASES

ROOT = Path(__file__).resolve().parents[1]
CXX = shlex.split(os.environ.get("CXX", "g++"))

# Each example has its own main, so compile each test in a separate translation unit.
CASES = {
    "arrays/merge_k_sorted_arrays.cc": r"""
        const std::vector<std::vector<int>> rows{{}, {1, 4}, {}, {2, 3}};
        std::vector<int> output{99};
        mergeKArrays(rows, output);
        assert((output == std::vector<int>{1, 2, 3, 4}));
        mergeKArrays_heap(rows, output);
        assert((output == std::vector<int>{1, 2, 3, 4}));
        mergeKArrays({}, output);
        assert(output.empty());
        mergeKArrays_heap(rows, output);
        mergeKArrays_heap({}, output);
        assert(output.empty());
    """,
    "arrays/remove_duplicates_from_sorted_array.cc": r"""
        std::vector<int> values;
        assert(inplace_remove_duplicates(values) == 0);
        values = {1, 1, 2, 2, 3};
        assert(inplace_remove_duplicates(values) == 3);
        assert((std::vector<int>(values.begin(), values.begin() + 3)
                == std::vector<int>{1, 2, 3}));
        values = {3, 1, 3, 2};
        assert((remove_duplicates(values) == std::vector<int>{1, 2, 3}));
        values = {7};
        assert(inplace_remove_duplicates(values) == 1);
    """,
    "arrays/smallest_largest_elements_unsorted_array.cc": r"""
        smallest_largest_elem({});
        smallest_largest_elem_sort({});
        const std::vector<int> values{-3, 8, 2};
        std::ostringstream capture;
        auto* previous = std::cout.rdbuf(capture.rdbuf());
        smallest_largest_elem(values);
        std::cout.rdbuf(previous);
        assert(capture.str() == "first  : -3\nsecond : 8\n");
    """,
    "arrays/sum_pairs.cc": r"""
        std::vector<int> values;
        assert(!sum_pairs(0, values));
        assert(!sum_pairs_with_sort(0, values));
        assert(!sum_pairs_with_hash(0, values));
        values = {5};
        assert(!sum_pairs_with_hash(10, values));
        values = {5, 5};
        assert(sum_pairs(10, values));
        assert(sum_pairs_with_sort(10, values));
        assert(sum_pairs_with_hash(10, values));
    """,
    "fundamentals/basic_loop.cc": r"""
        const std::vector<std::vector<std::size_t>> matrix{{1, 2, 3}, {4}};
        std::vector<std::vector<bool>> checked{{false, false, false}, {false}};
        backtracking(matrix, checked, 0, 0);
        assert(checked[0][2] && checked[1][0]);
        backtracking(matrix, checked, -1, 0);
        backtracking({}, checked, 0, 0);
    """,
    "fundamentals/basic_string_algorithm.cc": r"""
        assert(trimy("<hello'>") == "hello");
        assert(trimy("<>'").empty());
        assert(trimy("").empty());
        assert(ltrim1("<<hi>") == "hi>");
        assert(rtrim1("<hi>>") == "<hi");
        assert(asciitolower('Z') == 'z');
        assert(asciitolower('!') == '!');
    """,
    "arrays/sum_of_two_values.cc": r"""
        assert(!sum_of_two_values({}, 0));
        assert(!sum_of_two_values_2({}, 0));
        const std::vector<int> values{-1, 4, 8};
        assert(sum_of_two_values(values, 3));
        assert(sum_of_two_values_2(values, 3));
        assert(!sum_of_two_values_2({5}, 10));
    """,
    "arrays/frequency_and_max.cc": r"""
        assert(equalizeArray({}) == 0);
        const std::vector<int> values{1, 2, 2, 3, 2};
        assert(equalizeArray(values) == 2);
    """,
    "greedy/job_scheduling_with2jobs_allowed.cc": r"""
        assert(checkJobs(nullptr, nullptr, 0));
        int starts[]{1, 2, 1};
        int ends[]{4, 3, 4};
        assert(!checkJobs(starts, ends, 3));
        assert(checkJobs(starts, ends, 1));
    """,
    "searching/Climbing_the_Leaderboard.cc": r"""
        const std::vector<int> scores{5, 25, 50, 120};
        assert((climbingLeaderboard({100, 100, 50, 40, 40, 20, 10}, scores)
                == std::vector<int>{6, 4, 2, 1}));
        assert(climbingLeaderboard({}, {}).empty());
    """,
    "arrays/closest_numbers.cc": r"""
        const std::vector<std::pair<std::vector<int>, std::string>> samples{
            {{}, "\n"}, {{1}, "\n"},
            {{5, 4, 3, 2, 1}, "1 2 2 3 3 4 4 5 \n"},
            {{9, 6, 4, 2, 1}, "1 2 \n"},
            {{1, 1, 1}, "1 1 1 1 \n"},
            {{2, 1, 2, 1}, "1 1 2 2 \n"},
            {{-8, -3, -2}, "-3 -2 \n"},
            {{INT_MAX, INT_MIN}, "-2147483648 2147483647 \n"},
            {{INT_MAX, INT_MAX - 1, INT_MIN}, "2147483646 2147483647 \n"}};
        for (const auto sort_pairs : {closest_numbers, closest_numbers_adjacent}) {
            for (const auto& [input, expected] : samples) {
                auto values = input;
                std::ostringstream capture;
                auto* previous = std::cout.rdbuf(capture.rdbuf());
                sort_pairs(values);
                std::cout.rdbuf(previous);
                assert(capture.str() == expected);
                assert(std::ranges::is_sorted(values));
            }
        }
    """,
    "greedy/cut_the_stick.cc": r"""
        std::ostringstream capture;
        auto* previous = std::cout.rdbuf(capture.rdbuf());
        std::vector<int> values;
        cut_the_stick(values);
        values = {4};
        cut_the_stick(values);
        values = {1, 1, 2, 3};
        cut_the_stick(values);
        std::cout.rdbuf(previous);
        assert(capture.str() == "1\n4\n2\n1\n");
    """,
    "arrays/find_median.cc": r"""
        assert(findMedian({9, 1, 5}) == 5);
        assert(findMedian({1, 2}) == 1); // Lower median.
        assert(findMedian_2({1, 2}) == 1.5);
        assert(findMedian_2({INT_MAX, INT_MAX}) == static_cast<double>(INT_MAX));
        for (int variant = 0; variant < 2; ++variant) {
            bool rejected = false;
            try {
                if (variant == 0) findMedian({}); else findMedian_2({});
            } catch (const std::invalid_argument&) { rejected = true; }
            assert(rejected);
        }
    """,
    "sorting/counting_sort.cc": r"""
        assert(counting_sort({}).empty());
        const std::vector<int> values{4, 1, 1, 0};
        assert(findMaximum(values) == 4);
        assert(findMaximum(std::vector<int>{-8, -2, -5}) == -2);
        assert(findMaximum(std::vector<int>{INT_MIN}) == INT_MIN);
        assert(findMaximum(std::vector<int>{INT_MIN, INT_MAX}) == INT_MAX);
        bool empty_rejected = false;
        try { findMaximum({}); }
        catch (const std::invalid_argument&) { empty_rejected = true; }
        assert(empty_rejected);
        assert((counting_sort(values) == std::vector<int>{0, 1, 1, 4}));
        for (auto input : std::vector<std::vector<int>>{
                {}, {0}, {3, 3, 3}, {0, 1, 2, 3}, {3, 2, 1, 0}}) {
            auto expected = input;
            std::ranges::sort(expected);
            assert(counting_sort(input) == expected);
            countSort(input);
            assert(input == expected);
        }
        for (auto input : std::vector<std::vector<int>>{
                {-8, -2, -5, -2}, {INT_MIN + 2, INT_MIN},
                {INT_MAX, INT_MAX - 2}}) {
            auto expected = input;
            std::ranges::sort(expected);
            countSort(input);
            assert(input == expected);
        }
        std::vector<int> signed_values{-2, 0, 3, -2};
        countSort(signed_values);
        assert((signed_values == std::vector<int>{-2, -2, 0, 3}));
        signed_values.clear();
        countSort(signed_values);
        bool rejected = false;
        try { const std::vector<int> invalid{-1}; counting_sort(invalid); }
        catch (const std::invalid_argument&) { rejected = true; }
        assert(rejected);
    """,
    "sorting/overloading_sort.cpp": r"""
        std::vector<std::string> files{"bat", "apple", "batman", "bat"};
        sort_files(files);
        assert((files == std::vector<std::string>{"apple", "batman", "bat", "bat"}));
        assert(!my_compare("bat", "bat"));
    """,
    "strings/is_anagram.cc": r"""
        assert(areAnagram("", ""));
        assert(areAnagram1("", ""));
        assert(areAnagram("listen", "silent"));
        assert(areAnagram1("listen", "silent"));
        assert(!areAnagram("a", "aa"));
        assert(!areAnagram1("a", "b"));
    """,
    "strings/is_isogram.cc": r"""
        assert(is_isogram(""));
        assert(fast_is_isogram(""));
        assert(is_isogram("abc"));
        assert(fast_is_isogram("abc"));
        assert(!is_isogram("aba"));
        assert(!fast_is_isogram("aba"));
    """,
    "math/numeric_palindrome.cpp": r"""
        for (const auto value : {0LL, 7LL, 121LL, 123454321LL}) {
            assert(number_is_palindrome(value));
            assert(number_is_palindrome_2(value));
        }
        for (const auto value : {-1LL, LLONG_MIN, 10LL, 123LL, LLONG_MAX}) {
            assert(!number_is_palindrome(value));
            assert(!number_is_palindrome_2(value));
        }
    """,
}


CASES.update(EXTRA_CASES)
CASES.update(ESSENTIAL_CASES)
CASES.update(CLASSIC_CASES)
CASES.update(CONTAINER_CASES)
CASES.update(TREE_CASES)


class ModernCppTests(unittest.TestCase):
    def test_all_sources_compile(self):
        sources = sorted(path for path in ROOT.rglob('*')
                         if path.suffix in {'.cc', '.cpp'})

        def compile_source(path):
            result = subprocess.run(
                CXX + ['-std=c++20', '-pedantic-errors', '-fsyntax-only', str(path)],
                capture_output=True, text=True, timeout=60,
            )
            return path, result

        with ThreadPoolExecutor(max_workers=4) as pool:
            for path, result in pool.map(compile_source, sources):
                with self.subTest(source=str(path.relative_to(ROOT))):
                    self.assertEqual(result.returncode, 0, result.stderr)

    def test_examples(self):
        with tempfile.TemporaryDirectory(prefix="interview-cpp20-") as temporary:
            directory = Path(temporary)
            for index, (relative, assertions) in enumerate(CASES.items()):
                with self.subTest(example=relative):
                    source = directory / f"test_{index}.cc"
                    binary = directory / f"test_{index}"
                    source.write_text(
                        '#include <algorithm>\n#include <array>\n#include <cassert>\n'
                        '#include <climits>\n#include <span>\n#include <sstream>\n'
                        '#include <string_view>\n#include <vector>\n'
                        '#define main example_main\n'
                        f'#include "{(ROOT / relative).as_posix()}"\n'
                        '#undef main\nint main() {\n'
                        'assert(example_main() == 0);\n'
                        + assertions + '\n}\n'
                    )
                    compiled = subprocess.run(
                        CXX + ['-std=c++20', '-Wall', '-Wextra', '-Wpedantic',
                               '-pedantic-errors', '-D_GLIBCXX_ASSERTIONS',
                               '-Werror', str(source), '-o', str(binary)],
                        capture_output=True, text=True, timeout=60,
                    )
                    self.assertEqual(compiled.returncode, 0, compiled.stderr)
                    executed = subprocess.run(
                        [str(binary)], capture_output=True, text=True, timeout=10,
                    )
                    self.assertEqual(executed.returncode, 0, executed.stderr)


if __name__ == "__main__":
    unittest.main(verbosity=2)
