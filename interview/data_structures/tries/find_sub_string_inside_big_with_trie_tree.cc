/*
 * Goal: Build a suffix trie of lowercase text to find all starting positions of small patterns.
 * Example: Text "icanfrommissipican", pattern "can" gives zero-based positions 1 and 15.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 find_sub_string_inside_big_with_trie_tree.cc -o /tmp/find_sub_string_inside_big_with_trie_tree
 * Run: /tmp/find_sub_string_inside_big_with_trie_tree
 */
#include <bits/stdc++.h>

using namespace std;

/*

Topic:

As discussed in the previous post, we discussed that there are two ways efficiently solve the above problem.

1) Preprocess Pattern: KMP Algorithm, Rabin Karp Algorithm, Finite Automata, Boyer Moore Algorithm.
2) Preprocess Text: Suffix Tree

The best possible time complexity achieved by first (preprocssing pattern) is O(n)
and by second (preprocessing text) is O(m) where m and n are lengths of pattern and text respectively.
*/


/*
 * **************************************
 * Trie Tree
 * **************************************
 */

const int alphabet_size = 26;

class TrieNode
{
public:
    TrieNode();
    ~TrieNode();

    vector<TrieNode*> nodes;
    vector<int> indexes;
};

TrieNode::TrieNode()
{
    nodes.resize(alphabet_size);
    for (int i = 0; i < alphabet_size; i++) {
        nodes[i] = nullptr;
    }
}

TrieNode::~TrieNode()
{

}

void insert(TrieNode& root, string key, int index);

// time: O(N^2)
// space: O(N^2)
void load(TrieNode& root, string& str)
{
    // insert into trie tree
    for (int i = 0; i < str.length(); i++) {
        insert(root, str.substr(i), i);
        cout << "key " << str.substr(i) << endl;
    }
}

// time: O(N)
// space: O(N)
void insert(TrieNode& root, string key, int idx)
{
    struct TrieNode *pCrawl = &root;

    for (int i = 0; i < key.length(); i++)
    {
        int index = key[i] - 'a';
        if (!pCrawl->nodes[index]) {
            TrieNode *pNode =  new TrieNode;
            pCrawl->nodes[index] = pNode;
        }

        pCrawl = pCrawl->nodes[index];
        pCrawl->indexes.push_back(idx);
    }
}

// time: O(m) with m the pattern length
vector<int> search(TrieNode& root, string& key)
{
    TrieNode *pCrawl = &root;

    for (int i = 0; i < key.length(); i++)
    {
        int index = key[i] - 'a';
        if (!pCrawl->nodes[index])
            return vector<int>();

        pCrawl = pCrawl->nodes[index];
    }

    return pCrawl->indexes;
}


/*
 * **************************************
 * Search
 * **************************************
 */

// time: O(NB_Smalls*N)
// O(NB_smalls)
unordered_map<string, vector<int>> find_substring_inside_big(TrieNode& trie_node, string str, vector<string>& smalls)
{
    unordered_map<string, vector<int>> hash_positions;
    for (auto _val : smalls) {
        auto idx = search(trie_node, _val);
        if (!idx.empty()) {
            cout << "Match: " << _val << endl;
            hash_positions[_val] = idx;
        }
    }
    return hash_positions;
}

int main() {

    string str = "icanfrommissipican";
    vector<string> smalls = {"can", "omm", "ipi", "rabbit", "anfr", "i"};

    TrieNode root;

    load(root, str);
    /*
        key icanfrommissipican
        key canfrommissipican
        key anfrommissipican
        key nfrommissipican
        key frommissipican
        key rommissipican
        key ommissipican
        key mmissipican
        key missipican
        key issipican
        key ssipican
        key sipican
        key ipican
        key pican
        key ican
        key can
        key an
        key n

        Tree after load(root, str):
        Each node has 26 child slots: a=0, b=1, ..., z=25.
        Only occupied slots are shown; all others contain nullptr.

                                              ROOT
                                                |
                  +------+------+------+------+------+------+------+------+------+
        slot:    [0]    [2]    [5]    [8]   [12]   [13]   [14]   [15]   [17]   [18]
                  |      |      |      |      |      |      |      |      |      |
                  a      c      f      i      m      n      o      p      r      s
                  |      |      |      |      |      |      |      |      |      |
                 ...    ...    ...    ...    ...    ...    ...    ...    ...    ...

        Zoom on the i branch (brackets on edges are the parent's child slot):

                                      i
                               indexes=[0,9,12,14]
                                      |
                          +-----------+-----------+
                         [2]         [15]        [18]
                          |           |           |
                          c           p           s
                   indexes=[0,14]      |           |
                         [0]         [8]         [18]
                          |           |           |
                          a           i           s
                         [13]        [2]         [8]
                          |           |           |
                          n           c           i
                   indexes=[0,14]     [0]         [15]
                         [5]          |           |
                          |           a           p
                          f          [13]        [8]
                    indexes=[0]       |           |
                          |           n           i
                         ...     indexes=[12]    [2]
                                                  |
                                                  c
                                                 [0]
                                                  |
                                                  a
                                                 [13]
                                                  |
                                                  n
                                             indexes=[9]

        root.nodes[8]->nodes[2]->nodes[0]->nodes[13] follows i -> c -> a -> n.
        That node stores indexes=[0,14], the starting positions of "ican".
        The other indexes vectors are omitted for clarity, not empty.
        "..." means descendants are omitted, not an empty slot.
    */

    auto hash_positions = find_substring_inside_big(root, str, smalls);

    for (const auto& val : hash_positions) {
        cout << val.first << " - ";
        for(auto idx: val.second) {
            cout << idx << " ";
        }
        cout << endl;
    } // anfr - 2 , i - 0 9 12 14 , ipi - 12 , omm - 6 , can - 1 15

    return 0;
}
