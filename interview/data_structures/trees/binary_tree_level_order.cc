/*
Goal: Visit a binary tree one level at a time, left to right.
Example: root 3, children 9 and 20, with 20's children 15 and 7
         -> [[3], [9, 20], [15, 7]].
Difficulty: Medium. Time: O(n). Extra space: O(w), excluding output;
            w is the maximum level width.
Contract: Input is an acyclic tree with no shared nodes. nullptr gives [].
          Nodes are borrowed, never modified or deleted.
Approach: BFS with a queue. Snapshot its size before processing each level,
          so newly queued children belong to the next output row.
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

int main() {
    TreeNode nine{9}, fifteen{15}, seven{7};
    TreeNode twenty{20, &fifteen, &seven};
    TreeNode root{3, &nine, &twenty};
    for (const auto& level : level_order(&root)) {
        for (const int value : level) cout << value << ' ';
        cout << '\n';
    }
    return 0;
}
