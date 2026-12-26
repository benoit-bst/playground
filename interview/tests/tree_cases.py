# Goal: Check binary-tree traversals, AVL invariants, and binary max-heap operations.
# Run through the main harness: CXX=g++-15 python3 interview/tests/test_modern_cpp.py
"""Deterministic regression cases for the introductory tree examples."""

CASES = {
    "data_structures/trees/binary_tree.cc": r"""
        std::vector<int> result{99};
        for (const auto traversal : {preorder, inorder, inorder_iterative, postorder}) {
            traversal(nullptr, result);
            assert((result == std::vector<int>{99}));
        }
        assert(countNodes(nullptr) == 0 && treeHeight(nullptr) == 0);
        assert(!contains(nullptr, 0));

        TreeNode low{INT_MIN}, high{INT_MAX}, duplicate{-1};
        TreeNode left{-1, &high, &duplicate};
        TreeNode root{0, &left, &low}; // Deliberately NOT a BST.
        result.clear();
        preorder(&root, result);
        assert((result == std::vector<int>{0, -1, INT_MAX, -1, INT_MIN}));
        result.clear();
        inorder(&root, result);
        assert((result == std::vector<int>{INT_MAX, -1, -1, 0, INT_MIN}));
        std::vector<int> iterative{99};
        inorder_iterative(&root, iterative);
        assert((iterative == std::vector<int>{99, INT_MAX, -1, -1, 0, INT_MIN}));
        result.clear();
        postorder(&root, result);
        assert((result == std::vector<int>{INT_MAX, -1, -1, INT_MIN, 0}));
        assert(countNodes(&root) == 5 && treeHeight(&root) == 3);
        for (int value : {INT_MIN, INT_MAX, -1, 0}) assert(contains(&root, value));
        assert(!contains(&root, 123));
        assert(root.left == &left && root.right == &low);
        assert(left.left == &high && left.right == &duplicate);
        for (const auto traversal : {preorder, inorder, inorder_iterative, postorder}) {
            result.clear();
            traversal(&low, result);
            assert((result == std::vector<int>{INT_MIN}));
        }
        assert(countNodes(&low) == 1 && treeHeight(&low) == 1);

        std::vector<TreeNode> chain(63);
        std::vector<int> expected(63);
        std::iota(expected.begin(), expected.end(), 0);
        for (std::size_t i = 0; i < chain.size(); ++i) {
            chain[i].value = static_cast<int>(i);
            if (i + 1 < chain.size()) chain[i].left = &chain[i + 1];
        }
        result.clear();
        preorder(chain.data(), result);
        assert(result == expected);
        std::reverse(expected.begin(), expected.end());
        for (const auto traversal : {inorder, inorder_iterative, postorder}) {
            result.clear();
            traversal(chain.data(), result);
            assert(result == expected);
        }
        assert(countNodes(chain.data()) == 63 && treeHeight(chain.data()) == 63);
        assert(contains(chain.data(), 62) && !contains(chain.data(), 63));
        // A deep chain exercises the explicit stack without recursive traversal.
        std::vector<TreeNode> deep(10000);
        for (std::size_t i = 0; i < deep.size(); ++i) {
            deep[i].value = static_cast<int>(i);
            if (i + 1 < deep.size()) deep[i].left = &deep[i + 1];
        }
        result.clear();
        inorder_iterative(deep.data(), result);
        assert(result.size() == deep.size());
        for (std::size_t i = 0; i < result.size(); ++i)
            assert(result[i] == static_cast<int>(deep.size() - 1 - i));
        for (std::size_t i = 0; i < deep.size(); ++i) {
            deep[i].left = nullptr;
            if (i + 1 < deep.size()) deep[i].right = &deep[i + 1];
        }
        result.clear();
        inorder_iterative(deep.data(), result);
        for (std::size_t i = 0; i < deep.size(); ++i)
            assert(result[i] == static_cast<int>(i));
    """,
    "data_structures/trees/avl_tree.cc": r"""
        auto validate = [&](auto&& self, const AVLNode* node,
                            long long lower, long long upper) -> int {
            if (node == nullptr) return 0;
            assert(lower < node->value && node->value < upper);
            const int left = self(self, node->left.get(), lower, node->value);
            const int right = self(self, node->right.get(), node->value, upper);
            assert(std::abs(left - right) <= 1);
            assert(node->height == 1 + std::max(left, right));
            assert(balanceFactor(node) == left - right);
            return 1 + std::max(left, right);
        };
        auto check = [&](const AVLNode* root, const std::set<int>& expected) {
            validate(validate, root, LLONG_MIN, LLONG_MAX);
            std::vector<int> actual;
            inorder(root, actual);
            assert(actual == std::vector<int>(expected.begin(), expected.end()));
            for (int value : expected) assert(contains(root, value));
            for (int value : {INT_MIN, INT_MAX, -1, 0, 1000})
                assert(contains(root, value) == expected.contains(value));
        };
        check(nullptr, {});
        assert(height(nullptr) == 0 && balanceFactor(nullptr) == 0);
        // LL, RR, LR, RL: each must promote 20 and keep both children.
        for (const auto& values : {std::array{30, 20, 10}, std::array{10, 20, 30},
                                  std::array{30, 10, 20}, std::array{10, 30, 20}}) {
            std::unique_ptr<AVLNode> root;
            for (int value : values) insert(root, value);
            assert(root->value == 20 && root->left->value == 10
                                     && root->right->value == 30);
            check(root.get(), {10, 20, 30});
        }
        std::array order{0, 1, 2, 3, 4, 5};
        do {
            std::unique_ptr<AVLNode> root;
            std::set<int> expected;
            for (int value : order) {
                insert(root, value);
                expected.insert(value);
                check(root.get(), expected);
            }
        } while (std::next_permutation(order.begin(), order.end()));
        for (int direction : {-1, 1}) {
            std::unique_ptr<AVLNode> root;
            std::set<int> expected;
            for (int i = 0; i < 256; ++i) {
                insert(root, direction * i);
                expected.insert(direction * i);
                check(root.get(), expected);
            }
        }
        std::unique_ptr<AVLNode> root;
        std::set<int> expected;
        std::mt19937 rng(51);
        for (int step = 0; step < 1000; ++step) {
            const int value = step == 0 ? INT_MIN : step == 1 ? INT_MAX
                              : static_cast<int>(rng() % 401) - 200;
            insert(root, value);
            expected.insert(value);
            check(root.get(), expected);
            const auto* previous = root.get();
            insert(root, value); // Duplicates change neither shape nor contents.
            assert(root.get() == previous);
            check(root.get(), expected);
        }
    """,
    "data_structures/trees/binary_heap.cc": r"""
        BinaryMaxHeap empty;
        assert(empty.empty() && empty.size() == 0 && !empty.peek() && !empty.pop());
        assert(empty.inorder_iterative().empty());
        const std::array demo_input{3, 1, 6, 5, 2, 4};
        BinaryMaxHeap demo(demo_input);
        assert((demo.inorder_iterative() == std::vector<int>{1, 5, 2, 6, 3, 4}));
        demo.push(7);
        const auto& observed = demo;
        assert((observed.inorder_iterative() == std::vector<int>{1, 5, 2, 7, 3, 6, 4}));
        assert(demo.size() == 7 && demo.pop() == 7);
        assert((demo.inorder_iterative() == std::vector<int>{1, 5, 2, 6, 3, 4}));
        std::mt19937 rng(73);
        for (int length = 0; length <= 100; ++length) {
            std::vector<int> input;
            for (int i = 0; i < length; ++i)
                input.push_back(static_cast<int>(rng() % 21) - 10);
            const auto original = input;
            BinaryMaxHeap heap(input);
            assert(input == original && heap.size() == input.size());
            auto traversal = heap.inorder_iterative();
            assert(heap.size() == input.size());
            std::sort(traversal.begin(), traversal.end(), std::greater<int>{});
            std::sort(input.begin(), input.end(), std::greater<int>{});
            assert(traversal == input);
            for (int value : input) {
                assert(heap.peek() == value && heap.pop() == value);
            }
            assert(heap.empty() && !heap.peek() && !heap.pop());
        }
        BinaryMaxHeap actual;
        std::priority_queue<int> expected;
        for (int value : {INT_MIN, INT_MAX, INT_MIN, INT_MAX, -1, 0}) {
            actual.push(value);
            expected.push(value);
        }
        for (int step = 0; step < 10000; ++step) {
            if (rng() % 3 != 0) {
                const int value = static_cast<int>(rng() % 1001) - 500;
                actual.push(value);
                expected.push(value);
            } else if (expected.empty()) {
                assert(!actual.pop());
            } else {
                assert(actual.pop() == expected.top());
                expected.pop();
            }
            assert(actual.size() == expected.size());
            assert(actual.empty() == expected.empty());
            if (expected.empty()) assert(!actual.peek());
            else assert(actual.peek() == expected.top());
        }
        BinaryMaxHeap copied = actual;
        BinaryMaxHeap assigned;
        assigned = actual;
        const auto old_size = actual.size();
        copied.push(INT_MAX);
        assert(copied.pop() == INT_MAX && actual.size() == old_size);
        while (!expected.empty()) {
            assert(actual.pop() == expected.top());
            assert(assigned.pop() == expected.top());
            assert(copied.pop() == expected.top());
            expected.pop();
        }
        actual.push(42); // Reuse after draining.
        assert(actual.peek() == 42 && actual.pop() == 42);
        assert(!actual.pop() && !copied.pop() && !assigned.pop());
    """,
}
