# Exercise index

[Back to the guide](README.md)

All 174 exercises are grouped below by their primary topic. Open a source for
its goal, example, and compile/run instructions. Expected examples describe the
problem; some original implementations are incomplete (see the source notes).

## arrays

- [`all_subarray_with_0_sum.cc`](arrays/all_subarray_with_0_sum.cc) — Find every contiguous subarray whose sum is zero; report inclusive zero-based bounds.
- [`arrays_left_rotation.cc`](arrays/arrays_left_rotation.cc) — Rotate an array left by a given number of positions, in place.
- [`closest_numbers.cc`](arrays/closest_numbers.cc) — Print all pairs with the smallest absolute difference after sorting.
- [`container_with_most_water.cc`](arrays/container_with_most_water.cc) — Choose two vertical lines that hold the most water between them.
- [`divisible_sum_pairs.cc`](arrays/divisible_sum_pairs.cc) — Count index pairs i < j whose values sum to a multiple of k.
- [`dutch_national_flag.cc`](arrays/dutch_national_flag.cc) — Sort an array containing only 0, 1, and 2 using three-way partitioning.
- [`equilibrium_point.cpp`](arrays/equilibrium_point.cpp) — Find an index where the sum to its left equals the sum to its right.
- [`find_first_last.cc`](arrays/find_first_last.cc) — Find the first and last zero-based positions of a target in a sorted array.
- [`find_median.cc`](arrays/find_median.cc) — Find a sorted array's middle value; compare the lower median with averaging the middle pair.
- [`find_the_missing_number.cc`](arrays/find_the_missing_number.cc) — Find the missing value in distinct integers drawn from 1 through n + 1.
- [`frequency_and_max.cc`](arrays/frequency_and_max.cc) — Find the minimum deletions needed to leave only equal array values.
- [`k_largest_elements_in_an_array.cc`](arrays/k_largest_elements_in_an_array.cc) — Find the k largest array values, comparing sorting and a max-heap.
- [`largest_subarray_with_equal_0_1.cc`](arrays/largest_subarray_with_equal_0_1.cc) — Find the longest contiguous binary subarray with equally many zeros and ones.
- [`merge_k_sorted_arrays.cc`](arrays/merge_k_sorted_arrays.cc) — Merge multiple sorted arrays into one sorted output, retaining duplicates.
- [`merge_two_sorted_arrays.cc`](arrays/merge_two_sorted_arrays.cc) — Merge two ascending sorted arrays, retaining duplicates, in one scan.
- [`minimum_distance.cc`](arrays/minimum_distance.cc) — Find the smallest index distance between equal array values.
- [`move_zero_to_the_left.cc`](arrays/move_zero_to_the_left.cc) — Move all zeros to the beginning while retaining the order of nonzero values.
- [`peak_element.cc`](arrays/peak_element.cc) — Find peak indices whose values exceed their neighbors, comparing linear and binary search.
- [`product_except_self.cc`](arrays/product_except_self.cc) — Return each element's product of all OTHER elements, without division.
- [`remove_duplicates_from_sorted_array.cc`](arrays/remove_duplicates_from_sorted_array.cc) — Remove repeated values; the in-place variant keeps a unique prefix of a sorted array.
- [`segregate_0_1.cc`](arrays/segregate_0_1.cc) — Rearrange a binary array so all zeros precede all ones.
- [`sliding_sum.cc`](arrays/sliding_sum.cc) — Compute forward moving averages with width w; shorten windows at the end.
- [`smallest_largest_elements_unsorted_array.cc`](arrays/smallest_largest_elements_unsorted_array.cc) — Find the minimum and maximum values in an unsorted array.
- [`subarray_sum_equals_k.cc`](arrays/subarray_sum_equals_k.cc) — Count nonempty contiguous subarrays whose sum equals a target.
- [`sum_of_two_values.cc`](arrays/sum_of_two_values.cc) — Decide whether two distinct array elements sum to a target. Compare a quadratic scan with sorting followed by a two-pointer search.
- [`sum_pairs.cc`](arrays/sum_pairs.cc) — Decide whether two distinct array elements sum to a target; compare three approaches.
- [`three_sum.cc`](arrays/three_sum.cc) — Return all unique value triplets whose sum is zero, using distinct indices.
- [`trapping_the_water.cc`](arrays/trapping_the_water.cc) — Compute water trapped between unit-width histogram bars after rain.

