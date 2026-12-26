/*
Goal: Visit a binary tree one level at a time, left to right.
Example: root 3, children 9 and 20, with 20's children 15 and 7
         -> [[3], [9, 20], [15, 7]].
Difficulty: Medium. Time: O(n). Extra space: O(w), excluding output;
            w is the maximum level width.
Contract: Input is an acyclic tree with no shared nodes. nullptr gives [].
          Nodes are borrowed, never modified or deleted.
Approaches:
  - BFS with a queue: snapshot its size before processing each level.
  - Recursive DFS: use the depth to choose the output row, visiting left first.
    Time: O(n). Extra space: O(h) call stack, excluding output; h is tree height.
    A very deep tree can exhaust the call stack; prefer BFS in that case.
Compile (from this directory): g++ -std=c++20 binary_tree_level_order.cc -o /tmp/binary_tree_level_order
Run: /tmp/binary_tree_level_order
*/
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int value;
    TreeNode* left = nullptr;
    TreeNode* right = nullptr;
};

vector<vector<int>> level_order(const TreeNode* root) {
    if (root == nullptr) return {};
    queue<const TreeNode*> pending;
    pending.push(root);
    vector<vector<int>> result;
    while (!pending.empty()) {
        const size_t width = pending.size();
        vector<int> level;
        for (size_t index = 0; index < width; ++index) {
            const TreeNode* node = pending.front();
            pending.pop();
            level.push_back(node->value);
            if (node->left != nullptr) pending.push(node->left);
            if (node->right != nullptr) pending.push(node->right);
        }
        result.push_back(move(level));
    }
    return result;
}

// Visit each node and append its value to the row for its depth.
void collect_levels(const TreeNode* node, size_t depth, vector<vector<int>>& result) {
    if (node == nullptr) return;

    if (depth == result.size())
        result.push_back({}); // First node encountered at this depth.
    result[depth].push_back(node->value);

    collect_levels(node->left, depth + 1, result);
    collect_levels(node->right, depth + 1, result);
}

vector<vector<int>> level_order_recursive(const TreeNode* root) {
    vector<vector<int>> result;
    collect_levels(root, 0, result);
    return result;
}

int main() {
    TreeNode nine{9}, fifteen{15}, seven{7};
    TreeNode twenty{20, &fifteen, &seven};
    TreeNode root{3, &nine, &twenty};
    const auto iterative = level_order(&root);
    const auto recursive = level_order_recursive(&root);
    const vector<vector<int>> expected{{3}, {9, 20}, {15, 7}};
    assert(recursive == expected);
    assert(recursive == iterative);

    cout << "Recursive level order:\n";
    for (const auto& level : recursive) {
        for (const int value : level) cout << value << ' ';
        cout << '\n';
    }
    return 0;
}
