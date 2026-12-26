/*
Goal: Implement a binary max-heap without STL heap algorithms.
Example: build from [3, 1, 6, 5, 2, 4], push(7);
         repeated pop() -> 7 6 5 4 3 2 1.

1. Build the heap bottom-up from the demo input:

   Input (not a heap)      After siftDown(1)      After siftDown(0)
           3                      3                      6
         /   \                  /   \                  /   \
        1     6                5     6                5     4
       / \   /                / \   /                / \   /
      5   2 4                1   2 4                1   2 3

   Vector positions:       0  1  2  3  4  5
   Initial:               [3, 1, 6, 5, 2, 4]
   siftDown(2):           [3, 1, 6, 5, 2, 4]  (6 >= its only child 4)
   siftDown(1):           [3, 5, 6, 1, 2, 4]  (swap 1 with 5)
   siftDown(0), swap 3/6: [6, 5, 3, 1, 2, 4]
   continue, swap 3/4:    [6, 5, 4, 1, 2, 3]  (heap ready)

2. push(7): append at the next free position, then sift upward:

   Append 7               Swap 7 with parent 4   Swap 7 with parent 6
           6                      6                      7
         /   \                  /   \                  /   \
        5     4                5     7                5     6
       / \   / \              / \   / \              / \   / \
      1   2 3   7            1   2 3   4            1   2 3   4

   [6,5,4,1,2,3,7]   ->   [6,5,7,1,2,3,4]   ->   [7,5,6,1,2,3,4]

3. First pop(): save 7, move the last value (4) to the root, remove its old
   position, then sift down through the larger child:

   Before pop             Replace root with 4    Swap 4 with child 6
           7                      4                      6
         /   \                  /   \                  /   \
        5     6                5     6                5     4
       / \   / \              / \   /                / \   /
      1   2 3   4            1   2 3                1   2 3

   [7,5,6,1,2,3,4]   ->   [4,5,6,1,2,3]     ->   [6,5,4,1,2,3]
   Return 7. Stop sifting because 4 >= its only child 3.
   Repeating pop() returns 6, 5, 4, 3, 2, 1, then nullopt.

4. Iterative inorder BEFORE the first pop (left -> node -> right):

           7
         /   \
        5     6
       / \   / \
      1   2 3   4

   Use a stack of vector indices instead of node pointers:
   descend 0 -> 1 -> 3; pop/visit 3; pop/visit 1; visit its right child 4;
   pop/visit 0; descend 2 -> 5; pop/visit 5; pop/visit 2; visit its right child 6.
   Visited indices: 3 -> 1 -> 4 -> 0 -> 5 -> 2 -> 6
   Visited values:  1 -> 5 -> 2 -> 7 -> 3 -> 6 -> 4 (NOT sorted).
   This reads the heap without changing it; pop() still returns 7 first.

Representation: A COMPLETE binary tree stored in a vector (no node pointers).
                Parent of i: (i - 1) / 2, when i > 0.
                Children of i: 2*i + 1 and 2*i + 2, when present.
Invariant: Every parent >= its children. The root is the maximum, but the
           remaining values are NOT necessarily sorted. This is not a BST.
Approach: Push appends and sifts up. Pop replaces the root with the last value
          and sifts down through the larger child. Build bottom-up in O(n).
Contract: All int values and duplicates supported. Empty peek/pop -> nullopt.
          Construction copies input. See ../heaps/binary_min_heap.cc for the
          opposite ordering.
Complexity: peek/size/empty O(1); pop O(log(n + 1)); push amortized O(log(n + 1))
            (O(n) when vector reallocates); construction O(n). Storage O(n),
            sifting O(1) extra space. Iterative inorder takes O(n) time,
            O(log(n + 1)) stack space, plus O(n) for the returned values.
Compile: g++ -std=c++20 binary_heap.cc -o /tmp/binary_heap
Run: /tmp/binary_heap
*/
#include <bits/stdc++.h>
using namespace std;

class BinaryMaxHeap {
    vector<int> values;

    void siftDown(size_t parent) {
        // Exactly the first size()/2 positions have at least one child.
        while (parent < values.size() / 2) {
            size_t child = 2 * parent + 1;
            if (child + 1 < values.size() && values[child + 1] > values[child])
                ++child;
            if (values[parent] >= values[child]) break;
            swap(values[parent], values[child]);
            parent = child;
        }
    }

public:
    explicit BinaryMaxHeap(span<const int> input = {})
        : values(input.begin(), input.end()) {
        for (size_t parent = values.size() / 2; parent > 0; --parent)
            siftDown(parent - 1);
    }

    size_t size() const { return values.size(); }
    bool empty() const { return values.empty(); }

    optional<int> peek() const {
        if (empty()) return nullopt;
        return values.front();
    }

    // Traverse the implicit tree without recursion or modifying heap order.
    vector<int> inorder_iterative() const {
        vector<int> result;
        stack<size_t> pending;
        size_t current = 0;

        while (current < values.size() || !pending.empty()) {
            while (current < values.size()) {
                pending.push(current);
                current = 2 * current + 1; // Left child.
            }

            current = pending.top();
            pending.pop();
            result.push_back(values[current]);
            current = 2 * current + 2; // Right child.
        }
        return result;
    }

    void push(int value) {
        values.push_back(value);
        size_t child = values.size() - 1;
        while (child > 0) {
            const size_t parent = (child - 1) / 2;
            if (values[parent] >= values[child]) break;
            swap(values[parent], values[child]);
            child = parent;
        }
    }

    optional<int> pop() {
        if (empty()) return nullopt;
        const int maximum = values.front();
        values.front() = values.back();
        values.pop_back();
        if (!empty()) siftDown(0);
        return maximum;
    }
};

int main() {
    const array input{3, 1, 6, 5, 2, 4};
    BinaryMaxHeap heap(input);
    heap.push(7);
    assert(heap.peek() == 7);
    const auto traversal = heap.inorder_iterative();
    assert((traversal == vector<int>{1, 5, 2, 7, 3, 6, 4}));

    cout << "Iterative inorder (not sorted): ";
    for (int value : traversal) cout << value << ' ';
    cout << "\nExtract maximum: ";
    while (const auto value = heap.pop()) cout << *value << ' ';
    cout << '\n'; // 7 6 5 4 3 2 1
    return 0;
}
