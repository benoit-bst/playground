# Goal: Supply extra C++ regression assertions to the standalone test runner.
# Example: Sorting assertions check that {2, 1, 2} becomes {1, 2, 2}.
# Compile: No standalone build; the runner compiles these bodies with GCC C++20.
# Syntax check (from this directory): python3 -m py_compile extra_cases.py
# Run checks (from this directory): CXX=g++ python3 test_modern_cpp.py
"""Additional C++20 regression bodies, compiled by test_modern_cpp.py."""

CASES = {}

SORT_CHECKS = r"""
    const auto check = [](auto sort_values) {
        for (std::size_t length = 0, combinations = 1; length <= 7;
             ++length, combinations *= 3) {
            for (std::size_t code = 0; code < combinations; ++code) {
                std::vector<int> values(length);
                auto digits = code;
                for (auto& value : values) {
                    value = static_cast<int>(digits % 3) - 1;
                    digits /= 3;
                }
                auto expected = values;
                std::ranges::sort(expected);
                sort_values(values);
                assert(values == expected);
            }
        }
        std::vector<int> limits{INT_MAX, 0, INT_MIN, INT_MAX, -1};
        auto expected = limits;
        std::ranges::sort(expected);
        sort_values(limits);
        assert(limits == expected);
    };
"""
for name, functions in {
    "bubble_sort.cc": ("bubbleSort", "op_bubbleSort"),
    "heap_sort.cc": ("heapSort",),
    "merge_sort.cc": ("mergeSort", "mergeSort_std"),
    "quick_sort.cc": ("insertionSort",),
    "tim_sort.cc": ("timSort",),
    "tree_sort.cc": ("treeSort",),
}.items():
    CASES["sorting/" + name] = SORT_CHECKS + "\n".join(
        f"check({function});" for function in functions
    )

# Exercise run boundaries and multiple merge passes, plus skewed search trees.
for name, function in {"tim_sort.cc": "timSort", "tree_sort.cc": "treeSort"}.items():
    CASES["sorting/" + name] += r"""
        const auto check_large = [](auto sort_values) {
            for (const int length : {31, 32, 33, 63, 64, 65, 127, 128, 129, 257}) {
                for (int pattern = 0; pattern < 4; ++pattern) {
                    std::vector<int> values(length);
                    for (int i = 0; i < length; ++i) {
                        if (pattern == 0) values[i] = i;
                        else if (pattern == 1) values[i] = length - i;
                        else if (pattern == 2) values[i] = 7;
                        else values[i] = ((i * 37) % 101) - 50;
                    }
                    auto expected = values;
                    std::ranges::sort(expected);
                    sort_values(values);
                    assert(values == expected);
                }
            }
        };
    """ + f"check_large({function});"

SEARCH_CHECKS = r"""
    for (const auto& values : std::vector<std::vector<int>>{
            {}, {1}, {1, 1, 1}, {-5, -2, 0, 0, 7}, {INT_MIN, -1, 0, INT_MAX}}) {
        for (const auto target : {INT_MIN, -6, -5, -2, -1, 0, 1, 2, 7, INT_MAX}) {
            const auto found = search_values(values, target);
            const auto exists = std::ranges::find(values, target) != values.end();
            assert((found != -1) == exists);
            if (found != -1)
                assert(values.at(static_cast<std::size_t>(found)) == target);
        }
    }
"""
CASES["searching/binary_search.cc"] = (
    "const auto check = [](auto search_values) {" + SEARCH_CHECKS + "};"
    "check([](std::span<const int> values, int target) {"
    "return binarySearch(values, target, 0, static_cast<int>(values.size()) - 1); });"
    "check([](std::span<const int> values, int target) {"
    "return iterative_binarySearch(values, 0, static_cast<int>(values.size()) - 1, target); });"
    "check([](std::span<const int> values, int target) {"
    "return binarySearch(values, target); });"
)
CASES["searching/interpolation_search.cc"] = (
    "const auto search_values = [](std::span<const int> values, int target) {"
    "return interpolationSearch(values, 0, static_cast<int>(values.size()) - 1, target); };"
    + SEARCH_CHECKS
)