## arrays/zigzag

- [`array_zigzag_fashion.cpp`](arrays/zigzag/array_zigzag_fashion.cpp) — Rearrange values into alternating inequalities a[0] <= a[1] >= a[2] <= a[3] ... .

## backtracking

- [`a_rat_in_maze.cc`](backtracking/a_rat_in_maze.cc) — Use backtracking to find a path from the top-left to bottom-right through cells marked 1.
- [`boogle.cc`](backtracking/boogle.cc) — Find dictionary words by walking adjacent board cells without reusing a cell within a word.
- [`hamiltonian_cycle.cc`](backtracking/hamiltonian_cycle.cc) — Find a cycle visiting each graph vertex exactly once before returning to the start.
- [`knight_problem.cc`](backtracking/knight_problem.cc) — Find a knight's tour visiting every square of the 8-by-8 board exactly once.
- [`make_all_combinaisons_of_size_k.cc`](backtracking/make_all_combinaisons_of_size_k.cc) — Generate every size-k combination from integers 1 through n, without regard to order.
- [`n_queen_problem.cc`](backtracking/n_queen_problem.cc) — Place n queens on an n-by-n board so none share a row, column, or diagonal.
- [`print_all_parentheses_combinaisons.cc`](backtracking/print_all_parentheses_combinaisons.cc) — Generate all balanced strings containing n pairs of parentheses.
- [`print_all_permutation.cc`](backtracking/print_all_permutation.cc) — Generate all distinct permutations of a string using backtracking.
- [`print_powerset_all_subsets.cc`](backtracking/print_powerset_all_subsets.cc) — Generate all subsets of a string using bit masks.
- [`remove_invalid_parentheses.cc`](backtracking/remove_invalid_parentheses.cc) — Remove the minimum number of parentheses to produce valid strings, preserving other characters.
- [`sudoku.cc`](backtracking/sudoku.cc) — Fill a 9-by-9 Sudoku grid; zero denotes an empty cell, and rows, columns, and boxes need 1-9.

## data_structures/caches

- [`lfu.cc`](data_structures/caches/lfu.cc) — Implement a fixed-capacity least-frequently-used cache and track reference counts.
- [`lru.cc`](data_structures/caches/lru.cc) — Implement a fixed-capacity least-recently-used key/value cache.

## data_structures/graphs

- [`course_schedule.cc`](data_structures/graphs/course_schedule.cc) — Decide whether every course can be completed given prerequisite pairs.
- [`dijkstra_shortest_path.cc`](data_structures/graphs/dijkstra_shortest_path.cc) — Find shortest distances from one source in a directed weighted graph.
- [`graph_basics.cc`](data_structures/graphs/graph_basics.cc) — Create an undirected adjacency-list graph, insert vertices and edges, and search for edges or paths with BFS.
- [`graphTest.cpp`](data_structures/graphs/graphTest.cpp) — Build a directed graph and compare breadth-first and depth-first traversals.
- [`prims_algo_min_spanning_tree.cc`](data_structures/graphs/prims_algo_min_spanning_tree.cc) — Use Prim's algorithm to connect all vertices of a connected weighted undirected graph at minimum cost.
- [`redundant_connection.cc`](data_structures/graphs/redundant_connection.cc) — Find the first undirected edge whose endpoints are already connected.

## data_structures/hash_tables

- [`hash_map.cc`](data_structures/hash_tables/hash_map.cc) — Implement an int-to-int hash map without using map or unordered_map.
- [`randomized_set.cc`](data_structures/hash_tables/randomized_set.cc) — Support insertion, removal, and uniform random selection of distinct ints.
- [`time_based_key_value_store.cc`](data_structures/hash_tables/time_based_key_value_store.cc) — Store timestamped string values and retrieve the newest version no later       than a query timestamp.

