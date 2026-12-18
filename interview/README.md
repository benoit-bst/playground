# Interview exercises

Each C++ file is a standalone program with its own `main()`; compile examples
individually rather than linking the whole directory together.

## Training course

Start with the **[interview training curriculum](training/README.md)**: 34 C++
structure references, a [selection guide](training/choosing_a_structure.md), an
[SRE question bank](training/sre_interview_questions.md), and 12 systems courses
covering Linux, Kubernetes, networking/BGP/RDMA, distributed systems,
observability, NUMA, GPUs, system design and large-scale LLM inference.

## Browse by topic

See the **[complete exercise index](INDEX.md)** for links to every exercise and
its goal. Folders use descriptive `snake_case` names and group exercises by
what they teach, not by their original challenge collection.

| Folder | Topics |
| --- | --- |
| [fundamentals/](fundamentals/) | Integer/string basics, loops, swapping |
| [arrays/](arrays/) | Rotations, subarrays, pair sums, partitioning, sliding windows; `zigzag/` rearrangement |
| [strings/](strings/) | Character counts, anagrams, validation, transformations; `palindromes/` and `pattern_matching/` |
| [matrices/](matrices/) | Matrix indexing, repeated rows, flood fill, island counting |
| [searching/](searching/) | Binary/interpolation search, lower bounds, leaderboard ranking |
| [sorting/](sorting/) | Bubble, counting, heap, insertion sort, custom comparators |
| [dynamic_programming/](dynamic_programming/) | Coin change, knapsack, partitioning, subsequences, word break |
| [greedy/](greedy/) | Scheduling, intervals, platforms, jumps, pairings |
| [backtracking/](backtracking/) | Maze, queens, Sudoku, permutations, combinations, recursive enumeration |
| [data_structures/](data_structures/) | `linked_lists/`, `stacks/`, `queues/`, `heaps/`, `hash_tables/`, `caches/`, `graphs/`, `trees/`, `tries/` |
| [math/](math/) | Digit counting, primes, large factorials, numeric palindromes |
| [simulation/](simulation/) | Small rule-based problems: grades, growth cycles, workbook pages, fruit landings |
| [date_time/](date_time/) | Time conversion and time in words |
| [design_patterns/](design_patterns/) | Factory, Prototype, Singleton |
| [python/](python/) | `web_crawler/` and `network_scanner/` practical exercises |
| [training/](training/) | English courses and per-structure reference pages (not exercises) |
| [tests/](tests/) | C++ compilation and regression checks (not exercises) |

### Where should an exercise go?

- Prefer the main technique for algorithm exercises: LCS and LIS belong in
  `dynamic_programming/`, even though their inputs are strings or arrays.
- Prefer the structure when its implementation or operations are the subject:
  median-of-stream goes in `data_structures/heaps/`; balanced parentheses and
  next-greater-element go in `data_structures/stacks/`.
- Use `simulation/` for implementing problem-specific rules, not as a catch-all
  for searching, math, or greedy exercises.
- Keep each exercise in one place. Filenames are preserved, so compile commands
  in source headers still work from their new directories.

The former `nitpicking_games/`, `count/`, `frequency/`, `histo/`, `equalize/`,
`lower_bound/`, and `recursion/` collections have been distributed by topic.
`dp/` is now `dynamic_programming/`, `patternDesign/` is `design_patterns/`, and
singular `array/`, `string/`, `search/`, `sort/` names are now descriptive plurals
or action names. Data-structure folders are grouped under `data_structures/`.

## Additions from the 20 essentials

These nine standalone C++20 exercises fill gaps or provide the precise variant
from the essentials list. Each includes a solution, example, complexity,
input contract, and compile/run commands.

