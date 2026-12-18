# Borrowed text — std::string_view

A non-owning, read-only view over characters. It avoids copying when passing or slicing existing text.

[Course index](../README.md) · [Choosing a structure](../choosing_a_structure.md)

## When to use it

- Read-only string parameters and zero-copy parsing slices.
- Comparing pieces of one stable input buffer.

**Choose something else:** Use string when returning independently owned text or when the source lifetime is uncertain.

## Representation and guarantees

A string_view is conceptually a pointer plus a length. It neither owns storage nor extends the source's lifetime. Removing a prefix or taking a substring only changes the view.

## Complexity

Unless noted otherwise, n is the number of stored elements. Bounds assume
constant-time scalar operations; payload and comparator costs may add work.

| Operation | Cost |
| --- | --- |
| Index / size / substr / remove_prefix | O(1) |
| Compare / search | Depends on inspected characters; not generally O(1) |
| Construct from pointer plus length | O(1) |
| Construct from a null-terminated char pointer | O(length) |
| Storage of the view | O(1) |

## Specifications and pitfalls

- Never return a view into a local string or store a view into a temporary string. The view becomes dangling when that storage is destroyed.
- Owner reallocation can also dangle a view. const access through the view does not stop another owner from modifying the underlying bytes.
- data() need not point to null-terminated text. Use string(view) when an owning, terminated copy is required.
- A view can contain embedded null bytes. It is a byte view, not a Unicode character abstraction.

## Example

Standalone C++20 example:

```cpp
#include <string>
#include <string_view>
#include <cassert>

int main() {
    const std::string owner = "key=value";
    const std::string_view view{owner};
    const auto equal = view.find('=');
    assert(view.substr(0, equal) == "key");
    assert(view.substr(equal + 1) == "value");
}

```

## Practice

- [strings/minimum_window_substring.cc](../../strings/minimum_window_substring.cc)
- [dynamic_programming/edit_distance.cc](../../dynamic_programming/edit_distance.cc)

## Interview checkpoint

**What is the main danger of string_view?**

**Short answer:** It borrows a pointer and length without extending the owner's
lifetime, so destruction or storage-invalidating mutation can leave it dangling. It need
not be null-terminated; use string when ownership or an independent copy is required.
