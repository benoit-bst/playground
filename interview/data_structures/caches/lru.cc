/*
Goal: Implement a fixed-capacity least-recently-used key/value cache.
Example: capacity 2; put(1, 10), put(2, 20), get(1) -> 10,
         put(3, 30) evicts key 2; most-recent-first order is [3, 1].

What this container is:
  LRU eviction removes the entry unused for the longest time. A successful get
  or any put marks its key most recent; a missing get does not change order.

Operations and complexity (n cached entries):
  get(key) -> optional<int>, put(key, value): expected O(1), worst O(n) hashing.
  size(), empty(), capacity(): O(1). keys()/display(): O(n).
  Storage: O(n), with n <= capacity. Integer values are returned by copy.

Invariants and implementation:
  A std::list<pair<int, int>> stores entries from most to least recent.
  A hash map associates each key with its exact list iterator.
  list::splice moves an existing node to the front without invalidating its
  iterator. Erasing one list node leaves the other node iterators valid.
  A deque is NOT suitable here: middle erasure is linear and invalidates stored
  iterators. A vector has similar stability/removal problems.

Contract and pitfalls:
  Negative capacity throws invalid_argument; zero capacity disables storage.
  Missing get returns nullopt, so stored -1 is not confused with absence.
  Existing-key writes replace the value without increasing size or evicting.
  Copy/move are deliberately disabled: naive copies would retain iterators into
  another cache. A copyable implementation must rebuild the iterator index.
  refer(key) retains the older key-only demo API, equivalent to put(key, key).
  This is single-threaded; adding synchronization requires a separate design.

When to use / alternatives:
  Bounded recency-based caching. LFU instead tracks frequency; TTL expiration
  tracks age/time. Neither policy is interchangeable with LRU.
  Follow-up: add TTL, byte-based capacity, or rebuild-on-copy semantics.

Compile (from this directory): g++ -std=c++20 lru.cc -o /tmp/lru
Run: /tmp/lru
*/
#include <bits/stdc++.h>
using namespace std;

class LRUCache {
    using Entry = pair<int, int>;
    list<Entry> entries;
    unordered_map<int, list<Entry>::iterator> positions;
    size_t limit;

public:
    explicit LRUCache(int capacity) {
        if (capacity < 0) throw invalid_argument("negative cache capacity");
        limit = static_cast<size_t>(capacity);
    }
    LRUCache(const LRUCache&) = delete;
    LRUCache& operator=(const LRUCache&) = delete;
    LRUCache(LRUCache&&) = delete;
    LRUCache& operator=(LRUCache&&) = delete;

    size_t size() const { return entries.size(); }
    size_t capacity() const { return limit; }
    bool empty() const { return entries.empty(); }

    optional<int> get(int key) {
        const auto found = positions.find(key);
        if (found == positions.end()) return nullopt;
        entries.splice(entries.begin(), entries, found->second);
        return found->second->second;
    }

    void put(int key, int value) {
        if (limit == 0) return;
        const auto found = positions.find(key);
        if (found != positions.end()) {
            found->second->second = value;
            entries.splice(entries.begin(), entries, found->second);
            return;
        }
        entries.emplace_front(key, value);
        try {
            positions.emplace(key, entries.begin());
        } catch (...) {
            entries.pop_front();
            throw;
        }
        if (entries.size() > limit) {
            positions.erase(entries.back().first);
            entries.pop_back();
        }
    }

    vector<int> keys() const {
        vector<int> result;
        result.reserve(entries.size());
        for (const auto& entry : entries) result.push_back(entry.first);
        return result;
    }

    void refer(int key) { put(key, key); }

    void display() const {
        for (const auto& entry : entries) cout << entry.first << ' ';
        cout << '\n';
    }
};

int main() {
    LRUCache cache(4);
    for (int key : {1, 2, 3, 4, 2, 5}) {
        cache.refer(key);
        cache.display();
    }
    return 0;
}