| Exercise | Source | Technique / target time |
| --- | --- | --- |
| Reverse a String | [reverse_string.cc](strings/reverse_string.cc) | Two pointers, O(n) |
| Valid Parentheses | [valid_parentheses.cc](data_structures/stacks/valid_parentheses.cc) | Stack, O(n) |
| Merge Two Sorted Arrays | [merge_two_sorted_arrays.cc](arrays/merge_two_sorted_arrays.cc) | Two pointers, O(n + m) |
| Product of Array Except Self | [product_except_self.cc](arrays/product_except_self.cc) | Prefix/suffix, O(n) |
| Number of Islands | [number_of_islands.cc](matrices/number_of_islands.cc) | Iterative DFS, O(rows * columns) |
| Top K Frequent Elements | [top_k_frequent_elements.cc](data_structures/heaps/top_k_frequent_elements.cc) | Frequency map + size-k heap, expected O(n log k) |
| Kth Largest Element | [kth_largest_element.cc](data_structures/heaps/kth_largest_element.cc) | Size-k min-heap, O(n log k) |
| Coin Change (minimum coins) | [minimum_coin_change.cc](dynamic_programming/minimum_coin_change.cc) | DP, O(amount * coin_count) |
| Merge K Sorted Lists | [merge_k_sorted_lists.cc](data_structures/linked_lists/merge_k_sorted_lists.cc) | Priority queue, O(N log k) |

Heap bounds above assume k >= 2; source headers give precise bounds including
empty inputs and k = 1. The linked-list merge reuses existing nodes.
The new bracket exercise checks mixed nesting (so `([)]` is invalid). The new
coin-change exercise minimizes the number of coins; the original counts ways.
Existing exercise implementations are preserved, apart from the explicitly
repaired [LRU exercise](data_structures/caches/lru.cc), which now uses a stable
linked list and hash index. Unfinished local binary-search work is not published.

## Additional interview classics

Thirteen more standalone C++20 exercises broaden the collection. Each starts
with an explanation, example, difficulty, complexity, contract, and compile/run
commands, and has regression coverage in `tests/classic_cases.py`.

| Exercise | Source | Main technique |
| --- | --- | --- |
| 3Sum | [three_sum.cc](arrays/three_sum.cc) | Sorting + two pointers |
| Container With Most Water | [container_with_most_water.cc](arrays/container_with_most_water.cc) | Two pointers; distinct from trapping rain water |
| Subarray Sum Equals K | [subarray_sum_equals_k.cc](arrays/subarray_sum_equals_k.cc) | Prefix sums + frequency map |
| Sliding Window Maximum | [sliding_window_maximum.cc](data_structures/queues/sliding_window_maximum.cc) | Monotonic deque |
| Minimum Window Substring | [minimum_window_substring.cc](strings/minimum_window_substring.cc) | Sliding window + character counts |
| Binary Tree Level Order Traversal | [binary_tree_level_order.cc](data_structures/trees/binary_tree_level_order.cc) | BFS + queue |
| Lowest Common Ancestor | [lowest_common_ancestor.cc](data_structures/trees/lowest_common_ancestor.cc) | General binary tree; node identity |
| Serialize and Deserialize a Binary Tree | [serialize_binary_tree.cc](data_structures/trees/serialize_binary_tree.cc) | Preorder + null markers; owned reconstruction |
| Course Schedule | [course_schedule.cc](data_structures/graphs/course_schedule.cc) | Topological sorting / cycle detection |
| Dijkstra Shortest Path | [dijkstra_shortest_path.cc](data_structures/graphs/dijkstra_shortest_path.cc) | Nonnegative weighted graph + lazy min-heap |
| Redundant Connection | [redundant_connection.cc](data_structures/graphs/redundant_connection.cc) | Union-Find |
| House Robber | [house_robber.cc](dynamic_programming/house_robber.cc) | Constant-space DP, linear row of houses |
| Edit Distance | [edit_distance.cc](dynamic_programming/edit_distance.cc) | Prefix DP with rolling rows |

Suggested starting five: **3Sum**, **Subarray Sum Equals K**, **Binary Tree Level
Order Traversal**, **Course Schedule**, then **Edit Distance**.

## Implementing containers

Nine detailed implementations explain their API, invariants, costs, edge cases
and standard-library alternatives at the top of the source.

