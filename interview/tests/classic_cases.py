# Goal: Regression-test the thirteen additional classic interview exercises.
# Example: Compare 3Sum with exhaustive enumeration of index triplets.
# Compile: No Python build; the main runner compiles the embedded C++20 tests.
# Syntax check (from this directory): python3 -m py_compile classic_cases.py
# Run (from this directory): CXX=g++-15 python3 test_modern_cpp.py
"""Deterministic edge cases and small-input oracles for the classic additions."""

# Enumerate every array up to max_length over [low, high]. Kept in each test's
# translation unit so exercise files remain standalone and independent.
ENUMERATE = r"""
    const auto enumerate_arrays = [](int max_length, int low, int high,
                                     const auto& check) {
        std::vector<int> values;
        const auto visit = [&](const auto& self) -> void {
            check(values);
            if (static_cast<int>(values.size()) == max_length) return;
            for (int value = low; value <= high; ++value) {
                values.push_back(value);
                self(self);
                values.pop_back();
            }
        };
        visit(visit);
    };
"""

CASES = {
    "arrays/three_sum.cc": ENUMERATE + r"""
        const auto check = [](const std::vector<int>& values) {
            const auto original = values;
            std::set<std::array<int, 3>> expected;
            for (std::size_t i = 0; i < values.size(); ++i)
                for (std::size_t j = i + 1; j < values.size(); ++j)
                    for (std::size_t k = j + 1; k < values.size(); ++k) {
                        if (static_cast<long long>(values[i]) + values[j] + values[k] != 0)
                            continue;
                        std::array triplet{values[i], values[j], values[k]};
                        std::sort(triplet.begin(), triplet.end());
                        expected.insert(triplet);
                    }
            const auto actual = three_sum(values);
            assert((actual == std::vector<std::array<int, 3>>(expected.begin(), expected.end())));
            assert(values == original);
        };
        enumerate_arrays(5, -2, 2, check);
        check({INT_MIN, INT_MAX, 1, 0, -1, INT_MIN, INT_MAX});
        check({0, 0, 0, 0});
    """,
    "arrays/container_with_most_water.cc": ENUMERATE + r"""
        enumerate_arrays(6, 0, 3, [](const std::vector<int>& values) {
            long long expected = 0;
            for (std::size_t i = 0; i < values.size(); ++i)
                for (std::size_t j = i + 1; j < values.size(); ++j)
                    expected = std::max(expected, static_cast<long long>(j - i)
                                                 * std::min(values[i], values[j]));
            assert(max_container_area(values) == expected);
        });
        const std::array large{INT_MAX, 0, INT_MAX};
        assert(max_container_area(large) == 2LL * INT_MAX);
        for (const auto& invalid : std::vector<std::vector<int>>{{-1}, {2, -1, 2}}) {
            bool rejected = false;
            try { max_container_area(invalid); }
            catch (const std::invalid_argument&) { rejected = true; }
            assert(rejected);
        }
    """,
    "arrays/subarray_sum_equals_k.cc": ENUMERATE + r"""
        const auto check = [](const std::vector<int>& values) {
            for (const int target : {-3, -1, 0, 1, 3, INT_MIN, INT_MAX}) {
                long long expected = 0;
                for (std::size_t i = 0; i < values.size(); ++i) {
                    long long sum = 0;
                    for (std::size_t j = i; j < values.size(); ++j) {
                        sum += values[j];
                        if (sum == target) ++expected;
                    }
                }
                assert(count_subarrays_with_sum(values, target) == expected);
            }
        };
        enumerate_arrays(6, -1, 1, check);
        check({INT_MIN, INT_MAX, 1, 0, INT_MAX, INT_MIN});
        const std::vector<int> zeros(100000, 0);
        assert(count_subarrays_with_sum(zeros, 0) == 5000050000LL);
    """,
    "data_structures/queues/sliding_window_maximum.cc": ENUMERATE + r"""
        enumerate_arrays(6, -1, 1, [](const std::vector<int>& values) {
            for (int k = 1; k <= static_cast<int>(values.size()); ++k) {
                std::vector<int> expected;
                for (std::size_t start = 0; start + k <= values.size(); ++start) {
                    int best = INT_MIN;
                    for (int offset = 0; offset < k; ++offset)
                        best = std::max(best, values[start + offset]);
                    expected.push_back(best);
                }
                assert(sliding_window_maximum(values, k) == expected);
            }
        });
        const std::array extremes{INT_MIN, INT_MAX, INT_MIN};
        assert((sliding_window_maximum(extremes, 2) == std::vector<int>{INT_MAX, INT_MAX}));
        for (const int k : {-1, 0, 4}) {
            bool rejected = false;
            try { sliding_window_maximum(extremes, k); }
            catch (const std::invalid_argument&) { rejected = true; }
            assert(rejected);
        }
        bool rejected = false;
        try { sliding_window_maximum({}, 1); }
        catch (const std::invalid_argument&) { rejected = true; }
        assert(rejected);
    """,
    "strings/minimum_window_substring.cc": r"""
        const auto strings = [](int maximum, std::string_view alphabet) {
            std::vector<std::string> result;
            std::string current;
            const auto visit = [&](const auto& self) -> void {
                result.push_back(current);
                if (static_cast<int>(current.size()) == maximum) return;
                for (const char character : alphabet) {
                    current.push_back(character);
                    self(self);
                    current.pop_back();
                }
            };
            visit(visit);
            return result;
        };
        const auto check = [](const std::string& text, const std::string& target) {
            std::array<std::size_t, 256> required{};
            for (const unsigned char character : target) ++required[character];
            std::string expected;
            bool found = target.empty();
            for (std::size_t start = 0; start < text.size() && !target.empty(); ++start) {
                std::array<std::size_t, 256> present{};
                for (std::size_t end = start; end < text.size(); ++end) {
                    ++present[static_cast<unsigned char>(text[end])];
                    bool covers = true;
                    for (std::size_t c = 0; c < required.size(); ++c)
                        if (present[c] < required[c]) covers = false;
                    if (covers && (!found || end - start + 1 < expected.size())) {
                        expected = text.substr(start, end - start + 1);
                        found = true;
                    }
                }
            }
            assert(minimum_window_substring(text, target) == expected);
        };
        for (const auto& text : strings(5, "ab"))
            for (const auto& target : strings(3, "abc")) check(text, target);
        check("ADOBECODEBANC", "ABC");
        check("abxba", "ab"); // Earliest equal-length solution.
        check(std::string{"\xff\0x\xff", 4}, std::string{"\0\xff", 2});
        check("aaaaa", "aaa");
    """,
    "data_structures/trees/binary_tree_level_order.cc": r"""
        const auto check = [](const TreeNode* root,
                              const std::vector<std::vector<int>>& expected) {
            assert(level_order(root) == expected);
            assert(level_order_recursive(root) == expected);
        };
        check(nullptr, {});
        TreeNode leaf{5};
        check(&leaf, {{5}});
        std::vector<TreeNode> nodes;
        for (int value = 0; value < 63; ++value) nodes.push_back({value});
        for (std::size_t i = 0; 2 * i + 2 < nodes.size(); ++i) {
            nodes[i].left = &nodes[2 * i + 1];
            nodes[i].right = &nodes[2 * i + 2];
        }
        std::vector<std::vector<int>> expected;
        for (int start = 0, width = 1; start < 63; start += width, width *= 2) {
            std::vector<int> level;
            for (int i = start; i < start + width; ++i) level.push_back(i);
            expected.push_back(level);
        }
        check(&nodes[0], expected);
        assert(nodes[0].left == &nodes[1]);
        TreeNode last{7}, middle{7, nullptr, &last}, root{7, &middle};
        check(&root, {{7}, {7}, {7}});
        TreeNode a{4}, b{5}, left{2, nullptr, &a}, right{3, &b};
        TreeNode sparse{1, &left, &right};
        check(&sparse, {{1}, {2, 3}, {4, 5}});
        assert(sparse.left == &left && sparse.right == &right);
        assert(left.right == &a && right.left == &b);
    """,
    "data_structures/trees/lowest_common_ancestor.cc": r"""
        // Equal values deliberately ensure comparisons use node identity.
        TreeNode a{5}, b{5}, c{5}, d{5};
        TreeNode left{5, &a, &b}, right{5, &c, &d};
        TreeNode root{5, &left, &right}, absent{5};
        const std::vector<const TreeNode*> nodes{&root, &left, &right, &a, &b, &c, &d};
        const std::vector<int> parents{-1, 0, 0, 1, 1, 2, 2};
        for (int i = 0; i < 7; ++i) {
            for (int j = 0; j < 7; ++j) {
                std::set<int> ancestors;
                for (int current = i; current != -1; current = parents[current])
                    ancestors.insert(current);
                int expected = j;
                while (!ancestors.contains(expected)) expected = parents[expected];
                assert(lowest_common_ancestor(&root, nodes[i], nodes[j]) == nodes[expected]);
            }
            assert(lowest_common_ancestor(&root, nodes[i], &absent) == nullptr);
            assert(lowest_common_ancestor(&root, &absent, nodes[i]) == nullptr);
        }
        assert(lowest_common_ancestor(&root, &absent, &absent) == nullptr);
        assert(lowest_common_ancestor(nullptr, &a, &b) == nullptr);
        assert(lowest_common_ancestor(&root, nullptr, &b) == nullptr);
        assert(lowest_common_ancestor(&root, &a, nullptr) == nullptr);
    """,
    "data_structures/trees/serialize_binary_tree.cc": r"""
        assert(serialize_tree(nullptr) == "#");
        assert(!deserialize_tree(" \n # \t"));
        const auto same_tree = [](const auto& self, const TreeNode* a,
                                  const TreeNode* b) -> bool {
            if (a == nullptr || b == nullptr) return a == b;
            return a->value == b->value && self(self, a->left.get(), b->left.get())
                   && self(self, a->right.get(), b->right.get());
        };
        for (unsigned mask = 0; mask < 256; ++mask) {
            const auto build = [&](const auto& self, unsigned index) -> std::unique_ptr<TreeNode> {
                if (index >= 8 || (mask & (1U << index)) == 0) return nullptr;
                auto node = std::make_unique<TreeNode>(index % 2 == 0 ? INT_MIN : INT_MAX);
                node->left = self(self, 2 * index + 1);
                node->right = self(self, 2 * index + 2);
                return node;
            };
            const auto original = build(build, 0);
            const auto encoded = serialize_tree(original.get());
            const auto decoded = deserialize_tree(encoded);
            assert(same_tree(same_tree, original.get(), decoded.get()));
            assert(serialize_tree(decoded.get()) == encoded);
        }
        auto skewed = deserialize_tree("0 # -1 # 2 # #");
        assert(skewed->right->right->value == 2);
        assert(!skewed->left && !skewed->right->left);
        for (const std::string invalid : {"", " ", "1", "1 #", "# #", "1 # # 2",
                                         "x # #", "1x # #", "2147483648 # #",
                                         "-2147483649 # #", "1 # x", "--1 # #"}) {
            bool rejected = false;
            try { deserialize_tree(invalid); }
            catch (const std::invalid_argument&) { rejected = true; }
            assert(rejected);
        }
    """,
    "data_structures/graphs/course_schedule.cc": r"""
        assert(can_finish_courses(0, {}));
        assert(can_finish_courses(4, {}));
        for (unsigned mask = 0; mask < 512; ++mask) {
            std::vector<std::pair<int, int>> edges;
            bool reachable[3][3]{};
            for (int from = 0; from < 3; ++from)
                for (int to = 0; to < 3; ++to)
                    if ((mask & (1U << (3 * from + to))) != 0) {
                        edges.emplace_back(to, from);
                        reachable[from][to] = true;
                    }
            for (int via = 0; via < 3; ++via)
                for (int from = 0; from < 3; ++from)
                    for (int to = 0; to < 3; ++to)
                        reachable[from][to] |= reachable[from][via] && reachable[via][to];
            const bool expected = !reachable[0][0] && !reachable[1][1] && !reachable[2][2];
            assert(can_finish_courses(3, edges) == expected);
            const auto copy = edges;
            edges.insert(edges.end(), copy.begin(), copy.end());
            assert(can_finish_courses(3, edges) == expected); // Parallel edges.
        }
        for (const auto& [count, edges] : std::vector<std::pair<int, std::vector<std::pair<int, int>>>>{
                {-1, {}}, {0, {{0, 0}}}, {2, {{-1, 0}}}, {2, {{0, 2}}}}) {
            bool rejected = false;
            try { can_finish_courses(count, edges); }
            catch (const std::invalid_argument&) { rejected = true; }
            assert(rejected);
        }
    """,
    "data_structures/graphs/dijkstra_shortest_path.cc": r"""
        // Every directed three-vertex graph with each non-self edge absent,
        // zero-weight, or weight 2. Compare with Floyd-Warshall.
        for (int code = 0; code < 729; ++code) {
            int digits = code;
            std::vector<std::vector<std::pair<int, int>>> graph(3);
            constexpr long long infinity = LLONG_MAX / 4;
            long long expected[3][3];
            for (int from = 0; from < 3; ++from)
                for (int to = 0; to < 3; ++to) {
                    expected[from][to] = from == to ? 0 : infinity;
                    if (from == to) continue;
                    const int state = digits % 3;
                    digits /= 3;
                    if (state != 0) {
                        const int weight = state == 1 ? 0 : 2;
                        graph[from].emplace_back(to, weight);
                        expected[from][to] = weight;
                    }
                }
            for (int via = 0; via < 3; ++via)
                for (int from = 0; from < 3; ++from)
                    for (int to = 0; to < 3; ++to)
                        expected[from][to] = std::min(expected[from][to],
                                                     expected[from][via] + expected[via][to]);
            const auto original = graph;
            for (int source = 0; source < 3; ++source) {
                const auto actual = dijkstra_shortest_paths(graph, source);
                assert(actual.size() == 3);
                for (int to = 0; to < 3; ++to) {
                    if (expected[source][to] == infinity) assert(!actual[to]);
                    else assert(actual[to] == expected[source][to]);
                }
            }
            assert(graph == original);
        }
        const std::vector<std::vector<std::pair<int, int>>> wide{
            {{0, 0}, {1, INT_MAX}, {1, 2}, {2, INT_MAX}}, {{2, INT_MAX}}, {{3, 1}}, {}};
        assert((dijkstra_shortest_paths(wide, 0)
                == std::vector<std::optional<long long>>{0, 2, INT_MAX, 1LL + INT_MAX}));
        for (const auto& graph : std::vector<std::vector<std::vector<std::pair<int, int>>>>{
                {}, {{{1, 0}}}, {{}, {{0, -1}}}, {{{-1, 2}}}}) {
            bool rejected = false;
            try { dijkstra_shortest_paths(graph, 0); }
            catch (const std::invalid_argument&) { rejected = true; }
            assert(rejected);
        }
        for (const int source : {-1, 4}) {
            bool rejected = false;
            try { dijkstra_shortest_paths(wide, source); }
            catch (const std::invalid_argument&) { rejected = true; }
            assert(rejected);
        }
    """,
    "data_structures/graphs/redundant_connection.cc": r"""
        const auto check = [](const std::vector<std::pair<int, int>>& edges) {
            std::vector<std::vector<int>> graph(6);
            std::optional<std::pair<int, int>> expected;
            for (const auto& [first, second] : edges) {
                std::array<bool, 6> seen{};
                std::vector<int> pending{first};
                seen[first] = true;
                while (!pending.empty()) {
                    const int current = pending.back();
                    pending.pop_back();
                    for (const int next : graph[current]) {
                        if (!seen[next]) {
                            seen[next] = true;
                            pending.push_back(next);
                        }
                    }
                }
                if (seen[second]) { expected = {first, second}; break; }
                graph[first].push_back(second);
                graph[second].push_back(first);
            }
            assert(redundant_connection(5, edges) == expected);
        };
        for (unsigned mask = 0; mask < 1024; ++mask) {
            unsigned bit = 0;
            std::vector<std::pair<int, int>> edges;
            for (int first = 1; first <= 5; ++first)
                for (int second = first + 1; second <= 5; ++second, ++bit)
                    if ((mask & (1U << bit)) != 0) edges.emplace_back(first, second);
            check(edges);
            std::reverse(edges.begin(), edges.end());
            check(edges);
        }
        check({{2, 2}});
        check({{1, 2}, {2, 1}});
        assert(!redundant_connection(0, {}));
        for (const auto& [count, edges] : std::vector<std::pair<int, std::vector<std::pair<int, int>>>>{
                {-1, {}}, {0, {{1, 1}}}, {2, {{0, 1}}}, {2, {{1, 3}}},
                {2, {{1, 1}, {1, 3}}}}) { // Validate even after a cycle-closing edge.
            bool rejected = false;
            try { redundant_connection(count, edges); }
            catch (const std::invalid_argument&) { rejected = true; }
            assert(rejected);
        }
    """,
    "dynamic_programming/house_robber.cc": ENUMERATE + r"""
        enumerate_arrays(6, 0, 3, [](const std::vector<int>& values) {
            long long expected = 0;
            for (unsigned mask = 0; mask < (1U << values.size()); ++mask) {
                if ((mask & (mask << 1)) != 0) continue;
                long long sum = 0;
                for (std::size_t i = 0; i < values.size(); ++i)
                    if ((mask & (1U << i)) != 0) sum += values[i];
                expected = std::max(expected, sum);
            }
            assert(rob_houses(values) == expected);
        });
        const std::array large{INT_MAX, 0, INT_MAX};
        assert(rob_houses(large) == 2LL * INT_MAX);
        const std::array invalid{5, -1, 8};
        bool rejected = false;
        try { rob_houses(invalid); }
        catch (const std::invalid_argument&) { rejected = true; }
        assert(rejected);
    """,
    "dynamic_programming/edit_distance.cc": r"""
        std::vector<std::string> words{""};
        for (int length = 1; length <= 4; ++length)
            for (unsigned bits = 0; bits < (1U << length); ++bits) {
                std::string word;
                for (int i = 0; i < length; ++i) word += (bits & (1U << i)) ? 'a' : 'b';
                words.push_back(word);
            }
        for (const auto& first : words)
            for (const auto& second : words) {
                std::vector<std::vector<int>> dp(first.size() + 1,
                                                 std::vector<int>(second.size() + 1));
                for (std::size_t i = 0; i <= first.size(); ++i) dp[i][0] = static_cast<int>(i);
                for (std::size_t j = 0; j <= second.size(); ++j) dp[0][j] = static_cast<int>(j);
                for (std::size_t i = 1; i <= first.size(); ++i)
                    for (std::size_t j = 1; j <= second.size(); ++j)
                        dp[i][j] = std::min({dp[i - 1][j] + 1, dp[i][j - 1] + 1,
                                           dp[i - 1][j - 1] + (first[i - 1] != second[j - 1])});
                assert(edit_distance(first, second) == dp.back().back());
            }
        assert(edit_distance("kitten", "sitting") == 3);
        assert(edit_distance("horse", "ros") == 3);
        assert(edit_distance("ab", "ba") == 2); // No transposition operation.
        assert(edit_distance(std::string{"a\0b", 3}, std::string{"a\0c", 3}) == 1);
    """,
}