## data_structures/heaps

- [`binary_min_heap.cc`](data_structures/heaps/binary_min_heap.cc) — Implement a binary min-heap with insertion and minimum extraction.
- [`find_median_of_stream.cc`](data_structures/heaps/find_median_of_stream.cc) — Maintain the median after each new value in a nonempty stream, using two heaps.
- [`heapify.cc`](data_structures/heaps/heapify.cc) — Rearrange an array into a max-heap so every parent is at least as large as its children.
- [`kth_largest_element.cc`](data_structures/heaps/kth_largest_element.cc) — Find the kth largest element using a min-heap containing k candidates.
- [`top_k_frequent_elements.cc`](data_structures/heaps/top_k_frequent_elements.cc) — Return the k most frequent distinct values using a frequency map and a min-heap of at most k entries.

## data_structures/linked_lists

- [`clone_linkedlist_with_next_and_random_pointer.cc`](data_structures/linked_lists/clone_linkedlist_with_next_and_random_pointer.cc) — Deep-copy a linked list, preserving next and random links between copied nodes.
- [`detect_cycle_list.cc`](data_structures/linked_lists/detect_cycle_list.cc) — Detect whether following next pointers in a linked list revisits a node.
- [`intersec_list.cpp`](data_structures/linked_lists/intersec_list.cpp) — Build the value intersection of two sorted linked lists, not their shared-node intersection.
- [`merge_k_sorted_lists.cc`](data_structures/linked_lists/merge_k_sorted_lists.cc) — Merge k ascending linked lists by keeping their current heads in a min-priority queue. Relink the original nodes; do not copy their values.
- [`merge_list.cpp`](data_structures/linked_lists/merge_list.cpp) — Merge two sorted linked lists into one sorted list; also demonstrate deleting a value.
- [`reverse_list.cc`](data_structures/linked_lists/reverse_list.cc) — Reverse a singly linked list by relinking its nodes.

## data_structures/queues

- [`circular_queue.cc`](data_structures/queues/circular_queue.cc) — Implement a fixed-capacity FIFO queue with a circular array.
- [`queue_with_two_stacks.cc`](data_structures/queues/queue_with_two_stacks.cc) — Implement FIFO queue operations using two LIFO stacks.
- [`sliding_window_maximum.cc`](data_structures/queues/sliding_window_maximum.cc) — Return the maximum of every consecutive window of exactly k elements.

## data_structures/stacks

- [`equal_stack.cc`](data_structures/stacks/equal_stack.cc) — Remove top cylinders to maximize the common total height of three stacks; tops come first.
- [`min_stack.cc`](data_structures/stacks/min_stack.cc) — Implement a stack that also returns its minimum in constant time.
- [`next_greater_element.cc`](data_structures/stacks/next_greater_element.cc) — Find the first strictly greater value to the right of each array element; use -1 if absent.
- [`parenthesis.cc`](data_structures/stacks/parenthesis.cc) — Determine whether parentheses are balanced: every opening '(' must have a closing ')' later, and no closing parenthesis may appear too early.
- [`reverse_stack.cc`](data_structures/stacks/reverse_stack.cc) — Reverse a stack, comparing an auxiliary stack with recursive bottom insertion.
- [`valid_parentheses.cc`](data_structures/stacks/valid_parentheses.cc) — Check that (), [] and {} are balanced AND correctly nested.

## data_structures/trees

