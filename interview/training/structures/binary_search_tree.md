# Binary search tree and balanced trees

An ordered binary tree: left-subtree keys precede the node, and right-subtree keys follow it under a defined duplicate policy.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Dynamic predecessor/successor searches and sorted iteration.
- Interview questions about validating BST order or deleting nodes.

**Choose something else:** A hash table is usually simpler for exact lookup without ordered queries. Do not write an AVL tree just to solve Two Sum.

## Representation and guarantees

Lookup follows one child at each comparison. Work depends on height h, not simply node count. AVL/red-black trees maintain logarithmic height through rotations and bookkeeping; a plain BST does not.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| Find / insert / erase in a plain BST | O(h), worst O(n) |
| Find / insert / erase in a balanced BST | O(log(n + 1)) |
| Inorder traversal | O(n) |
| Storage | O(n); recursive algorithms also use O(h) stack |

## Specifications and pitfalls

- Sorted insertion into a plain BST can create a chain. 'BST lookup is O(log n)' needs a balance assumption.
- Choose a duplicate policy explicitly: reject, store a count, or consistently order equal keys.
- Deleting a node with two children needs a successor/predecessor strategy and correct ownership/link updates.
- std::set and std::map expose ordered-container guarantees without requiring you to implement rotations. They do not expose rank/kth-element operations.

## Example

Standalone C++20 example:

```cpp
#include <cassert>

struct Node { int key; const Node* left; const Node* right; };
const Node* find(const Node* node, int key) {
    while (node && node->key != key)
        node = key < node->key ? node->left : node->right;
    return node;
}

int main() {
    const Node left{3, nullptr, nullptr};
    const Node right{9, nullptr, nullptr};
    const Node root{5, &left, &right};
    assert(find(&root, 9) == &right);
    assert(find(&root, 7) == nullptr);
}

```

## Practice

- [data_structures/trees/BST.cpp](../../data_structures/trees/BST.cpp)

## Interview checkpoint

**Why does BST lookup sometimes become O(n)?**

**Short answer:** Lookup follows the key-order invariant along height h, giving O(h)
cost; sorted insertion can turn an unbalanced tree into a chain. Use a balanced tree
such as std::map for O(log n) guarantees and define how duplicate keys are handled.

## Acronyms

| Acronym | Meaning |
| --- | --- |
| AVL | Adelson-Velsky and Landis — a height-balanced binary-search-tree family. |
| BST | Binary Search Tree — a key-ordered binary tree. |
