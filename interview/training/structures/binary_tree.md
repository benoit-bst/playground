# Binary tree

A hierarchical structure with at most two children per node. A binary tree is not automatically a binary search tree or a balanced tree.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Expression trees, hierarchy traversal and serialization.
- Level-order traversal and ancestor queries.

**Choose something else:** Use an adjacency-list graph when nodes may have multiple parents or cycles.

## Representation and guarantees

A root owns or references its children; the shape may encode syntax, hierarchy, or decisions. A proper tree is acyclic and every non-root node has one parent. Let h be height and w maximum level width.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| Unordered value search / DFS / BFS | O(n) |
| DFS recursion stack / iterative inorder stack | O(h), worst O(n) |
| Inorder traversal output | O(n) |
| BFS queue | O(w), worst O(n) |
| Storage | O(n) nodes |

## Specifications and pitfalls

- Without a search-order invariant, comparing values cannot eliminate half the tree.
- Use unique_ptr for single ownership and raw pointers/references only as borrowed observers. Shared children turn the structure into a DAG, not a proper tree.
- Node identity and equal node values are different concepts in lowest-common-ancestor problems.
- A skewed tree can overflow the call stack during recursive algorithms or recursive destruction; iterative approaches may be necessary.

## Example

Standalone C++20 example:

```cpp
#include <memory>
#include <cassert>
#include <stack>
#include <vector>

struct Node {
    int value;
    std::unique_ptr<Node> left, right;
    explicit Node(int v) : value(v) {}
};

// Left -> node -> right, using an explicit stack instead of recursion.
// Nodes are borrowed and are neither modified nor deleted.
std::vector<int> inorder_iterative(const Node* root) {
    std::vector<int> result;
    std::stack<const Node*> pending;
    const Node* current = root;

    while (current != nullptr || !pending.empty()) {
        // Remember each ancestor while descending as far left as possible.
        while (current != nullptr) {
            pending.push(current);
            current = current->left.get();
        }

        current = pending.top();
        pending.pop();
        result.push_back(current->value);
        current = current->right.get(); // Explore this subtree next.
    }
    return result;
}

int main() {
    assert(inorder_iterative(nullptr).empty());
    auto root = std::make_unique<Node>(10);
    assert((inorder_iterative(root.get()) == std::vector<int>{10}));
    root->left = std::make_unique<Node>(5);
    root->right = std::make_unique<Node>(20);
    root->left->right = std::make_unique<Node>(7);
    assert((inorder_iterative(root.get()) == std::vector<int>{5, 7, 10, 20}));
    assert(root->left->value == 5); // Traversal leaves the tree unchanged.
}

```

The example tree and traversal steps (stack top is on the right):

```text
       10
      /  \
     5    20
      \
       7

Step   Action                         Stack      Output
 1     Push the left path 10, 5       [10, 5]    []
 2     Pop/visit 5; go right to 7      [10]       [5]
 3     Push 7, then pop/visit it      [10]       [5, 7]
 4     Pop/visit 10; go right to 20   []         [5, 7, 10]
 5     Push 20, then pop/visit it     []         [5, 7, 10, 20]
```

Each node is pushed and popped once: O(n) time, O(h) stack space, plus O(n)
for the returned vector. Inorder produces sorted values only for a binary
**search** tree, not for an arbitrary binary tree. The traversal avoids recursive
calls, but destroying a deeply skewed `unique_ptr` tree may still recurse.

## Practice

- [data_structures/trees/binary_tree_level_order.cc](../../data_structures/trees/binary_tree_level_order.cc)
- [data_structures/trees/lowest_common_ancestor.cc](../../data_structures/trees/lowest_common_ancestor.cc)
- [data_structures/trees/serialize_binary_tree.cc](../../data_structures/trees/serialize_binary_tree.cc)

## Interview checkpoint

**How do you traverse inorder without recursion?**

**Short answer:** Push the current node and keep moving left. When you reach null,
pop and visit a node, then move to its right child. Continue until both the
current node is null and the stack is empty.

**Does a binary tree automatically support fast lookup?**

**Short answer:** No: at most two children per node does not imply key order, so general
traversal/search is O(n). Use a balanced search tree for ordered lookup or an
array/vector for a complete heap-shaped layout; define ownership and exclude cycles.

## Acronyms

| Acronym | Meaning |
| --- | --- |
| BFS | Breadth-First Search — traversal one distance/level at a time. |
| DAG | Directed Acyclic Graph — a directed graph containing no directed cycles. |
| DFS | Depth-First Search — traversal exploring a branch before backtracking. |
