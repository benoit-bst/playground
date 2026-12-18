# Owning byte string — std::string

Own and modify a sequence of char values. Use it for text when byte-level operations match the problem's character model.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Mutable text, parsing tokens that must outlive their source, building results.
- Byte-frequency and sliding-window interview problems.

**Choose something else:** Use string_view for read-only borrowed slices, but only when the owner outlives every view.

## Representation and guarantees

A string has contiguous character storage and a null terminator at data()[size()]. Its logical contents may also contain embedded null bytes. It owns its contents, unlike string_view.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| Index / size / back | O(1) |
| push_back | Amortized O(1); worst O(n) |
| Insert / erase in the middle | O(n + inserted length) |
| substr returning string | O(result length) |
| Compare two strings | O(common prefix length + 1), bounded by their lengths |
| Storage | O(capacity) |

## Specifications and pitfalls

- size() counts char elements, not Unicode code points or user-visible characters. UTF-8 reversal by byte can corrupt text.
- c_str() supports C APIs, but strlen stops at the first embedded null while size() does not.
- Mutation/reallocation can invalidate pointers, iterators and string_views into the string. Avoid retaining them across modifications.
- operator[] is unchecked for ordinary element access; at() checks. back()/pop_back() require nonempty strings.

## Example

Standalone C++20 example:

```cpp
#include <string>
#include <cassert>

int main() {
    std::string text = "interview";
    text += " training";
    assert(text.substr(0, 9) == "interview");
    const std::string bytes{"a\0b", 3};
    assert(bytes.size() == 3);
}

```

## Practice

- [strings/reverse_string.cc](../../strings/reverse_string.cc)
- [strings/minimum_window_substring.cc](../../strings/minimum_window_substring.cc)

## Interview checkpoint

**Is string indexing the same as indexing Unicode characters?**

**Short answer:** No: std::string stores contiguous char units, usually bytes, so O(1)
indexing does not decode UTF-8 characters. It owns its storage; use string_view for
temporary borrowing and a Unicode-aware library for character-level operations.

## Acronyms

| Acronym | Meaning |
| --- | --- |
| API | Application Programming Interface — the contract exposed to callers. |
| UTF-8 | Unicode Transformation Format, 8-bit — a variable-width encoding of Unicode code points. |