- [`avl_tree.cc`](data_structures/trees/avl_tree.cc) — Insert and search unique integers in a self-balancing BST using AVL rotations.
- [`binary_heap.cc`](data_structures/trees/binary_heap.cc) — Build a vector-backed binary max-heap with insertion and maximum extraction.
- [`binary_tree.cc`](data_structures/trees/binary_tree.cc) — Build a general binary tree; traverse it in preorder, inorder, and postorder, and find its size and height.
- [`BST.cpp`](data_structures/trees/BST.cpp) — Practice binary tree traversal, mirroring, and binary-search-tree operations.
- [`binary_tree_level_order.cc`](data_structures/trees/binary_tree_level_order.cc) — Visit a binary tree one level at a time, left to right.
- [`fenwick_tree.cc`](data_structures/trees/fenwick_tree.cc) — Maintain an integer array under point additions and answer prefix/range sums.
- [`lowest_common_ancestor.cc`](data_structures/trees/lowest_common_ancestor.cc) — Find the deepest node that is an ancestor of two specified nodes in a       general binary tree (not necessarily a binary search tree).
- [`segment_tree.cc`](data_structures/trees/segment_tree.cc) — Maintain an integer array under point assignment and answer range sums.
- [`serialize_binary_tree.cc`](data_structures/trees/serialize_binary_tree.cc) — Encode a binary tree as text and reconstruct exactly its shape and values.
- [`test_tree.cpp`](data_structures/trees/test_tree.cpp) — Review binary-search-tree structure, traversals, balancing, deletion, and heaps; main is a placeholder.

## data_structures/tries

- [`find_sub_string_inside_big_with_trie_tree.cc`](data_structures/tries/find_sub_string_inside_big_with_trie_tree.cc) — Build a suffix trie of lowercase text to find all starting positions of small patterns.
- [`trie_tree.cpp`](data_structures/tries/trie_tree.cpp) — Insert, search, and remove lowercase words in a trie, distinguishing words from prefixes.
- [`word_break_problem_trie.cc`](data_structures/tries/word_break_problem_trie.cc) — Use a dictionary trie to enumerate ways of splitting a string into valid words.

## date_time

- [`time_conversion.cc`](date_time/time_conversion.cc) — Convert a 12-hour timestamp with AM/PM suffix to 24-hour HH:MM:SS format.
- [`time_to_word.cc`](date_time/time_to_word.cc) — Express an hour and minute in words using past/to phrasing.

## design_patterns

- [`factory.cpp`](design_patterns/factory.cpp) — Demonstrate the Factory pattern: create a concrete implementation through a common interface.
- [`prototype.cpp`](design_patterns/prototype.cpp) — Demonstrate the Prototype pattern by cloning an existing object.
- [`singleton.cpp`](design_patterns/singleton.cpp) — Demonstrate access to a shared singleton instance and compare another construction approach.

## dynamic_programming

- [`coin_change.cc`](dynamic_programming/coin_change.cc) — Count unordered ways to make a target using unlimited coins of positive, distinct denominations.
- [`common_child.cc`](dynamic_programming/common_child.cc) — Find the length of the longest common subsequence of two strings, preserving character order.
- [`edit_distance.cc`](dynamic_programming/edit_distance.cc) — Compute the fewest single-character insertions, deletions and replacements       needed to transform one string into another (Levenshtein distance).
- [`eggs_problem.cc`](dynamic_programming/eggs_problem.cc) — Minimize worst-case egg drops needed to determine a breaking threshold with limited eggs.
- [`factorial.cc`](dynamic_programming/factorial.cc) — Compute n! recursively and with dynamic programming; inputs 0-12 fit a 32-bit int.
- [`fib.cc`](dynamic_programming/fib.cc) — Compute Fibonacci numbers recursively and with dynamic programming; use indices 0-46.
- [`house_robber.cc`](dynamic_programming/house_robber.cc) — Maximize the money taken from a row of houses without taking from two       adjacent houses. This is the linear variant, not the circular variant.
- [`knapsack_problem.cc`](dynamic_programming/knapsack_problem.cc) — Solve 0/1 knapsack: maximize value within a weight capacity, using each item at most once.
- [`largest_sum_contiguous_subarray.cc`](dynamic_programming/largest_sum_contiguous_subarray.cc) — Find the maximum sum of a contiguous subarray, comparing a scan with Kadane's algorithm.
- [`longest_common_subsequence.cc`](dynamic_programming/longest_common_subsequence.cc) — Compute LCS length using recursion or DP; the membership-count variant is not LCS.
- [`longest_increasing_subsequence.cc`](dynamic_programming/longest_increasing_subsequence.cc) — Find the length of a strictly increasing subsequence; elements need not be adjacent.
- [`longest_zigzag_sequence.cpp`](dynamic_programming/longest_zigzag_sequence.cpp) — Explore subsequences whose successive differences alternate in sign.
- [`minimum_coin_change.cc`](dynamic_programming/minimum_coin_change.cc) — Find the minimum coins needed to make an amount, with unlimited reuse. Unlike coin_change.cc, this minimizes the count instead of counting combinations.
- [`partition_problem.cc`](dynamic_programming/partition_problem.cc) — Decide whether nonnegative values can be split into two subsets with equal sums.
- [`ugly_numbers.cc`](dynamic_programming/ugly_numbers.cc) — Find the nth positive number whose only prime factors are 2, 3, and 5; include 1.
- [`work_break_problem.cc`](dynamic_programming/work_break_problem.cc) — Explore recursively splitting a string into words from a dictionary.

