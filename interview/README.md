# Interview exercises

Each C++ file is a standalone program with its own `main()`; compile examples
individually rather than linking the whole directory together.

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
  interview/array/merge_k_sorted_arrays.cc -o /tmp/merge-arrays
/tmp/merge-arrays

# Compile and run all 18 modernized examples plus edge-case assertions.
CXX=g++ python3 interview/tests/test_modern_cpp.py
# For a separately installed GCC, for example:
CXX=g++-15 python3 interview/tests/test_modern_cpp.py
```

This pass covers the examples listed in `tests/test_modern_cpp.py`: basic loops
and strings; pair sums, deduplication, merging and extrema; frequency counting;
job scheduling; leaderboard, closest numbers, stick cutting and median;
counting/custom sorting; anagrams, isograms and numeric palindromes.
Other exercises remain legacy examples and are not covered by this test runner.
The Python exercises are unchanged.

### Style

- Prefer range-based `for` loops when the index is not part of the algorithm.
- Use range algorithms for whole-container operations and projections for
  comparisons by a field. Preserve explicit loops when they teach the algorithm.
- Compose `std::views::reverse`, `take`, `drop`, `split` and `join` without
  allocating intermediate containers. Avoid C++23-only APIs such as `ranges::to`.
- Accept read-only contiguous input as `std::span<const T>` and text as
  `std::string_view`; take a copy intentionally when sorting must not modify the
  caller's input. Views do not own their data: keep the original storage alive.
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
