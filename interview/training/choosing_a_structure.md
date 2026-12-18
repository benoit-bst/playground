# How to choose a C++ data structure

[Course index](README.md) · [Structure reference pages](README.md#structure-reference)

## 1. Start with the operations, not the container name

Before coding, ask:

1. What do I store: values, unique keys, key/value pairs, or relationships?

   **Short answer:** Start with a sequence for values, a set for membership, a map for
   associations and a graph/tree for relationships.

2. Which operations repeat: indexing, lookup, insertion, ordered traversal, or min/max?

   **Short answer:** Optimize the dominant operations: vector for indexing, hashing for
   exact lookup, an ordered tree for bounds, and a heap for repeated extremes.

3. Where do updates occur: the ends, arbitrary positions, or known nodes?

   **Short answer:** Use vector for append, deque for both ends, and consider list only
   when edits already know their node positions.

4. Do order, duplicates, stable references, or bounded memory matter?

   **Short answer:** Treat these as API requirements: choose ordered/duplicate-preserving
   families, stable-node containers or fixed-capacity storage as needed.

5. Who owns the data? Can the function borrow it safely?

   **Short answer:** Keep an owning container when storage must survive independently;
   borrow with span/string_view only while the owner and storage remain valid.

6. What are the input size and required worst-case guarantees?

   **Short answer:** Estimate memory and operation counts at the maximum input size, then
   reject algorithms or expected-only bounds that violate the requirement.


**Default:** start with `vector` for an owning sequence. Change it when a required
operation or guarantee gives a concrete reason. Contiguous memory often beats
pointer-heavy structures despite similar big-O bounds.

## 2. Quick decision table

| Requirement | First choice | Why / caveat |
| --- | --- | --- |
| Fixed compile-time number of values | [array](structures/array.md) | Inline, contiguous, no resizing |
| Runtime-sized sequence and indexing | [vector](structures/vector.md) | Contiguous; amortized constant-time append |
| Push/pop at both ends and indexing | [deque](structures/deque.md) | Constant-time ends; not contiguous |
| Stable nodes and known-position relinking | [list](structures/list.md) | Constant-time splice; finding nodes is still linear |
| Minimal forward-only node chain | [forward_list](structures/forward_list.md) | One link per node; predecessor needed to erase |
| Last-in, first-out | [stack](structures/stack.md) | Undo, DFS, nesting |
| First-in, first-out | [queue](structures/queue.md) | BFS and arrival order |
| Bounded FIFO memory | [circular queue](structures/circular_queue.md) | Explicit full/empty policy |
| Repeated minimum/maximum extraction | [heap / priority_queue](structures/priority_queue.md) | Constant-time top, logarithmic extraction |
| Unique membership, no sorted order | [unordered_set](structures/unordered_set.md) | Expected constant-time lookup; worst linear |
| Key/value lookup, no sorted order | [unordered_map](structures/unordered_map.md) | Frequency/index tables; expected constant time |
| Sorted unique keys | [set](structures/set.md) | Logarithmic lookup and predecessor/successor |
| Sorted key/value pairs | [map](structures/map.md) | Ordered iteration and key-range queries |
| Keep duplicate keys | [multiset](structures/multiset.md), [multimap](structures/multimap.md) | One stored occurrence per record |
| Unordered duplicate keys | [unordered_multiset](structures/unordered_multiset.md), [unordered_multimap](structures/unordered_multimap.md) | Often replace with key-to-count/vector instead |
| Mutable owned text | [string](structures/string.md) | Owns bytes; not a Unicode character abstraction |
| Borrow read-only text | [string_view](structures/string_view.md) | No copy; owner must outlive the view |
| Borrow contiguous elements | [span](structures/span.md) | Pointer + size; no ownership, C++20 |
| Fixed-size compact flags | [bitset](structures/bitset.md) | Word-parallel operations; compile-time size |
| String-prefix lookup | [trie](structures/trie.md) | Work follows prefix length |
| General hierarchy | [binary tree](structures/binary_tree.md) | No automatic search ordering |
| Ordered tree search | [BST](structures/binary_search_tree.md) | Logarithmic only when balanced |
| Arbitrary relationships | [graph](structures/graph.md) | Adjacency list for sparse graphs; matrix for dense edge tests |
| Incremental undirected connectivity | [Union-Find](structures/disjoint_set.md) | Near-constant amortized merges/finds |
| Point additions and dynamic sums | [Fenwick tree](structures/fenwick_tree.md) | Compact logarithmic updates and queries |
| General dynamic interval summaries | [segment tree](structures/segment_tree.md) | Associative merge; range updates need extra design |
| Minimum of a LIFO stack | [min stack](structures/min_stack.md) | Save minimum metadata at each level |
| Random selection with dynamic membership | [randomized set](structures/randomized_set.md) | Vector + value-to-index hash map |
| Historical value at a timestamp | [time map](structures/time_map.md) | Per-key sorted histories |
| Bounded cache, evict oldest access | [LRU](structures/lru_cache.md) | Hash map + doubly linked list |
| Bounded cache, evict lowest frequency | [LFU](structures/lfu_cache.md) | Frequency buckets; specify tie-break/aging |
| Implement hashing yourself | [hash table](structures/hash_table.md) | Learn collisions, load factor and rehashing |

## 3. Five useful comparisons

### vector vs list

- `vector`: fast indexing, compact storage, efficient scans; middle erase shifts values.
- `list`: stable node identity and O(1) removal **given the iterator**; finding it is O(n).
- Do not choose list merely because the problem says “many insertions.” Ask where
  the positions come from and measure allocation/cache costs when relevant.

### unordered_map vs map

- `unordered_map`: expected O(1) exact lookup, no sorted iteration; bad hashing can be O(n).
- `map`: O(log n) ordered lookup and predecessor/successor queries.
- For dense keys 0..N-1, a vector/array can be simpler and faster than either.
- For immutable keys, a sorted vector plus binary search is compact: O(log n)
  search, O(n) insertion. Sort once, then query many times.

### heap vs sorted collection

- A heap exposes the next extreme cheaply, not arbitrary order or rank.
- A tree supports ordered lookup and arbitrary key erase.
- To sort everything once, use `sort`; do not maintain a more complex online structure.
- Top-k often needs only a size-k heap: O(n log(k + 1)) rather than sorting all n.

### static prefix sums vs Fenwick vs segment tree

- Static data: O(n) prefix-sum construction, O(1) sum queries, O(n) point updates.
- Fenwick: O(log n) point additions and sum queries, O(n) space.
- Segment tree: O(log n) point updates/interval queries for associative summaries,
  including min/max where subtracting prefixes does not work.
- Lazy range updates are an extension, not a feature every segment tree already has.

### owning container vs view

- `vector` / `string` / `array` own elements.
- `span` / `string_view` borrow elements and never prolong their lifetime.
- Passing a view avoids copying. Returning a view into a local owner is a bug.
- Reallocation can dangle views even while the owner object itself remains alive.

## 4. Mini interview examples

| Prompt | Reasoning |
| --- | --- |
| “Have I seen this number before?” | Hash set; use a Boolean array if the integer domain is small and dense. |
| “Give me the smallest timestamp not earlier than t.” | Ordered set/map and its member lower_bound(). |
| “Maximum in each sliding window?” | Monotonic deque: each index enters and leaves at most once, O(n) total. |
| “Undo actions and report the current minimum?” | Min stack; a heap cannot remove in undo order by itself. |
| “Repeatedly take the cheapest pending task.” | Min-heap, with a tie-break field if deterministic ordering is required. |
| “Did this edge connect two already-connected components?” | Union-Find for an undirected, insertion-only graph. |
| “Look up configuration as of yesterday.” | Time map; ordered per-key map if writes can arrive out of order. |
| “Limit a cache to 100 entries with recent-access preference.” | Hash map plus list; not a deque indexed by saved iterators. |

## 5. Explain the cost honestly

- **Worst-case:** the bound for any valid input/operation under the stated model.
- **Amortized:** average over a sequence, even if a single operation is expensive;
  vector append is amortized O(1), but one reallocation is O(n).
- **Expected:** depends on randomness/distribution assumptions; hash lookup is
  expected O(1), not guaranteed O(1).
- Account for payload work: hashing a length-L string is not a constant-time scalar
  operation. Comparators, allocations, output copying and destructors can matter.
- Account for memory: list/tree nodes add pointers and allocation overhead; a matrix
  is O(V²) even if very few edges exist.

## 6. Before submitting

- [ ] Empty/singleton inputs and duplicate behavior are defined.
- [ ] Ownership, lifetime and iterator/reference invalidation are understood.
- [ ] Every claimed constant-time erase already knows the element's position.
- [ ] Ranges consistently use an explicit convention, preferably [begin, end).
- [ ] Missing values are not confused with legitimate -1/0/empty-string values.
- [ ] Required ordering and worst-case/expected guarantees match the chosen structure.
- [ ] Integer overflow and memory limits have been considered.
- [ ] Concurrent access is not assumed safe merely because operations are individually simple.

## Acronyms

| Acronym | Meaning |
| --- | --- |
| API | Application Programming Interface — the contract exposed to callers. |
| BFS | Breadth-First Search — traversal one distance/level at a time. |
| BST | Binary Search Tree — a key-ordered binary tree. |
| DFS | Depth-First Search — traversal exploring a branch before backtracking. |
| FIFO | First In, First Out — process the oldest queued entry first. |
| LFU | Least Frequently Used — eviction policy preferring the lowest access count. |
| LIFO | Last In, First Out — process the newest stacked entry first. |
| LRU | Least Recently Used — evicts the entry unused for the longest time. |