CASES.update({
    "data_structures/graphs/graph_basics.cc": r"""
        const auto rejects = [](auto action) {
            bool rejected = false;
            try { action(); }
            catch (const std::out_of_range&) { rejected = true; }
            assert(rejected);
        };
        Graph empty;
        assert(empty.size() == 0);
        rejects([&] { empty.search(0, 0); });
        rejects([&] { empty.hasEdge(0, 0); });
        rejects([&] { empty.addEdge(0, 0); });
        assert(empty.addVertex() == 0 && empty.search(0, 0));
        assert(!empty.hasEdge(0, 0));

        // Exhaust every simple undirected graph with up to five vertices.
        for (std::size_t n = 1; n <= 5; ++n) {
            std::vector<std::pair<std::size_t, std::size_t>> edges;
            for (std::size_t u = 0; u < n; ++u)
                for (std::size_t v = u + 1; v < n; ++v)
                    edges.push_back({u, v});
            for (std::size_t mask = 0; mask < (std::size_t{1} << edges.size()); ++mask) {
                Graph graph(n);
                std::vector<std::vector<bool>> direct(n, std::vector<bool>(n, false));
                for (std::size_t bit = 0; bit < edges.size(); ++bit) {
                    if ((mask & (std::size_t{1} << bit)) == 0) continue;
                    const auto [u, v] = edges[bit];
                    graph.addEdge(u, v);
                    direct[u][v] = direct[v][u] = true;
                }
                auto reachable = direct;
                for (std::size_t u = 0; u < n; ++u) reachable[u][u] = true;
                // Independent transitive-closure oracle, not another BFS.
                for (std::size_t k = 0; k < n; ++k)
                    for (std::size_t u = 0; u < n; ++u)
                        for (std::size_t v = 0; v < n; ++v)
                            reachable[u][v] = reachable[u][v]
                                || (reachable[u][k] && reachable[k][v]);
                for (std::size_t u = 0; u < n; ++u)
                    for (std::size_t v = 0; v < n; ++v) {
                        assert(graph.hasEdge(u, v) == direct[u][v]);
                        assert(graph.search(u, v) == reachable[u][v]);
                    }
            }
        }
        Graph graph(3);
        graph.addEdge(0, 1);
        graph.addEdge(0, 1); // Duplicate edges.
        graph.addEdge(1, 1); // Self-loop.
        assert(graph.hasEdge(1, 0) && graph.hasEdge(1, 1));
        assert(!graph.search(0, 2));
        assert(graph.addVertex() == 3);
        graph.addEdge(2, 3);
        assert(graph.search(2, 3) && !graph.search(0, 3));
        graph.addEdge(1, 2);
        assert(graph.search(0, 3));
        rejects([&] { graph.addEdge(0, graph.size()); });
        rejects([&] { graph.addEdge(graph.size(), 0); });
        rejects([&] { graph.hasEdge(0, graph.size()); });
        rejects([&] { graph.hasEdge(graph.size(), 0); });
        rejects([&] { graph.search(0, graph.size()); });
        rejects([&] { graph.search(graph.size(), 0); });
        Graph copied = graph;
        const auto extra = copied.addVertex();
        copied.addEdge(0, extra);
        assert(copied.search(extra, 3) && graph.size() == 4);
        rejects([&] { graph.search(0, extra); });
    """,
    "arrays/move_zero_to_the_left.cc": r"""
        for (const auto& input : std::vector<std::vector<int>>{
                {}, {0}, {1}, {0, 0}, {1, 2, 3}, {0, 1, 0, -2, 3, 0}}) {
            auto expected = input;
            std::stable_partition(expected.begin(), expected.end(),
                                  [](int value) { return value == 0; });
            auto values = input;
            move_zero_to_the_left(values);
            assert(values == expected);
            values = input;
            move_zero_to_the_left_2(values);
            assert(values == expected);
            expected = input;
            std::stable_partition(expected.begin(), expected.end(),
                                  [](int value) { return value != 0; });
            values = input;
            move_zero_to_the_right(values);
            assert(values == expected);
            values = input;
            move_zero_to_the_right_2(values);
            assert(values == expected);
        }
    """,
    "searching/search_an_elem_in_sorted_and_rotated_array.cc": r"""
        assert(pivotedBinarySearch({}, 0) == -1);
        for (int length = 1; length <= 20; ++length) {
            std::vector<int> values;
            for (int i = 0; i < length; ++i)
                values.push_back(2 * i);
            for (int rotation = 0; rotation < length; ++rotation) {
                for (int target = -1; target <= 2 * length; ++target) {
                    const auto found = pivotedBinarySearch(values, target);
                    assert((found != -1) ==
                           (std::ranges::find(values, target) != values.end()));
                    if (found != -1)
                        assert(values.at(static_cast<std::size_t>(found)) == target);
                }
                std::ranges::rotate(values, values.begin() + 1);
            }
        }
    """,
    "arrays/divisible_sum_pairs.cc": r"""
        for (std::size_t length = 0, combinations = 1; length <= 5;
             ++length, combinations *= 3) {
            for (std::size_t code = 0; code < combinations; ++code) {
                std::vector<int> values(length);
                auto digits = code;
                for (auto& value : values) {
                    value = static_cast<int>(digits % 3) - 1;
                    digits /= 3;
                }
                const auto original = values;
                for (int k = 1; k <= 7; ++k) {
                    long long expected = 0;
                    for (std::size_t i = 0; i < length; ++i)
                        for (std::size_t j = i + 1; j < length; ++j)
                            if ((static_cast<long long>(values[i]) + values[j]) % k == 0)
                                ++expected;
                    assert(divisible_sum_pairs(k, values) == expected);
                    assert(divisible_sum_pairs_brute_force(k, values) == expected);
                }
                assert(values == original);
            }
        }
        const std::vector<int> extremes{INT_MIN, INT_MIN, INT_MAX, INT_MAX, -1, 0};
        for (int k = 1; k <= 7; ++k)
            assert(divisible_sum_pairs(k, extremes)
                   == divisible_sum_pairs_brute_force(k, extremes));
        assert(divisible_sum_pairs_brute_force(INT_MAX, {INT_MAX, INT_MAX}) == 1);
        assert(divisible_sum_pairs(1, std::vector<int>(100000, 0)) == 4999950000LL);
        for (const auto count_pairs : {divisible_sum_pairs, divisible_sum_pairs_brute_force}) {
            for (const int k : {0, -1, INT_MIN}) {
                bool rejected = false;
                try { count_pairs(k, extremes); }
                catch (const std::invalid_argument&) { rejected = true; }
                assert(rejected);
            }
        }
    """,
    "arrays/arrays_left_rotation.cc": r"""
        array_left_rotation({}, 5);
        array_right_rotation({}, 5);
        for (int length = 0; length <= 20; ++length) {
            for (int count = -2; count <= 2 * length + 1; ++count) {
                std::vector<int> values;
                for (int i = 0; i < length; ++i)
                    values.push_back(i);
                auto right_values = values;
                const auto* right_storage = right_values.data();
                const auto* storage = values.data();
                const auto capacity = values.capacity();
                array_left_rotation(values, count);
                array_right_rotation(right_values, count);
                assert(right_values.data() == right_storage);
                assert(values.size() == static_cast<std::size_t>(length));
                assert(values.data() == storage && values.capacity() == capacity);
                for (int i = 0; i < length; ++i) {
                    const auto shift = count > 0 ? count % length : 0;
                    assert(values[i] == (i + shift) % length);
                    assert(right_values[i] == (i - shift + length) % length);
                }
            }
        }
        auto values = std::array{1, 2, 3, 4};
        array_left_rotation(values, INT_MAX);
        assert((values == std::array{4, 1, 2, 3}));
        array_right_rotation(values, INT_MAX);
        assert((values == std::array{1, 2, 3, 4}));
        auto padded = std::array{99, 1, 2, 3, 4, 88};
        array_left_rotation(std::span{padded}.subspan(1, 4), 1);
        assert((padded == std::array{99, 2, 3, 4, 1, 88}));
        array_right_rotation(std::span{padded}.subspan(1, 4), 1);
        assert((padded == std::array{99, 1, 2, 3, 4, 88}));
        auto duplicates = std::array{1, 1, 2, 2, 3};
        array_left_rotation(duplicates, 2);
        assert((duplicates == std::array{2, 2, 3, 1, 1}));
        array_right_rotation(duplicates, 2);
        assert((duplicates == std::array{1, 1, 2, 2, 3}));
    """,
    "arrays/dutch_national_flag.cc": r"""
        for (auto values : std::vector<std::vector<int>>{
                {}, {0}, {1}, {2}, {2, 2, 1, 0, 0}}) {
            auto expected = values;
            std::ranges::sort(expected);
            DNFS(values);
            assert(values == expected);
        }
        std::vector<int> invalid{2, 0, 3};
        bool rejected = false;
        try { DNFS(invalid); }
        catch (const std::invalid_argument&) { rejected = true; }
        assert(rejected);
    """,
    "arrays/segregate_0_1.cc": r"""
        for (const auto segregate : {segregate0and1_sort, segregate0and1,
                                      segregate0and1_fast}) {
            for (auto values : std::vector<std::vector<int>>{
                    {}, {0}, {1}, {1, 1}, {0, 0}, {1, 0, 1, 0}}) {
                auto expected = values;
                std::ranges::sort(expected);
                segregate(values);
                assert(values == expected);
            }
        }
    """,
    "arrays/find_first_last.cc": r"""
        std::ostringstream capture;
        auto* previous = std::cout.rdbuf(capture.rdbuf());
        findFirstAndLast({}, 1);
        findFirstAndLast(std::array{1, 2, 2, 2, 3}, 2);
        findFirstAndLast(std::array{1, 2, 3}, 7);
        std::cout.rdbuf(previous);
        assert(capture.str() == "Not FoundFirst Occurrence = 1\nLast Occurrence = 3\nNot Found");
    """,
    "arrays/k_largest_elements_in_an_array.cc": r"""
        std::ostringstream capture;
        auto* previous = std::cout.rdbuf(capture.rdbuf());
        for (const auto k : {-1, 0, 2, 10}) {
            std::vector<int> values{2, 4, 1};
            kLargest_sort(values, k);
            kLargest_heap(values, k);
        }
        std::vector<int> empty;
        kLargest_sort(empty, 3);
        kLargest_heap(empty, 3);
        std::cout.rdbuf(previous);
        assert(capture.str() == "\n\n\n\n4 2 \n4 2 \n4 2 1 \n4 2 1 \n\n\n");
    """,
    "arrays/equilibrium_point.cpp": r"""
        for (const auto find_equilibrium : {equilibrium, fast_equilibrium}) {
            assert(find_equilibrium({}) == -1);
            assert(find_equilibrium(std::array{7}) == 0);
            assert(find_equilibrium(std::array{-7, 1, 5, 2, -4, 3, 0}) == 3);
            assert(find_equilibrium(std::array{1, 2, 3}) == -1);
            assert(find_equilibrium(std::array{INT_MAX, INT_MAX, 0, INT_MAX, INT_MAX}) == 2);
        }
    """,
    "dynamic_programming/factorial.cc": r"""
        for (int n = 0, expected = 1; n <= 12; ++n) {
            if (n != 0) expected *= n;
            assert(rec_fac(n) == expected && dp_fac(n) == expected);
        }
    """,
    "dynamic_programming/fib.cc": r"""
        for (int n = 0; n <= 20; ++n) {
            assert(rec_fib(n) == dp_fib(n));
            assert(dp_op_fib(n) == dp_fib(n));
        }
        assert(dp_fib(46) == 1836311903 && dp_op_fib(46) == dp_fib(46));
    """,
    "dynamic_programming/coin_change.cc": r"""
        for (const auto ways : {rec_count, dp_count}) {
            assert(ways({}, 0) == 1 && ways({}, 4) == 0 && ways({}, -1) == 0);
            assert(ways(std::array{1, 2, 3}, 4) == 4);
            assert(ways(std::array{2, 4}, 3) == 0);
        }
        assert(count({}, -1, 0) == 1);
        assert(count({}, -1, 4) == 0);
        assert(count(std::array{1, 2, 3}, 2, 4) == 4);
        for (int total = 0; total <= 15; ++total) {
            const auto coins = std::array{1, 3, 5};
            assert(dp_count(coins, total) == rec_count(coins, total));
            assert(dp_count(coins, total) == count(coins, 2, total));
        }
    """,
    "dynamic_programming/ugly_numbers.cc": r"""
        assert(isUgly(0) == 0 && isUgly(-1) == 0);
        for (int n = 1; n <= 150; ++n) {
            assert(getNthUglyNo(n) == static_cast<int>(dp_getNthUglyNo(n)));
            assert(getNthUglyNo(n) == set_nthUglyNumber(n));
        }
        bool rejected = false;
        try { dp_getNthUglyNo(0); }
        catch (const std::invalid_argument&) { rejected = true; }
        assert(rejected);
        for (const auto nth : {getNthUglyNo, set_nthUglyNumber}) {
            rejected = false;
            try { nth(0); }
            catch (const std::invalid_argument&) { rejected = true; }
            assert(rejected);
        }
    """,
    "dynamic_programming/partition_problem.cc": r"""
        for (const auto& values : std::vector<std::vector<int>>{
                {}, {0}, {0, 0}, {1}, {1, 1}, {1, 2, 5}, {1, 5, 11, 5}, {0, 1, 2, 3}})
            assert(findPartition(values) == canPartition(values));
        assert(canPartition({}) && !canPartition(std::array{1, 2, 5}));
    """,
    "dynamic_programming/longest_common_subsequence.cc": r"""
        assert(rec_lcs(""sv, ""sv, 0, 0) == 0);
        assert(rec_lcs("abc"sv, ""sv, 3, 0) == 0);
        assert(rec_lcs("AGGTAB"sv, "GXTXAYB"sv, 6, 7) == 4);
        assert(rec_lcs("AB"sv, "BA"sv, 2, 2) == 1);
        assert(rec_lcs("AAAA"sv, "AA"sv, 4, 2) == 2);
        assert(dp_lcs(""sv, ""sv) == 0 && dp_lcs("abc"sv, ""sv) == 0);
        assert(dp_lcs("AGGTAB"sv, "GXTXAYB"sv) == 4);
        assert(dp_lcs("AB"sv, "BA"sv) == 1 && dp_lcs("AAAA"sv, "AA"sv) == 2);
        assert(hash_lcs("AB"sv, "BA"sv) == 2); // Not an LCS algorithm.
    """,
    "strings/pattern_matching/kmp_pattern_searching.cc": r"""
        computeLPSArray(""sv, {});
        std::vector<int> lps(9);
        computeLPSArray("ABABCABAB"sv, lps);
        assert((lps == std::vector<int>{0, 0, 1, 2, 0, 1, 2, 3, 4}));
        for (const std::string_view text :
                {""sv, "a"sv, "abababa"sv, "aaaaab"sv, "abcabcabc"sv, "a\0ba\0b"sv}) {
            for (const std::string_view pattern :
                    {""sv, "a"sv, "b"sv, "ab"sv, "aba"sv, "aaa"sv, "x"sv, "a\0b"sv}) {
                std::ostringstream expected;
                if (pattern.size() <= text.size()) {
                    for (std::size_t i = 0; i <= text.size() - pattern.size(); ++i)
                        if (text.substr(i, pattern.size()) == pattern)
                            expected << "Found pattern at index " << i << ' ';
                }
                std::ostringstream capture;
                auto* previous = std::cout.rdbuf(capture.rdbuf());
                KMPSearch(pattern, text);
                std::cout.rdbuf(previous);
                const auto output = capture.str();
                const auto start = output.find("Found pattern");
                const auto matches = start == std::string::npos ? "" : output.substr(start);
                assert(matches == expected.str());
            }
        }
    """,
    "strings/pattern_matching/naive_pattern_searching.cc": r"""
        for (const std::string_view text :
                {""sv, "a"sv, "abababa"sv, "aaaaab"sv, "a\0ba\0b"sv}) {
            for (const std::string_view pattern :
                    {""sv, "a"sv, "ab"sv, "aba"sv, "aaa"sv, "x"sv, "a\0b"sv}) {
                std::ostringstream expected;
                if (pattern.size() <= text.size()) {
                    for (std::size_t i = 0; i <= text.size() - pattern.size(); ++i)
                        if (text.substr(i, pattern.size()) == pattern)
                            expected << "Pattern found at index " << i << " \n";
                }
                std::ostringstream capture;
                auto* previous = std::cout.rdbuf(capture.rdbuf());
                search(pattern, text);
                std::cout.rdbuf(previous);
                assert(capture.str() == expected.str());
            }
        }
    """,
    "greedy/activity_selection_problem.cc": r"""
        std::ostringstream capture;
        auto* previous = std::cout.rdbuf(capture.rdbuf());
        printMaxActivities({}, {});
        SelectActivities({}, {});
        printMaxActivities(std::array{1, 3, 0, 5, 8, 5},
                           std::array{2, 4, 6, 7, 9, 9});
        SelectActivities(std::array{5, 1, 3, 0, 8, 5},
                         std::array{7, 2, 4, 6, 9, 9});
        std::cout.rdbuf(previous);
        const auto output = capture.str();
        assert(output.find(" 0 1 3 4") != std::string::npos);
        for (const auto activity : {
                "Activity started at: 1 and ends at  2",
                "Activity started at: 3 and ends at  4",
                "Activity started at: 5 and ends at  7",
                "Activity started at: 8 and ends at  9"})
            assert(output.find(activity) != std::string::npos);
    """,
    "greedy/merge_overlapping_intervals.cc": r"""
        std::ostringstream capture;
        auto* previous = std::cout.rdbuf(capture.rdbuf());
        mergeIntervals({});
        auto nested = std::array{Interval{6, 8}, Interval{1, 9},
                                 Interval{2, 4}, Interval{4, 7}};
        mergeIntervals(nested);
        auto touching = std::array{Interval{1, 2}, Interval{2, 3}};
        mergeIntervals(touching);
        auto disjoint = std::array{Interval{1, 2}, Interval{4, 5}};
        mergeIntervals(disjoint);
        std::cout.rdbuf(previous);
        assert(capture.str() ==
            "\n The Merged Intervals are: [1,9] "
            "\n The Merged Intervals are: [1,3] "
            "\n The Merged Intervals are: [4,5] [1,2] ");
    """,
    "greedy/minimum_number_of_platforms_required.cc": r"""
        for (const auto platforms : {brute_findPlatform, findPlatform, minPlatform}) {
            assert(platforms({}, {}) == 0);
            assert(platforms(std::array{0, 0}, std::array{0, 0}) == 2);
            assert(platforms(std::array{2359}, std::array{2359}) == 1);
            assert(platforms(std::array{900, 910}, std::array{910, 920}) == 2);
            // Pairwise overlaps do not imply simultaneous occupancy.
            assert(platforms(std::array{900, 910, 1000, 1100},
                             std::array{1200, 920, 1010, 1110}) == 2);
        }
    """,
})