## fundamentals

- [`basic_int_algorithm.cc`](fundamentals/basic_int_algorithm.cc) — Practice integer operations such as digit counting, digit sums, and bit manipulation.
- [`basic_loop.cc`](fundamentals/basic_loop.cc) — Practice forward/reverse loops, pair enumeration, and matrix traversals.
- [`basic_string_algorithm.cc`](fundamentals/basic_string_algorithm.cc) — Practice splitting, trimming, case conversion, counting, reversing, and finding text.
- [`number_swapper.cc`](fundamentals/number_swapper.cc) — Swap two integer values using addition and subtraction, without an extra variable.

## greedy

- [`activity_selection_problem.cc`](greedy/activity_selection_problem.cc) — Select a maximum-size set of nonoverlapping activities; the linear variant expects sorted finish times.
- [`cut_the_stick.cc`](greedy/cut_the_stick.cc) — Repeatedly subtract the shortest remaining stick length; print the count before each cut.
- [`job_scheduling_with2jobs_allowed.cc`](greedy/job_scheduling_with2jobs_allowed.cc) — Decide whether a schedule can run with at most two jobs active simultaneously.
- [`jump_game.cc`](greedy/jump_game.cc) — Decide whether the last array index is reachable, given each value's maximum forward jump.
- [`jumping_cloud.cc`](greedy/jumping_cloud.cc) — Find the fewest jumps of one or two positions across safe clouds (0), avoiding thunderclouds (1).
- [`merge_overlapping_intervals.cc`](greedy/merge_overlapping_intervals.cc) — Merge overlapping intervals into disjoint ranges.
- [`minimum_number_of_platforms_required.cc`](greedy/minimum_number_of_platforms_required.cc) — Find the maximum number of simultaneous trains; equal arrival/departure times need separate platforms.
- [`non_divisible_subset.cc`](greedy/non_divisible_subset.cc) — Find the largest subset in which no two elements sum to a multiple of k.
- [`permuting_two_arrays.cc`](greedy/permuting_two_arrays.cc) — Decide whether two arrays can be permuted so every paired sum is at least K.

## math

- [`extra_long_facotorial.cc`](math/extra_long_facotorial.cc) — Compute a factorial using decimal digits instead of a fixed-width integer.
- [`kangourou.cc`](math/kangourou.cc) — Decide whether two kangaroos meet after the same nonnegative integer number of jumps.
- [`kaprekar_number.cc`](math/kaprekar_number.cc) — Print numbers in [p, q) whose squared decimal representation splits into parts summing to the number.
- [`nb_occurences_of_2.cc`](math/nb_occurences_of_2.cc) — Count occurrences of the digit 2 in all integers from 0 through n.
- [`numeric_palindrome.cpp`](math/numeric_palindrome.cpp) — Decide whether a nonnegative integer reads the same forward and backward in decimal.
- [`sieve_of_eratosthenes.cc`](math/sieve_of_eratosthenes.cc) — Use a sieve to generate primes smaller than the fixed upper bound N.

