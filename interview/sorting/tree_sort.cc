/*
 * Goal: Sort values by inserting them into a binary search tree, then visiting
 * the nodes in order (left subtree, node, right subtree).
 * Example: {12,11,13,5,6,7} becomes {5,6,7,11,12,13}.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 tree_sort.cc -o /tmp/tree_sort
 * Run: /tmp/tree_sort
 */
#include <array>
#include <iostream>
#include <memory>
#include <span>
using namespace std;

struct TreeNode
{
    int value;
    size_t count = 1;
    unique_ptr<TreeNode> left;
    unique_ptr<TreeNode> right;

    explicit TreeNode(int value) : value(value) {}
};

void insertNode(unique_ptr<TreeNode>& node, int value)
{
    if (!node)
        node = make_unique<TreeNode>(value);
    else if (value < node->value)
        insertNode(node->left, value);
    else if (value > node->value)
        insertNode(node->right, value);
    else
        node->count++; // Keep duplicates without adding identical nodes.
}

void writeInOrder(const TreeNode* node, span<int> arr, size_t& index)
{
    if (!node)
        return;

    writeInOrder(node->left.get(), arr, index);
    for (size_t i = 0; i < node->count; i++)
        arr[index++] = node->value;
    writeInOrder(node->right.get(), arr, index);
}

// Time: O(N log N) on average, O(N^2) in the worst case. Extra space: O(N).
// This simple tree is not balanced: sorted input can create a chain of nodes
// and O(N) recursion depth. Use a balanced tree for large/adversarial inputs.
void treeSort(span<int> arr)
{
    unique_ptr<TreeNode> root;
    for (const int value : arr)
        insertNode(root, value);

    size_t index = 0;
    writeInOrder(root.get(), arr, index);
}

void printArray(span<const int> arr)
{
    for (const int value : arr)
        cout << value << " ";
    cout << "\n";
}

int main()
{
    auto arr = array{ 12, 11, 13, 5, 6, 7 };

    treeSort(arr);

    cout << "Sorted array is\n";
    printArray(arr);
    return 0;
}