| Container | Source | Main invariant |
| --- | --- | --- |
| Hash map | [hash_map.cc](data_structures/hash_tables/hash_map.cc) | Separate chains, unique keys, load-factor growth |
| Minimum stack | [min_stack.cc](data_structures/stacks/min_stack.cc) | Save the running minimum with every value |
| Circular queue | [circular_queue.cc](data_structures/queues/circular_queue.cc) | Head plus live count, fixed capacity |
| Binary min-heap | [binary_min_heap.cc](data_structures/heaps/binary_min_heap.cc) | Parent no greater than either child |
| Randomized set | [randomized_set.cc](data_structures/hash_tables/randomized_set.cc) | Dense vector plus value-to-index map |
| Time-based store | [time_based_key_value_store.cc](data_structures/hash_tables/time_based_key_value_store.cc) | Sorted per-key histories, predecessor search |
| Fenwick tree | [fenwick_tree.cc](data_structures/trees/fenwick_tree.cc) | One-based partial sums, point addition |
| Segment tree | [segment_tree.cc](data_structures/trees/segment_tree.cc) | Iterative range sums, point assignment |
| Repaired LRU | [lru.cc](data_structures/caches/lru.cc) | Stable list iterators and exact recency order |

The first eight are new sources. LRU retains its key-only demo API and adds
key/value operations. Empty/missing results use optional, invalid capacities
are rejected, and half-open range contracts are explicit. See
`tests/container_cases.py` for deterministic STL-oracle tests.

## Using an exercise

Every exercise source starts with its **goal**, a concrete **example**, and
**compile/run instructions**. Commands assume the working directory is the
source file's directory. C++ commands use GCC and C++20 (the older counting
examples also support C++11); on macOS, use `g++-15` or your installed GCC binary
if `g++` resolves to Apple Clang. Output binaries go to `/tmp/` in newly added
commands to avoid cluttering the exercise folders.

Examples illustrate the problem's expected result, not necessarily the complete
output of the hard-coded `main()`. Some programs print debugging information or
compare incomplete algorithm variants. This documentation pass does not fix
those algorithms. Python headers include syntax-check and run commands instead
of a native compilation step; the network examples describe their side effects.
Tests and the index use the reorganized paths. Apart from the explicitly repaired
LRU, pre-existing implementations are preserved by the additions/documentation
passes. The additions above have their own regression tests.

## Modern C++ examples

The ranges-based examples target **C++20**, combining C++17 idioms (structured
bindings, `std::string_view`, `try_emplace`) with C++20 range algorithms, lazy
views, `std::span`, and container `contains`. C++17 alone cannot compile them.
These interview exercises intentionally keep `#include <bits/stdc++.h>` for
convenience and require **GCC/libstdc++**. Apple Clang/libc++ does not provide
that header. `compile_flags.txt` sets the language standard; clangd also needs
a GCC-compatible toolchain configuration to resolve libstdc++ headers.

```sh
g++ -std=c++20 -Wall -Wextra -Wpedantic \
  interview/arrays/merge_k_sorted_arrays.cc -o /tmp/merge-arrays
/tmp/merge-arrays

# Syntax-check all C++ sources; compile/run the 73 regression examples.
CXX=g++ python3 interview/tests/test_modern_cpp.py
# For a separately installed GCC, for example:
CXX=g++-15 python3 interview/tests/test_modern_cpp.py
```

The runner attempts strict syntax checks for **all 165 C++ sources** with
`-std=c++20 -pedantic-errors` (no variable-length array extensions). It also
builds and runs **73 examples** with warnings as errors, libstdc++ assertions,
and regression assertions from `tests/test_modern_cpp.py`, `tests/extra_cases.py`,
`tests/essential_cases.py`, `tests/classic_cases.py`, and `tests/container_cases.py`. Sorting and product/heap tests exhaustively
check small inputs; rotated-search tests cover rotations of distinct sorted
values. Island counts are compared with a union-find oracle on all 3-by-3 binary
grids, minimum coin counts with a BFS oracle, and linked-list merges verify that
each original node is reused exactly once. The additional classics compare
array/DP answers with exhaustive small-input oracles, course cycles with
transitive closure, shortest paths with Floyd-Warshall, and Union-Find with
explicit connectivity searches. Tree tests cover traversal levels, node-identity
LCAs, serialization round trips and malformed encodings. Container tests compare
randomized operation sequences against STL/reference models, exhaustive small
heaps, and naive sums across empty/non-power-of-two interval trees.

**Local working-copy caveat:** an unfinished extra overload in
[searching/binary_search.cc](searching/binary_search.cc), with return type `result`,
is intentionally left uncommitted. That local draft fails its compilation and
regression build; the published source retains the two working overloads.
The draft is not repaired or discarded by this documentation/organization pass.

