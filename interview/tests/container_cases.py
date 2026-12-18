# Goal: Test the nine instructional container implementations against STL oracles.
# Example: Compare randomized LRU accesses with a simple vector-based recency model.
# Compile: No Python build; the main runner compiles the embedded C++20 assertions.
# Syntax check: python3 -m py_compile container_cases.py
# Run: CXX=g++-15 python3 interview/tests/test_modern_cpp.py
"""Deterministic edge cases and differential tests for the container exercises."""

CASES = {
    "data_structures/hash_tables/hash_map.cc": r"""
        bool rejected = false;
        try { IntHashMap invalid(0); }
        catch (const std::invalid_argument&) { rejected = true; }
        assert(rejected);
        IntHashMap actual(1);
        std::unordered_map<int, int> expected;
        std::mt19937 rng(31);
        for (int step = 0; step < 12000; ++step) {
            const int key = static_cast<int>(rng() % 201) - 100;
            const int value = static_cast<int>(rng() % 2001) - 1000;
            switch (rng() % 3) {
                case 0: {
                    const bool fresh = !expected.contains(key);
                    expected[key] = value;
                    assert(actual.put(key, value) == fresh);
                    break;
                }
                case 1: assert(actual.erase(key) == (expected.erase(key) != 0)); break;
                default: {
                    const auto found = expected.find(key);
                    const auto result = actual.get(key);
                    assert(result.has_value() == (found != expected.end()));
                    if (result) assert(*result == found->second);
                }
            }
            assert(actual.size() == expected.size());
            assert(actual.empty() == expected.empty());
        }
        for (int key : {INT_MIN, -1, 0, INT_MAX}) {
            actual.put(key, -1);
            assert(actual.get(key) == -1);
        }
        IntHashMap copied(actual);
        actual.put(INT_MIN, 7);
        assert(copied.get(INT_MIN) == -1);
        IntHashMap assigned;
        assigned = copied;
        copied.erase(INT_MAX);
        assert(assigned.get(INT_MAX) == -1);
        assert(actual.bucket_count() > 1);
    """,
    "data_structures/stacks/min_stack.cc": r"""
        MinStack actual;
        std::vector<int> expected;
        assert(!actual.pop() && !actual.top() && !actual.get_min());
        for (int value : {INT_MAX, INT_MIN, INT_MIN, 0}) {
            actual.push(value); expected.push_back(value);
        }
        std::mt19937 rng(17);
        for (int step = 0; step < 8000; ++step) {
            if (rng() % 2 == 0) {
                const int value = static_cast<int>(rng() % 21) - 10;
                actual.push(value); expected.push_back(value);
            } else if (expected.empty()) {
                assert(!actual.pop());
            } else {
                assert(actual.pop() == expected.back()); expected.pop_back();
            }
            assert(actual.size() == expected.size());
            assert(actual.empty() == expected.empty());
            if (expected.empty()) assert(!actual.top() && !actual.get_min());
            else {
                assert(actual.top() == expected.back());
                assert(actual.get_min() == *std::min_element(expected.begin(), expected.end()));
            }
        }
        MinStack copied = actual;
        const auto old_size = actual.size();
        copied.push(0);
        assert(actual.size() == old_size);
    """,
    "data_structures/queues/circular_queue.cc": r"""
        bool rejected = false;
        try { CircularQueue invalid(-1); }
        catch (const std::invalid_argument&) { rejected = true; }
        assert(rejected);
        std::mt19937 rng(27);
        for (int capacity = 0; capacity <= 9; ++capacity) {
            CircularQueue actual(capacity);
            std::deque<int> expected;
            assert(actual.capacity() == static_cast<std::size_t>(capacity));
            for (int step = 0; step < 2500; ++step) {
                if (rng() % 2 == 0) {
                    const int value = static_cast<int>(rng() % 101) - 50;
                    const bool room = expected.size() < static_cast<std::size_t>(capacity);
                    assert(actual.push(value) == room);
                    if (room) expected.push_back(value);
                } else if (expected.empty()) assert(!actual.pop());
                else { assert(actual.pop() == expected.front()); expected.pop_front(); }
                assert(actual.size() == expected.size());
                assert(actual.empty() == expected.empty());
                assert(actual.full() == (expected.size() == static_cast<std::size_t>(capacity)));
                if (expected.empty()) assert(!actual.front());
                else assert(actual.front() == expected.front());
            }
            CircularQueue copied = actual;
            while (!expected.empty()) {
                assert(copied.pop() == expected.front()); expected.pop_front();
            }
            assert(copied.empty() && !copied.pop());
            if (!actual.empty()) assert(actual.front());
        }
    """,
    "data_structures/heaps/binary_min_heap.cc": r"""
        for (int length = 0, count = 1; length <= 7; ++length, count *= 3) {
            for (int encoding = 0; encoding < count; ++encoding) {
                std::vector<int> input(static_cast<std::size_t>(length));
                int rest = encoding;
                for (auto& value : input) { value = rest % 3 - 1; rest /= 3; }
                BinaryMinHeap heap(input);
                std::sort(input.begin(), input.end());
                for (int value : input) {
                    assert(heap.peek() == value);
                    assert(heap.pop() == value);
                }
                assert(heap.empty() && !heap.peek() && !heap.pop());
            }
        }
        BinaryMinHeap actual;
        std::priority_queue<int, std::vector<int>, std::greater<int>> expected;
        std::mt19937 rng(19);
        for (int step = 0; step < 15000; ++step) {
            if (rng() % 2 == 0 || expected.empty()) {
                const int value = static_cast<int>(rng() % 201) - 100;
                actual.push(value); expected.push(value);
            } else { assert(actual.pop() == expected.top()); expected.pop(); }
            assert(actual.size() == expected.size());
            if (expected.empty()) assert(!actual.peek());
            else assert(actual.peek() == expected.top());
        }
        actual.push(INT_MIN); actual.push(INT_MAX);
        assert(actual.pop() == INT_MIN);
    """,
    "data_structures/hash_tables/randomized_set.cc": r"""
        RandomizedSet actual(7);
        std::unordered_set<int> expected;
        assert(!actual.get_random());
        std::mt19937 rng(37);
        for (int step = 0; step < 12000; ++step) {
            const int value = static_cast<int>(rng() % 51) - 25;
            if (rng() % 2 == 0) assert(actual.insert(value) == expected.insert(value).second);
            else assert(actual.erase(value) == (expected.erase(value) != 0));
            assert(actual.size() == expected.size());
            assert(actual.empty() == expected.empty());
            for (int candidate = -25; candidate <= 25; ++candidate)
                assert(actual.contains(candidate) == expected.contains(candidate));
            const auto sampled = actual.get_random();
            assert(sampled.has_value() == !expected.empty());
            if (sampled) assert(expected.contains(*sampled));
        }
        for (int value : expected) assert(actual.erase(value));
        assert(actual.empty() && !actual.get_random());
        actual.insert(INT_MIN); assert(actual.get_random() == INT_MIN);
        actual.erase(INT_MIN); actual.insert(INT_MAX);
        assert(actual.get_random() == INT_MAX);
        RandomizedSet first(123), second(123);
        for (int value : {1, 2, 3}) { first.insert(value); second.insert(value); }
        for (int trial = 0; trial < 100; ++trial) assert(first.get_random() == second.get_random());
    """,
    "data_structures/hash_tables/time_based_key_value_store.cc": r"""
        TimeMap actual;
        assert(!actual.get("missing", 0));
        actual.set("", "", INT_MIN);
        assert(actual.get("", INT_MIN) == "");
        actual.set("", "latest", INT_MAX);
        assert(actual.get("", INT_MAX) == "latest");
        actual.set("", "replacement", INT_MAX);
        assert(actual.get("", INT_MAX) == "replacement");
        bool rejected = false;
        try { actual.set("", "bad", 0); }
        catch (const std::invalid_argument&) { rejected = true; }
        assert(rejected && actual.get("", INT_MAX) == "replacement");
        std::map<std::string, std::map<int, std::string>> expected;
        std::array<int, 7> latest{};
        std::mt19937 rng(47);
        for (int step = 0; step < 3000; ++step) {
            const auto index = rng() % latest.size();
            const auto key = std::to_string(index);
            latest[index] += static_cast<int>(rng() % 3);
            const auto value = std::to_string(step);
            actual.set(key, value, latest[index]);
            expected[key][latest[index]] = value;
            for (int trial = 0; trial < 5; ++trial) {
                const int timestamp = static_cast<int>(rng() % 500) - 1;
                auto found = expected[key].upper_bound(timestamp);
                const auto result = actual.get(key, timestamp);
                if (found == expected[key].begin()) assert(!result);
                else { --found; assert(result == found->second); }
            }
        }
    """,
    "data_structures/trees/fenwick_tree.cc": r"""
        std::mt19937 rng(53);
        for (int length = 0; length <= 32; ++length) {
            std::vector<int> input(static_cast<std::size_t>(length));
            for (auto& value : input) value = static_cast<int>(rng() % 21) - 10;
            FenwickTree actual(input);
            std::vector<long long> expected(input.begin(), input.end());
            assert(actual.size() == input.size());
            for (int step = 0; step < 150; ++step) {
                if (!expected.empty()) {
                    const auto index = rng() % expected.size();
                    const int delta = static_cast<int>(rng() % 21) - 10;
                    actual.add(index, delta); expected[index] += delta;
                }
                for (std::size_t begin = 0; begin <= expected.size(); ++begin) {
                    long long sum = 0;
                    for (auto end = begin; end <= expected.size(); ++end) {
                        assert(actual.range_sum(begin, end) == sum);
                        if (begin == 0) assert(actual.prefix_sum(end) == sum);
                        if (end < expected.size()) sum += expected[end];
                    }
                }
            }
            for (int variant = 0; variant < 4; ++variant) {
                bool rejected = false;
                try {
                    if (variant == 0) actual.add(actual.size(), 1);
                    if (variant == 1) actual.prefix_sum(actual.size() + 1);
                    if (variant == 2) actual.range_sum(1, 0);
                    if (variant == 3) actual.range_sum(0, actual.size() + 1);
                } catch (const std::out_of_range&) { rejected = true; }
                assert(rejected);
            }
        }
        const std::array large{INT_MAX, INT_MAX, INT_MIN};
        FenwickTree wide(large);
        assert(wide.prefix_sum(2) == 2LL * INT_MAX);
        assert(wide.range_sum(0, 3) == 2LL * INT_MAX + INT_MIN);
    """,
    "data_structures/trees/segment_tree.cc": r"""
        std::mt19937 rng(59);
        for (int length = 0; length <= 32; ++length) {
            std::vector<int> expected(static_cast<std::size_t>(length));
            for (auto& value : expected) value = static_cast<int>(rng() % 21) - 10;
            SegmentTree actual(expected);
            assert(actual.size() == expected.size());
            for (int step = 0; step < 150; ++step) {
                if (!expected.empty()) {
                    const auto index = rng() % expected.size();
                    const int value = static_cast<int>(rng() % 21) - 10;
                    actual.set(index, value); expected[index] = value;
                }
                for (std::size_t begin = 0; begin <= expected.size(); ++begin) {
                    long long sum = 0;
                    for (auto end = begin; end <= expected.size(); ++end) {
                        assert(actual.range_sum(begin, end) == sum);
                        if (end < expected.size()) sum += expected[end];
                    }
                }
            }
            for (int variant = 0; variant < 3; ++variant) {
                bool rejected = false;
                try {
                    if (variant == 0) actual.set(actual.size(), 1);
                    if (variant == 1) actual.range_sum(1, 0);
                    if (variant == 2) actual.range_sum(0, actual.size() + 1);
                } catch (const std::out_of_range&) { rejected = true; }
                assert(rejected);
            }
        }
        const std::array large{INT_MAX, INT_MAX, INT_MIN};
        SegmentTree wide(large);
        assert(wide.range_sum(0, 2) == 2LL * INT_MAX);
        wide.set(2, INT_MAX);
        assert(wide.range_sum(0, 3) == 3LL * INT_MAX);
    """,
    "data_structures/caches/lru.cc": r"""
        static_assert(!std::is_copy_constructible_v<LRUCache>);
        static_assert(!std::is_move_constructible_v<LRUCache>);
        bool rejected = false;
        try { LRUCache invalid(-1); }
        catch (const std::invalid_argument&) { rejected = true; }
        assert(rejected);
        std::mt19937 rng(61);
        for (int capacity = 0; capacity <= 8; ++capacity) {
            LRUCache actual(capacity);
            std::vector<std::pair<int, int>> expected;
            assert(actual.capacity() == static_cast<std::size_t>(capacity));
            for (int step = 0; step < 5000; ++step) {
                const int key = static_cast<int>(rng() % 17) - 8;
                auto found = std::find_if(expected.begin(), expected.end(),
                    [key](const auto& entry) { return entry.first == key; });
                if (rng() % 2 == 0) {
                    const int value = static_cast<int>(rng() % 101) - 50;
                    actual.put(key, value);
                    if (found != expected.end()) expected.erase(found);
                    if (capacity > 0) expected.insert(expected.begin(), {key, value});
                    if (expected.size() > static_cast<std::size_t>(capacity)) expected.pop_back();
                } else {
                    const auto result = actual.get(key);
                    assert(result.has_value() == (found != expected.end()));
                    if (found != expected.end()) {
                        const auto entry = *found;
                        assert(result == entry.second);
                        expected.erase(found); expected.insert(expected.begin(), entry);
                    }
                }
                assert(actual.size() == expected.size());
                assert(actual.empty() == expected.empty());
                std::vector<int> keys;
                for (const auto& entry : expected) keys.push_back(entry.first);
                assert(actual.keys() == keys);
            }
        }
        LRUCache one(1);
        one.put(INT_MIN, -1); assert(one.get(INT_MIN) == -1);
        one.put(INT_MIN, INT_MAX); assert(one.get(INT_MIN) == INT_MAX);
        one.refer(7); assert(!one.get(INT_MIN) && one.get(7) == 7);
        std::ostringstream capture;
        auto* previous = std::cout.rdbuf(capture.rdbuf());
        one.display(); std::cout.rdbuf(previous);
        assert(capture.str() == "7 \n");
    """,
}
