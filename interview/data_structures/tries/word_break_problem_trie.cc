/*
 * Goal: Use a dictionary trie to enumerate ways of splitting a string into valid words.
 * Example: With {"i", "like", "ice", "cream", "icecream"}, "ilikeicecream" allows "i like ice cream" and "i like icecream".
 *
 * Compile (GCC, from this directory): g++ -std=c++20 word_break_problem_trie.cc -o /tmp/word_break_problem_trie
 * Run: /tmp/word_break_problem_trie
 */
#include <iostream>
using namespace std;

const int ALPHABET_SIZE = 26;


//----------------------------------------
// Trie
//----------------------------------------

// trie node
struct TrieNode
{
    struct TrieNode *children[ALPHABET_SIZE];

    // isEndOfWord is true if the node represents
    // end of a word
    bool isEndOfWord;
};

// Returns new trie node (initialized to NULLs)
struct TrieNode *getNode(void)
{
    struct TrieNode *pNode =  new TrieNode;

    pNode->isEndOfWord = false;

    for (int i = 0; i < ALPHABET_SIZE; i++)
        pNode->children[i] = NULL;

    return pNode;
}

// If not present, inserts key into trie
// If the key is prefix of trie node, just
// marks leaf node
void insert(struct TrieNode *root, string key)
{
    struct TrieNode *pCrawl = root;

    for (int i = 0; i < key.length(); i++)
    {
        int index = key[i] - 'a';
        if (!pCrawl->children[index])
            pCrawl->children[index] = getNode();

        pCrawl = pCrawl->children[index];
    }

    // mark last node as leaf
    pCrawl->isEndOfWord = true;
}

// Returns true if key presents in trie, else false.
// Let m = key.length(); assumes key contains only lowercase a-z.
// Time: O(m) worst case, following one trie edge per character.
// Extra space: O(m) because key is passed by value and may be copied;
//              the traversal itself uses O(1) space (no recursion).
bool search(struct TrieNode *root, string key)
{
    struct TrieNode *pCrawl = root;

    for (int i = 0; i < key.length(); i++)
    {
        int index = key[i] - 'a';
        if (!pCrawl->children[index])
            return false;

        pCrawl = pCrawl->children[index];
    }

    return (pCrawl != NULL && pCrawl->isEndOfWord);
}

//----------------------------------------
// find
//----------------------------------------
// Returns true if str can be segmented into dictionary words.
// Let n = str.length(); assumes str contains only lowercase a-z.
// Time: O(2^n) worst case: no memoization, so suffixes are solved repeatedly.
//       For a suffix of length k, constructing/searching all prefixes costs
//       O(k^2), and recursion may try every shorter suffix. Thus
//       T(n) <= sum(T(j), j=0..n-1) + O(n^2), which gives O(2^n).
// Extra space: O(n^2), excluding the already-built trie. Recursion depth is
//              O(n), but each active call owns a string; their lengths can
//              sum to n + (n-1) + ... + 1 because substr() copies characters.
bool wordBreak(string str, TrieNode *root)
{
    int size = str.size();

    // Base case
    if (size == 0)  return true;

    // Try all prefixes of lengths from 1 to size
    for (int i=1; i<=size; i++)
    {
        // The parameter for search is str.substr(0, i)
        // str.substr(0, i) which is prefix (of input
        // string) of length 'i'. We first check whether
        // current prefix is in dictionary. Then we
        // recursively check for remaining string
        // str.substr(i, size-i) which is suffix of
        // length size-i
        if (search(root, str.substr(0, i)) &&
            wordBreak(str.substr(i, size-i), root))
            return true;
    }

    // If we have tried all prefixes and none
    // of them worked
    return false;
}

int main()
{
    string dictionary[] = {"mobile","samsung","sam",
                           "sung","ma\n","mango",
                           "icecream","and","go","i",
                           "like","ice","cream"};
    int n = sizeof(dictionary)/sizeof(dictionary[0]);
    struct TrieNode *root = getNode();

    // Construct trie
    for (int i = 0; i < n; i++)
        insert(root, dictionary[i]);

    wordBreak("ilikesamsung", root)? cout <<"Yes\n": cout << "No\n";
    wordBreak("iiiiiiii", root)? cout <<"Yes\n": cout << "No\n";
    wordBreak("", root)? cout <<"Yes\n": cout << "No\n";
    wordBreak("ilikelikeimangoiii", root)? cout <<"Yes\n": cout << "No\n";
    wordBreak("samsungandmango", root)? cout <<"Yes\n": cout << "No\n";
    wordBreak("samsungandmangok", root)? cout <<"Yes\n": cout << "No\n";
    return 0;
}
