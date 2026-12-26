/*
Goal: Build a general binary tree and practice its three depth-first traversals.
Example:
           10
          /  \
         30   20
        /  \    \
       40  50    60
  Preorder  (root, left, right): 10 30 40 50 20 60
  Inorder   (left, root, right): 40 30 50 10 20 60
  Postorder (left, right, root): 40 50 30 60 20 10

Traversal steps (each column is a separate traversal of the same tree):

  Step    Preorder       Inorder        Postorder
   1      10 (root)     40 (leaf)      40 (leaf)
   2      30            30             50 (leaf)
   3      40 (leaf)     50 (leaf)      30 (children done)
   4      50 (leaf)     10 (root)      60 (leaf)
   5      20            20             20 (child done)
   6      60 (leaf)     60 (leaf)      10 (root last)

For example, preorder follows these recursive calls:
  visit 10 -> visit 30 -> visit 40 -> return to 30 -> visit 50
           -> return to 10 -> visit 20 -> visit 60.
Returning to a parent does NOT append its value again.

Iterative inorder uses an explicit stack (top on the right), not recursion:
  Step   Action                           Stack       Output
   1     Push 10,30,40; pop/visit 40       [10,30]     [40]
   2     Pop/visit 30; go right to 50      [10]        [40,30]
   3     Push 50; pop/visit 50             [10]        [40,30,50]
   4     Pop/visit 10; go right to 20      []          [40,30,50,10]
   5     Push 20; pop/visit 20; go to 60   []          [40,30,50,10,20]
   6     Push 60; pop/visit 60             []          [40,30,50,10,20,60]

Height is computed from the leaves upward:

             10 [h=3]              height = 1 + max(left, right)
            /        \
       30 [h=2]     20 [h=2]        null child: h=0
       /     \          \
   40 [h=1] 50 [h=1]   60 [h=1]    leaf: 1 + max(0, 0) = 1

Contract: A binary tree has at most two children per node. Unlike a BST, values
          need not be ordered. Nodes are borrowed; input must have no cycles or
          shared nodes. Traversals append to the supplied output vector.
          Empty trees have size and height 0; a leaf has height 1.
Complexity: Each traversal, count, and search takes O(n) worst-case time;
            height also takes O(n). Recursion uses O(h) stack space, excluding
            traversal output. A very deep tree can exhaust the call stack.
            Iterative inorder uses O(h) explicit stack space instead.
Compile: g++ -std=c++20 binary_tree.cc -o /tmp/binary_tree
Run: /tmp/binary_tree
*/
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int value;
    TreeNode* left = nullptr;
    TreeNode* right = nullptr;
};

void preorder(const TreeNode* node, vector<int>& result) {
    if (node == nullptr) return;
    result.push_back(node->value);
    preorder(node->left, result);
    preorder(node->right, result);
}

void inorder(const TreeNode* node, vector<int>& result) {
    if (node == nullptr) return;
    inorder(node->left, result);
    result.push_back(node->value);
    inorder(node->right, result);
}

// Same append-to-result contract as inorder(), but without recursive calls.
void inorder_iterative(const TreeNode* node, vector<int>& result) {
    stack<const TreeNode*> pending;
    const TreeNode* current = node;

    while (current != nullptr || !pending.empty()) {
        // Save ancestors while descending to the leftmost unvisited node.
        while (current != nullptr) {
            pending.push(current);
            current = current->left;
        }

        current = pending.top();
        pending.pop();
        result.push_back(current->value);
        current = current->right;
    }
}

void postorder(const TreeNode* node, vector<int>& result) {
    if (node == nullptr) return;
    postorder(node->left, result);
    postorder(node->right, result);
    result.push_back(node->value);
}

size_t countNodes(const TreeNode* node) {
    if (node == nullptr) return 0;
    return 1 + countNodes(node->left) + countNodes(node->right);
}

size_t treeHeight(const TreeNode* node) {
    if (node == nullptr) return 0;
    return 1 + max(treeHeight(node->left), treeHeight(node->right));
}

bool contains(const TreeNode* node, int value) {
    if (node == nullptr) return false;
    return node->value == value || contains(node->left, value)
                                || contains(node->right, value);
}

int main() {
    TreeNode forty{40}, fifty{50}, sixty{60};
    TreeNode thirty{30, &forty, &fifty};
    TreeNode twenty{20, nullptr, &sixty};
    TreeNode root{10, &thirty, &twenty};

    vector<int> pre, in, in_iterative, post;
    preorder(&root, pre);
    inorder(&root, in);
    inorder_iterative(&root, in_iterative);
    assert(in_iterative == in);
    postorder(&root, post);
    assert((pre == vector<int>{10, 30, 40, 50, 20, 60}));
    assert((in == vector<int>{40, 30, 50, 10, 20, 60}));
    assert((post == vector<int>{40, 50, 30, 60, 20, 10}));

    cout << "Preorder: ";
    for (int value : pre) cout << value << ' ';
    cout << "\nInorder: ";
    for (int value : in) cout << value << ' ';
    cout << "\nIterative inorder: ";
    for (int value : in_iterative) cout << value << ' ';
    cout << "\nPostorder: ";
    for (int value : post) cout << value << ' ';
    cout << "\nNodes: " << countNodes(&root)
         << "\nHeight: " << treeHeight(&root)
         << "\nContains 50: " << boolalpha << contains(&root, 50) << '\n';
    return 0;
}
