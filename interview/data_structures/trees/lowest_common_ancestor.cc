/*
Goal: Find the deepest node that is an ancestor of two specified nodes in a
      general binary tree (not necessarily a binary search tree).
Example: root 3, children 5 and 1 -> LCA(5, 1) is node 3; LCA(3, 5) is 3.
Difficulty: Medium. Time: O(n). Extra space: O(h) recursion stack.
Contract: Nodes are identified by pointer, not value; a node is its own ancestor.
          Return nullptr if either target is null or absent. Equal targets are
          allowed. Input is an acyclic tree with no shared nodes and is borrowed.
Approach: Postorder recursion returns a two-bit mask recording which targets
          exist below each node, together with the lowest completed ancestor.
Compile (from this directory): g++ -std=c++20 lowest_common_ancestor.cc -o /tmp/lowest_common_ancestor
Run: /tmp/lowest_common_ancestor
*/
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int value;
    TreeNode* left = nullptr;
    TreeNode* right = nullptr;
};

const TreeNode* lowest_common_ancestor(const TreeNode* root,
                                      const TreeNode* first,
                                      const TreeNode* second) {
    if (first == nullptr || second == nullptr) return nullptr;
    const auto visit = [&](const auto& self, const TreeNode* node)
            -> pair<const TreeNode*, unsigned> {
        if (node == nullptr) return {nullptr, 0};
        const auto left = self(self, node->left);
        const auto right = self(self, node->right);
        unsigned found = left.second | right.second;
        if (node == first) found |= 1;
        if (node == second) found |= 2;
        if (left.first != nullptr) return {left.first, found};
        if (right.first != nullptr) return {right.first, found};
        return {found == 3 ? node : nullptr, found};
    };
    return visit(visit, root).first;
}

int main() {
    TreeNode five{5}, one{1};
    TreeNode root{3, &five, &one};
    cout << lowest_common_ancestor(&root, &five, &one)->value << '\n'; // 3
    return 0;
}