Coverage includes sorting, searching, rotation, binary/three-way partitioning,
equilibrium indices, interval merging, activity selection, train platforms,
coin change, factorial/Fibonacci, ugly numbers, subset partitioning, LCS, and
naive/KMP string matching, alongside the original range-based examples.
The other 92 sources are **compile-checked only**, not fully modernized or
algorithmically verified. Python exercise logic is unchanged.

The follow-up reshape focuses on **range-based loops and `std::span`**, not
algorithm rewrites. The original algorithm variants and file names are kept:
`sorting/quick_sort.cc` still contains its original insertion-sort exercise.

### Style

- Prefer range-based `for` loops when the index is not part of the algorithm.
  Otherwise use an ordinary indexed loop, not `views::iota`. Preserve the
  original loop direction unless the algorithm requires a change.
- Prefer `std::array` for fixed-size examples, `std::vector` for dynamic storage,
  and `std::span` instead of raw array/pointer-plus-length parameters.
- Return indices as `int`, using `-1` for not found; these training examples
  assume input sizes and indices fit in `int`.
- Keep explicit comparisons, swaps, shifts and recursion visible for training.
  Do not replace an exercise with a library algorithm that hides its logic.
- Accept read-only contiguous input as `std::span<const T>` and mutable input as
  `std::span<T>`. Keep recursive bounds when they represent a subproblem; remove
  redundant array-length parameters. Spans do not own or extend storage lifetime.
- Do not add generic helpers or change return contracts just for modernization.
  Existing range algorithms/views from the earlier pass still require C++20.
- Keep `bits/stdc++.h` for interview-training convenience; use the standard
  library rather than requiring Boost for basic string operations.

### Edge cases and contracts

- Empty deduplication, merging, extrema, frequency and isogram inputs are safe.
- Both merge variants replace the output, including when input rows are empty.
  The heap variant requires each row to be sorted.
- `counting_sort` rejects negative values; `countSort` accepts them. Both need
  memory proportional to the value range and are unsuitable for sparse,
  widely separated integers.
- Median functions reject empty input with `std::invalid_argument`.
  `findMedian` returns the lower median; `findMedian_2` averages the middle pair.
- The counting-based anagram variant expects lowercase ASCII letters.
- Negative integers are not palindromes. Cutting an empty stick list prints
  nothing; a singleton prints `1` exactly once.
- Search examples require sorted input (rotated for rotated search), return an
  `int` index or `-1`, and use inclusive recursive bounds. The original rotated
  search assumes distinct values. To search an empty span, use bounds `0, -1`.
- `DNFS` rejects values outside `{0, 1, 2}`; binary segregation assumes `{0, 1}`.
  Rotation modifies its input in place using three explicit reversals, with
  O(1) extra space and no allocation. Nonpositive counts leave it unchanged.
  The original k-largest-values output is clamped; the new kth-largest and
  top-k-frequency exercises reject out-of-range k (frequency selection accepts 0).
- Factorial requires indices 0–12 and Fibonacci 0–46 with the GCC 32-bit `int`;
  these original scalar exercises assume valid inputs rather than adding
  validation machinery. Ugly-number indices must be positive.
- The original combination-counting coin exercise requires positive, distinct
  denominations; targets and counts fit in `int`. Negative targets have zero
  solutions; target zero has one. The new minimum-coin exercise accepts duplicate
  positive denominations, rejects negative amounts, and returns -1 if impossible.
  Subset partition assumes nonnegative values and an `int`-sized total sum.
- Paired schedule inputs must have equal sizes. Activity selection's linear
  variant requires sorted finish times. Interval merging sorts its input in place.
- Train times must be valid same-day HHMM intervals. Equal arrival/departure
  times need separate platforms. Empty schedules need zero platforms. The brute
  variant retains nested loops, with simultaneous rather than pairwise counting.
- Empty string patterns match every text boundary; KMP retains overlapping
  matches. The reshaped matching examples use `span<const char>` (no implicit
  null terminator); `std::string` or `std::string_view` supply their text ranges.
- Character-membership counting is explicitly labeled **not LCS**: it cannot
  preserve sequence order. Only the recursive and DP variants compute LCS.
