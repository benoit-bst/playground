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
| DFS recursion stack | O(h), worst O(n) |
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

struct Node {
    int value;
    std::unique_ptr<Node> left, right;
    explicit Node(int v) : value(v) {}
};

int main() {
    auto root = std::make_unique<Node>(10);
    root->left = std::make_unique<Node>(5);
    root->right = std::make_unique<Node>(20);
    assert(root->left->value == 5);
}

```

## Practice

- [data_structures/trees/binary_tree_level_order.cc](../../data_structures/trees/binary_tree_level_order.cc)
- [data_structures/trees/lowest_common_ancestor.cc](../../data_structures/trees/lowest_common_ancestor.cc)
- [data_structures/trees/serialize_binary_tree.cc](../../data_structures/trees/serialize_binary_tree.cc)

## Interview checkpoint

Explain the invariant, justify the bounds above, and name an input where your
alternative structure would be a better choice. Check empty data, duplicates,
and ownership/lifetime assumptions before implementing.