## matrices

- [`find_duplicate_binary_row.cc`](matrices/find_duplicate_binary_row.cc) — Identify binary matrix rows that repeat an earlier row.
- [`flood_algorithm.cc`](matrices/flood_algorithm.cc) — Flood-fill connected cells of the starting color with a replacement color.
- [`matrix_index.cpp`](matrices/matrix_index.cpp) — Practice indexing and traversing 3-by-3 submatrices of a 9-by-9 matrix.
- [`number_of_islands.cc`](matrices/number_of_islands.cc) — Count islands of '1' cells in a rectangular '0'/'1' grid using DFS. Cells connect horizontally or vertically, never diagonally.

## python/network_scanner

- [`ipscan.py`](python/network_scanner/ipscan.py) — Ping each IPv4 address in a configured range and report reachability.

## python/web_crawler

- [`crawler.py`](python/web_crawler/crawler.py) — Follow random Wikipedia article links recursively and append page metadata to data.csv.

## searching

- [`Climbing_the_Leaderboard.cc`](searching/Climbing_the_Leaderboard.cc) — Compute dense leaderboard ranks for new scores; equal existing scores share a rank.
- [`binary_search.cc`](searching/binary_search.cc) — Find a target's zero-based index in a sorted array using binary search; return -1 if absent.
- [`interpolation_search.cc`](searching/interpolation_search.cc) — Search a sorted numeric array by estimating the target's likely position from endpoint values.
- [`lower_bound.cc`](searching/lower_bound.cc) — Find the first position whose value is at least a target in a sorted array.
- [`search_an_elem_in_sorted_and_rotated_array.cc`](searching/search_an_elem_in_sorted_and_rotated_array.cc) — Find a target in a rotated sorted array of distinct values using binary search.

## simulation

- [`angry_professor.cc`](simulation/angry_professor.cc) — Decide if class is cancelled when fewer than k students arrive on time (arrival <= 0).
- [`apples_oranges.cc`](simulation/apples_oranges.cc) — Count apples and oranges landing on a house at positions [s, t]. Each fruit's landing position is its tree's position plus its displacement.
- [`grades.cc`](simulation/grades.cc) — Round grades >= 38 up to a multiple of 5 only when the increase is less than 3.
- [`hallo_price.cc`](simulation/hallo_price.cc) — Count games affordable as each successive price drops by d, never below m.
- [`lisa_s_workbook.cc`](simulation/lisa_s_workbook.cc) — Count problems whose chapter-local problem number equals their workbook page number.
- [`staircase.cc`](simulation/staircase.cc) — Print a right-aligned staircase of n rows using '#' characters.
- [`utopian_tree.cc`](simulation/utopian_tree.cc) — Compute tree height after alternating doubling and +1 growth cycles, starting at height 1.

## sorting

- [`bubble_sort.cc`](sorting/bubble_sort.cc) — Sort values into ascending order by repeatedly swapping adjacent out-of-order values.
- [`counting_sort.cc`](sorting/counting_sort.cc) — Sort integers by counting occurrences; the first variant requires nonnegative inputs.
- [`heap_sort.cc`](sorting/heap_sort.cc) — Sort values in ascending order by building a max-heap and repeatedly extracting its maximum.
- [`merge_sort.cc`](sorting/merge_sort.cc) — Sort values by recursively merging sorted halves, using manual and standard-library variants.
- [`overloading_sort.cpp`](sorting/overloading_sort.cpp) — Sort strings lexicographically, except that a longer string precedes its own prefix.
- [`quick_sort.cc`](sorting/quick_sort.cc) — Practice insertion sort by shifting larger prefix elements; despite the filename, this is not quicksort.
- [`tim_sort.cc`](sorting/tim_sort.cc) — Practice simplified fixed-run Timsort by insertion-sorting small runs and merging them.
- [`tree_sort.cc`](sorting/tree_sort.cc) — Sort values by building a binary search tree and visiting its nodes in order.

