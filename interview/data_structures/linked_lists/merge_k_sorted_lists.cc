/*
 * Goal: Merge k ascending linked lists by keeping their current heads in a
 * min-priority queue. Relink the original nodes; do not copy their values.
 * Example: {1 -> 4 -> 5, 1 -> 3 -> 4, 2 -> 6} becomes
 * 1 -> 1 -> 2 -> 3 -> 4 -> 4 -> 5 -> 6.
 * Difficulty: Hard. Time: O(k + N log(k + 1)), N total nodes; O(N log k)
 * for nonempty lists and k >= 2. Extra space: O(k).
 * Contract: Lists are sorted, acyclic, and share no nodes. Empty lists are
 * allowed. Input links are modified; callers retain ownership of all nodes.
 *
 * Compile (GCC, from this directory): g++ -std=c++20 merge_k_sorted_lists.cc -o /tmp/merge_k_sorted_lists
 * Run: /tmp/merge_k_sorted_lists
 */
#include <bits/stdc++.h>

using namespace std;

struct ListNode {
    int value;
    ListNode* next = nullptr;
};

ListNode* merge_k_sorted_lists(span<ListNode* const> heads)
{
    const auto later = [](const ListNode* first, const ListNode* second) {
        return first->value > second->value;
    };
    priority_queue<ListNode*, vector<ListNode*>, decltype(later)> pending(later);
    for (auto* head : heads)
        if (head != nullptr)
            pending.push(head);

    ListNode dummy{0};
    auto* tail = &dummy;
    while (!pending.empty()) {
        auto* node = pending.top();
        pending.pop();
        if (node->next != nullptr)
            pending.push(node->next);
        tail->next = node;
        tail = node;
    }
    tail->next = nullptr;
    return dummy.next;
}

int main()
{
    // Stack-owned nodes keep this standalone example free of manual allocation.
    ListNode a3{5}, a2{4, &a3}, a1{1, &a2};
    ListNode b3{4}, b2{3, &b3}, b1{1, &b2};
    ListNode c2{6}, c1{2, &c2};
    const auto heads = array{&a1, &b1, &c1};
    for (auto* node = merge_k_sorted_lists(heads); node != nullptr; node = node->next)
        cout << node->value << ' ';
    cout << '\n'; // 1 1 2 3 4 4 5 6
    return 0;
}
