/*
Goal: Insert and search integers in an AVL tree: a self-balancing BST.
Example: insert 10, 20, 30, 40, 50, 25 -> root 30, height 3;
         inorder traversal -> 10 20 25 30 40 50.

Insertion walkthrough for main() (balance = left height - right height):

  1. Insert 10.      2. Insert 20.      3. Insert 30: RR at 10.

       10                10                 10                 20
                           \                  \               /  \
                            20                 20    ->      10  30
                                                 \
                                                  30
                                      balance(10)=-2; rotateLeft(10).

  4. Insert 40: still balanced.     5. Insert 50: RR at 30.

          20                              20                 20
         /  \                            /  \               /  \
        10  30                          10  30      ->     10  40
              \                               \               /  \
               40                              40            30  50
                                                 \
                                                  50
                                      balance(30)=-2; rotateLeft(30).

  6. Insert 25: RL at 20 (right child 40 is left-heavy).
     First rotateRight(40), then rotateLeft(20):

          20                    20                       30
         /  \                  /  \                     /  \
        10  40                10  30                   20  40
           /  \        ->        /  \         ->      /  \   \
          30  50                 25  40               10  25  50
         /                            \
        25                             50

     Final height: 3. Inorder remains sorted after every rotation.

The other two cases are mirror images (these triples are separate examples):
  LL: insert 30,20,10       LR: insert 30,10,20
       30                        30              30              20
      /                         /               /               /  \
     20      ->  20            10      ->      20      ->      10  30
    /           /  \             \            /
   10          10  30             20         10
   rotateRight(30)               rotateLeft(10), then rotateRight(30)

Invariant: All left values < node < all right values. At every node,
           balance = height(left) - height(right) must be -1, 0, or 1.
           Empty height is 0; a leaf has height 1.
Approach: Insert as in a BST, update heights on the way back up, then rotate.
          LL -> right rotation; RR -> left rotation;
          LR -> left then right; RL -> right then left.
Contract: Duplicate values are ignored (set semantics). unique_ptr owns nodes
          and frees them automatically. This example covers insertion, search,
          and traversal, not deletion.
Complexity: Insertion/search O(log n); insertion uses O(log n) stack space.
            Each rotation O(1); inorder O(n) time and O(log n) stack space.
            Total node storage O(n); traversal output O(n).
Compile: g++ -std=c++20 avl_tree.cc -o /tmp/avl_tree
Run: /tmp/avl_tree
*/
#include <bits/stdc++.h>
using namespace std;

struct AVLNode {
    int value;
    int height = 1;
    unique_ptr<AVLNode> left;
    unique_ptr<AVLNode> right;

    explicit AVLNode(int value) : value(value) {}
};

int height(const AVLNode* node) {
    return node == nullptr ? 0 : node->height;
}

int balanceFactor(const AVLNode* node) {
    if (node == nullptr) return 0;
    return height(node->left.get()) - height(node->right.get());
}

void updateHeight(AVLNode* node) {
    node->height = 1 + max(height(node->left.get()), height(node->right.get()));
}

// Promote the left child; its right subtree becomes the old root's left subtree.
void rotateRight(unique_ptr<AVLNode>& root) {
    auto promoted = move(root->left);
    root->left = move(promoted->right);
    updateHeight(root.get());
    promoted->right = move(root);
    updateHeight(promoted.get());
    root = move(promoted);
}

// Mirror of rotateRight: promote the right child.
void rotateLeft(unique_ptr<AVLNode>& root) {
    auto promoted = move(root->right);
    root->right = move(promoted->left);
    updateHeight(root.get());
    promoted->left = move(root);
    updateHeight(promoted.get());
    root = move(promoted);
}

void insert(unique_ptr<AVLNode>& root, int value) {
    if (root == nullptr) {
        root = make_unique<AVLNode>(value);
        return;
    }

    if (value < root->value) insert(root->left, value);
    else if (value > root->value) insert(root->right, value);
    else return; // Already present.

    updateHeight(root.get());
    const int balance = balanceFactor(root.get());
    if (balance > 1) { // Left-heavy: LL or LR.
        if (balanceFactor(root->left.get()) < 0) rotateLeft(root->left);
        rotateRight(root);
    } else if (balance < -1) { // Right-heavy: RR or RL.
        if (balanceFactor(root->right.get()) > 0) rotateRight(root->right);
        rotateLeft(root);
    }
}

bool contains(const AVLNode* node, int value) {
    if (node == nullptr) return false;
    if (value == node->value) return true;
    if (value < node->value) return contains(node->left.get(), value);
    return contains(node->right.get(), value);
}

void inorder(const AVLNode* node, vector<int>& result) {
    if (node == nullptr) return;
    inorder(node->left.get(), result);
    result.push_back(node->value);
    inorder(node->right.get(), result);
}

int main() {
    unique_ptr<AVLNode> root;
    for (int value : {10, 20, 30, 40, 50, 25}) insert(root, value);

    vector<int> sorted;
    inorder(root.get(), sorted);
    assert((sorted == vector<int>{10, 20, 25, 30, 40, 50}));
    assert(root->value == 30 && height(root.get()) == 3);

    cout << "Inorder: ";
    for (int value : sorted) cout << value << ' ';
    cout << "\nRoot: " << root->value
         << "\nHeight: " << height(root.get())
         << "\nContains 25: " << boolalpha << contains(root.get(), 25) << '\n';
    return 0;
}
