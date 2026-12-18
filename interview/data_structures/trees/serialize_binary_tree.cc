/*
Goal: Encode a binary tree as text and reconstruct exactly its shape and values.
Example: root 1, left child 2, right child 3 -> "1 2 # # 3 # #".
Difficulty: Hard. Time: O(n) for canonical encodings. Extra space: O(n)
            for stream buffers, plus O(h) recursion stack (h is tree height).
            Deserialization time is O(L) for L input bytes, including whitespace.
Contract: Preorder, whitespace-separated int tokens; # marks null. Empty tree
          encodes as "#". Deserialize accepts surrounding/repeated whitespace,
          rejects missing/extra tokens, bad integers and out-of-int-range values.
          Input is an acyclic tree; recursion depth must fit the process stack.
          Reconstructed nodes are owned by unique_ptr (including on failure).
Approach: Null markers preserve structure; consume one subtree per recursive call.
Compile (from this directory): g++ -std=c++20 serialize_binary_tree.cc -o /tmp/serialize_binary_tree
Run: /tmp/serialize_binary_tree
*/
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int value;
    unique_ptr<TreeNode> left;
    unique_ptr<TreeNode> right;
    explicit TreeNode(int number) : value(number) {}
};

string serialize_tree(const TreeNode* root) {
    ostringstream output;
    const auto visit = [&](const auto& self, const TreeNode* node) -> void {
        if (node == nullptr) {
            output << "# ";
            return;
        }
        output << node->value << ' ';
        self(self, node->left.get());
        self(self, node->right.get());
    };
    visit(visit, root);
    string result = output.str();
    result.pop_back(); // Even an empty tree emits one null token.
    return result;
}

unique_ptr<TreeNode> deserialize_tree(string_view encoding) {
    istringstream input{string(encoding)};
    const auto parse = [&](const auto& self) -> unique_ptr<TreeNode> {
        string token;
        if (!(input >> token)) throw invalid_argument("missing tree token");
        if (token == "#") return nullptr;
        int value = 0;
        const auto [end, error] = from_chars(token.data(), token.data() + token.size(), value);
        if (error != errc{} || end != token.data() + token.size()) {
            throw invalid_argument("invalid tree integer");
        }
        auto node = make_unique<TreeNode>(value);
        node->left = self(self);
        node->right = self(self);
        return node;
    };
    auto root = parse(parse);
    string extra;
    if (input >> extra) throw invalid_argument("extra tree token");
    return root;
}

int main() {
    auto root = deserialize_tree("1 2 # # 3 # #");
    cout << serialize_tree(root.get()) << '\n';
    return 0;
}
