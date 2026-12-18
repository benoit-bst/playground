# Prefix tree — trie

Index strings by prefixes instead of hashing or comparing whole keys.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Autocomplete, dictionary prefix queries and word-break pruning.
- Many pattern lookups sharing prefixes.

**Choose something else:** Use unordered_set<string> for exact membership only when prefix queries are unnecessary; a dense trie can consume substantial memory.

## Representation and guarantees

Each edge consumes a character. A terminal marker distinguishes a complete word from a prefix. With a fixed alphabet of A characters, each node can hold an array of A child slots; sparse maps trade space for per-edge lookup cost.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| Insert / exact lookup / prefix lookup, fixed bounded alphabet | O(L) for L characters |
| Enumerate completions | O(prefix length + visited subtree + output size) |
| Storage with dense child arrays | O(A × number of nodes) |
| Number of nodes | At most 1 + total inserted characters |

## Specifications and pitfalls

- Prefix existence does not imply a stored complete word. 'car' may only be the prefix of 'cart'.
- Validate character-domain assumptions before indexing by ch - 'a'. The example accepts only lowercase ASCII.
- Deletion may clear a terminal marker and prune unshared nodes, but must preserve prefixes used by other words.
- The legacy trie exercise does not implement erase and does not free allocated child nodes; its header overstates deletion support. This course example uses owning child pointers.

## Example

Standalone C++20 example:

```cpp
#include <array>
#include <memory>
#include <string_view>
#include <cassert>

struct TrieNode {
    std::array<std::unique_ptr<TrieNode>, 26> children{};
    bool terminal = false;
};

int main() {
    TrieNode root;
    auto* node = &root;
    for (const char ch : std::string_view{"cart"}) {
        auto& child = node->children[static_cast<std::size_t>(ch - 'a')];
        if (!child) child = std::make_unique<TrieNode>();
        node = child.get();
    }
    node->terminal = true;
    const auto* prefix = root.children['c' - 'a']->children['a' - 'a'].get();
    assert(prefix && !prefix->terminal);
}

```

## Practice

- [data_structures/tries/trie_tree.cpp](../../data_structures/tries/trie_tree.cpp)
- [data_structures/tries/word_break_problem_trie.cc](../../data_structures/tries/word_break_problem_trie.cc)

## Interview checkpoint

**Why use a trie rather than a hash table of strings?**

**Short answer:** A trie shares key prefixes and follows one transition per character,
giving O(L) lookup with constant-time child access. It supports prefix queries but can
use substantial node memory; choose a hash table for exact-key lookup without prefix
needs.

## Acronyms

| Acronym | Meaning |
| --- | --- |
| ASCII | American Standard Code for Information Interchange — a seven-bit character encoding. |
