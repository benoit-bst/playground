# Goal: Test the nine missing essentials and dedicated interview variants.
# Example: Reject crossed brackets and check heap ranks against sorted values.
# Compile: The test runner compiles each assertion body with GCC C++20.
# Syntax check (from this directory): python3 -m py_compile essential_cases.py
# Run (from this directory): CXX=g++-15 python3 test_modern_cpp.py
"""Regression bodies for the additions from the 20 essential exercises."""

CASES = {
    "strings/reverse_string.cc": r"""
        for (const std::string input : {"", "a", "ab", "abc", "hello", "a a!"}) {
            auto actual = input;
            reverse_string(actual);
            auto expected = input;
            std::ranges::reverse(expected);
            assert(actual == expected);
            reverse_string(actual);
            assert(actual == input);
        }
        std::string bytes("a\0b", 3);
        reverse_string(bytes);
        assert(bytes == std::string("b\0a", 3));
    """,
    "data_structures/stacks/valid_parentheses.cc": r"""
        for (const auto text : {"", "()", "[]{}()", "{[()]}", "((()))", "[{}]()"})
            assert(valid_parentheses(text));
        for (const auto text : {"(", ")", "][", "([)]", "{(})", "(()", "())", "a", "(a)"})
            assert(!valid_parentheses(text));
        std::string deep(10000, '(');
        deep.append(10000, ')');
        assert(valid_parentheses(deep));
    """,
    "arrays/merge_two_sorted_arrays.cc": r"""
        const std::vector<std::vector<int>> samples{
            {}, {1}, {1, 1}, {-3, 0, 4}, {INT_MIN, 0, INT_MAX}};
        for (const auto& first : samples) {
            for (const auto& second : samples) {
                auto expected = first;
                expected.insert(expected.end(), second.begin(), second.end());
                std::ranges::sort(expected);
                const auto first_before = first;
                const auto second_before = second;
                assert(merge_two_sorted_arrays(first, second) == expected);
                assert(first == first_before && second == second_before);
            }
        }
    """,
    "arrays/product_except_self.cc": r"""
        // Exhaust all short arrays over {-2, -1, 0, 1, 2}, including multiple zeros.
        for (std::size_t length = 0, combinations = 1; length <= 6;
             ++length, combinations *= 5) {
            for (std::size_t code = 0; code < combinations; ++code) {
                std::vector<int> input(length);
                auto digits = code;
                for (auto& value : input) {
                    value = static_cast<int>(digits % 5) - 2;
                    digits /= 5;
                }
                const auto original = input;
                std::vector<long long> expected(length, 1);
                for (std::size_t i = 0; i < length; ++i)
                    for (std::size_t j = 0; j < length; ++j)
                        if (i != j) expected[i] *= input[j];
                assert(product_except_self(input) == expected);
                assert(input == original);
            }
        }
        assert((product_except_self(std::array{100000, 100000, 100000})
                == std::vector<long long>{10000000000LL, 10000000000LL, 10000000000LL}));
    """,
    "matrices/number_of_islands.cc": r"""
        assert(number_of_islands({}) == 0);
        assert(number_of_islands(std::vector<std::string>{"", ""}) == 0);
        assert(number_of_islands(std::vector<std::string>{"11000", "11000", "00100", "00011"}) == 3);
        assert(number_of_islands(std::vector<std::string>{"10", "01"}) == 2);
        // Independent union-find oracle for every binary 3-by-3 grid.
        for (unsigned mask = 0; mask < 512; ++mask) {
            std::vector<std::string> grid(3, std::string(3, '0'));
            std::array<int, 9> parent{};
            int expected = 0;
            for (int i = 0; i < 9; ++i) {
                parent[i] = i;
                if ((mask & (1U << i)) != 0) {
                    grid[i / 3][i % 3] = '1';
                    ++expected;
                }
            }
            const auto root = [&](int node) {
                while (parent[node] != node) node = parent[node];
                return node;
            };
            const auto unite = [&](int a, int b) {
                a = root(a); b = root(b);
                if (a != b) { parent[a] = b; --expected; }
            };
            for (int i = 0; i < 9; ++i) {
                if (grid[i / 3][i % 3] == '0') continue;
                if (i % 3 > 0 && grid[i / 3][i % 3 - 1] == '1') unite(i, i - 1);
                if (i >= 3 && grid[i / 3 - 1][i % 3] == '1') unite(i, i - 3);
            }
            const auto original = grid;
            assert(number_of_islands(grid) == expected);
            assert(grid == original);
        }
        assert(number_of_islands(std::vector<std::string>{std::string(20000, '1')}) == 1);
        for (const auto& invalid : std::vector<std::vector<std::string>>{
                {"1", "11"}, {"", "1"}, {"12"}, {"a"}}) {
            bool rejected = false;
            try { number_of_islands(invalid); }
            catch (const std::invalid_argument&) { rejected = true; }
            assert(rejected);
        }
    """,
    "data_structures/heaps/top_k_frequent_elements.cc": r"""
        assert(top_k_frequent_elements({}, 0).empty());
        // Ties use decreasing value; integer extremes must not be negated.
        assert((top_k_frequent_elements(std::array{INT_MIN, INT_MAX}, 2)
                == std::vector<int>{INT_MAX, INT_MIN}));
        for (std::size_t length = 0, combinations = 1; length <= 6;
             ++length, combinations *= 3) {
            for (std::size_t code = 0; code < combinations; ++code) {
                std::vector<int> input(length);
                auto digits = code;
                std::array<int, 3> counts{};
                for (auto& value : input) {
                    const auto digit = digits % 3;
                    ++counts[digit];
                    value = static_cast<int>(digit) - 1;
                    digits /= 3;
                }
                std::vector<std::pair<int, int>> ranked;
                for (int i = 0; i < 3; ++i)
                    if (counts[i] > 0) ranked.emplace_back(counts[i], i - 1);
                std::ranges::sort(ranked, std::greater<>{});
                const auto original = input;
                for (std::size_t k = 0; k <= ranked.size(); ++k) {
                    std::vector<int> expected;
                    for (std::size_t i = 0; i < k; ++i) expected.push_back(ranked[i].second);
                    assert(top_k_frequent_elements(input, static_cast<int>(k)) == expected);
                }
                assert(input == original);
            }
        }
        for (const int k : {-1, 3}) {
            bool rejected = false;
            try { top_k_frequent_elements(std::array{1, 1, 2}, k); }
            catch (const std::invalid_argument&) { rejected = true; }
            assert(rejected);
        }
        bool rejected = false;
        try { top_k_frequent_elements({}, 1); }
        catch (const std::invalid_argument&) { rejected = true; }
        assert(rejected);
    """,
    "data_structures/heaps/kth_largest_element.cc": r"""
        for (std::size_t length = 1, combinations = 3; length <= 6;
             ++length, combinations *= 3) {
            for (std::size_t code = 0; code < combinations; ++code) {
                std::vector<int> input(length);
                auto digits = code;
                for (auto& value : input) {
                    value = static_cast<int>(digits % 3) - 1;
                    digits /= 3;
                }
                const auto original = input;
                auto expected = input;
                std::ranges::sort(expected, std::greater<>{});
                for (std::size_t k = 1; k <= length; ++k)
                    assert(kth_largest_element(input, static_cast<int>(k)) == expected[k - 1]);
                assert(input == original);
            }
        }
        assert(kth_largest_element(std::array{INT_MIN, INT_MAX}, 2) == INT_MIN);
        for (const int k : {-1, 0, 4}) {
            bool rejected = false;
            try { kth_largest_element(std::array{1, 2, 3}, k); }
            catch (const std::invalid_argument&) { rejected = true; }
            assert(rejected);
        }
        bool rejected = false;
        try { kth_largest_element({}, 1); }
        catch (const std::invalid_argument&) { rejected = true; }
        assert(rejected);
    """,
    "dynamic_programming/minimum_coin_change.cc": r"""
        assert(minimum_coin_change(std::array{1, 2, 5}, 11) == 3);
        assert(minimum_coin_change(std::array{2}, 3) == -1);
        assert(minimum_coin_change(std::array{1, 3, 4}, 6) == 2); // Greedy fails.
        assert(minimum_coin_change({}, 0) == 0);
        assert(minimum_coin_change({}, 5) == -1);
        assert(minimum_coin_change(std::array{2, 2, 3}, 7) == 3);
        // BFS gives an independent shortest-path oracle for all small coin subsets.
        for (unsigned mask = 0; mask < 32; ++mask) {
            std::vector<int> coins;
            for (int coin = 1; coin <= 5; ++coin)
                if ((mask & (1U << (coin - 1))) != 0) coins.push_back(coin);
            std::array<int, 31> distance;
            distance.fill(-1);
            distance[0] = 0;
            std::queue<int> pending;
            pending.push(0);
            while (!pending.empty()) {
                const int total = pending.front(); pending.pop();
                for (const int coin : coins) {
                    const int next = total + coin;
                    if (next <= 30 && distance[next] == -1) {
                        distance[next] = distance[total] + 1;
                        pending.push(next);
                    }
                }
            }
            for (int amount = 0; amount <= 30; ++amount)
                assert(minimum_coin_change(coins, amount) == distance[amount]);
        }
        for (const auto& coins : std::vector<std::vector<int>>{{0}, {-1}, {1, 0}}) {
            bool rejected = false;
            try { minimum_coin_change(coins, 5); }
            catch (const std::invalid_argument&) { rejected = true; }
            assert(rejected);
        }
        bool rejected = false;
        try { minimum_coin_change({}, -1); }
        catch (const std::invalid_argument&) { rejected = true; }
        assert(rejected);
    """,
    "data_structures/linked_lists/merge_k_sorted_lists.cc": r"""
        const std::vector<std::vector<std::vector<int>>> cases{
            {}, {{}}, {{}, {}, {}}, {{1}}, {{1, 2, 3}},
            {{1, 4, 5}, {1, 3, 4}, {2, 6}},
            {{}, {-3, 0}, {}, {-2, -2, 4}, {}},
            {{1, 1}, {1}, {1, 1}}, {{INT_MIN}, {INT_MAX}}};
        for (const auto& lists : cases) {
            std::vector<int> expected;
            for (const auto& list : lists)
                expected.insert(expected.end(), list.begin(), list.end());
            // Fixed storage keeps every pointer stable for the whole test.
            std::vector<ListNode> nodes(expected.size());
            std::vector<ListNode*> heads;
            std::size_t offset = 0;
            for (const auto& list : lists) {
                heads.push_back(list.empty() ? nullptr : &nodes[offset]);
                for (std::size_t i = 0; i < list.size(); ++i) {
                    nodes[offset + i].value = list[i];
                    nodes[offset + i].next = i + 1 < list.size() ? &nodes[offset + i + 1] : nullptr;
                }
                offset += list.size();
            }
            const auto original_heads = heads;
            std::unordered_set<ListNode*> available;
            for (auto& node : nodes) available.insert(&node);
            std::vector<int> actual;
            for (auto* node = merge_k_sorted_lists(heads); node != nullptr; node = node->next) {
                assert(available.erase(node) == 1); // No copied, repeated, or foreign nodes.
                actual.push_back(node->value);
            }
            std::ranges::sort(expected);
            assert(actual == expected && available.empty());
            assert(heads == original_heads);
        }
    """,
}