## strings

- [`Repeated_String.cc`](strings/Repeated_String.cc) — Count the occurrences of 'a' in the first n characters of the infinitely repeated, nonempty string s, without building the whole string.
- [`append_delete.cc`](strings/append_delete.cc) — Decide whether one string can become another using exactly k append/delete-at-end operations.
- [`caeser_cipher.cc`](strings/caeser_cipher.cc) — Rotate alphabetic characters by k positions, preserving case and leaving punctuation unchanged.
- [`check_if_a_given_string_is_a_valid_number.cc`](strings/check_if_a_given_string_is_a_valid_number.cc) — Validate decimal numeric strings, including optional signs, decimal points, and exponents.
- [`find_sub_string_inside_big.cc`](strings/find_sub_string_inside_big.cc) — Find the first zero-based position of each small string in a larger text.
- [`is_an_integer.cc`](strings/is_an_integer.cc) — Compare checks for whether a string represents an integer.
- [`is_anagram.cc`](strings/is_anagram.cc) — Decide whether two strings contain the same characters with the same multiplicities.
- [`is_isogram.cc`](strings/is_isogram.cc) — Decide whether every character in a string occurs at most once.
- [`is_pangram.cc`](strings/is_pangram.cc) — Check whether a sentence contains every English alphabet letter, ignoring case.
- [`longest_substring_with_at_most_K_distinct_characters.cc`](strings/longest_substring_with_at_most_K_distinct_characters.cc) — Find the length of the longest contiguous substring containing at most k distinct characters.
- [`longest_substring_without_repeating_char.cc`](strings/longest_substring_without_repeating_char.cc) — Find the length of the longest contiguous substring without repeating characters.
- [`minimum_window_substring.cc`](strings/minimum_window_substring.cc) — Find the shortest substring containing every target character, including       its multiplicity. This is a substring, not a subsequence.
- [`ransom_note.cc`](strings/ransom_note.cc) — Decide whether magazine tokens can supply a ransom note, using each occurrence at most once.
- [`reduced_string.cc`](strings/reduced_string.cc) — Repeatedly remove adjacent equal-character pairs until no more can be removed.
- [`remove_char_to_create_anagram.cc`](strings/remove_char_to_create_anagram.cc) — Count minimum character deletions needed to make two lowercase strings anagrams.
- [`reverse_string.cc`](strings/reverse_string.cc) — Reverse a string in place using two pointers, without a reversal helper.
- [`separate_the_number.cc`](strings/separate_the_number.cc) — Decide whether a digit string splits into consecutive increasing positive integers.
- [`string_are_rotation_of_each_other.cc`](strings/string_are_rotation_of_each_other.cc) — Decide whether one string is a cyclic rotation of the other.
- [`string_find_its_first_non_repeating_character.cc`](strings/string_find_its_first_non_repeating_character.cc) — Find the earliest character that occurs exactly once in a string.
- [`words_frequency.cc`](strings/words_frequency.cc) — Count how many times each word occurs; output ordering is unspecified.

## strings/palindromes

- [`find_odd_palindrome.cpp`](strings/palindromes/find_odd_palindrome.cpp) — Explore center-based palindrome candidates in a string, collecting distinct results.
- [`find_palindrome.cpp`](strings/palindromes/find_palindrome.cpp) — Find palindromic substrings of length at least 2, comparing occurrence counts and unique strings.

## strings/pattern_matching

- [`kmp_pattern_searching.cc`](strings/pattern_matching/kmp_pattern_searching.cc) — Find every pattern occurrence using the Knuth-Morris-Pratt prefix table, including overlaps.
- [`naive_pattern_searching.cc`](strings/pattern_matching/naive_pattern_searching.cc) — Find every pattern occurrence by checking each possible starting position.
