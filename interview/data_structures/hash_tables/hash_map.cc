/*
Goal: Implement an int-to-int hash map without using map or unordered_map.
Example: put(1, 10), put(9, 90), put(1, 11), get(1) -> 11;
         erase(9) -> true; get(9) -> nullopt.

What this container is:
  A dictionary associates unique keys with values. Hashing chooses a bucket;
  separate chaining stores colliding keys in a list inside that bucket.
  A hash collision is NOT key equality: always compare the original keys.

Operations and complexity (n entries, b buckets):
  get(key) -> optional<int>: expected O(1), worst O(n); no insertion on a miss.
  put(key, value) -> bool: true for insertion, false for overwrite; expected
    amortized O(1), worst O(n + b) when rehashing or traversing collisions.
  erase(key) -> bool: expected O(1), worst O(n).
  size()/empty()/bucket_count(): O(1). Storage: O(n + b).
  These expected bounds assume a reasonable key distribution, not adversarial keys.

Invariants and implementation:
  Every entry is in hash(key) % bucket_count(), with no duplicate keys.
  Rehash to twice as many buckets before load factor n / b would exceed 1.
  Rehash must redistribute entries: the bucket modulo changes with capacity.
  The bucket array/list are STL storage only; dictionary logic is explicit.

Contract and pitfalls:
  Negative keys and all int values are valid; optional distinguishes a missing
  key from a stored -1. Zero initial buckets throws invalid_argument.
  Results are value copies; no iterators or references into buckets are exposed.
  Copying copies entries independently; this exercise provides copy semantics
  rather than a separate move implementation.

When to use / STL alternative:
  Fast exact-key lookup without ordering. In production use unordered_map;
  choose map when sorted keys or guaranteed logarithmic lookup are needed.
  Follow-up: implement open addressing, tombstones, and configurable hashers.

Compile (from this directory): g++ -std=c++20 hash_map.cc -o /tmp/hash_map
Run: /tmp/hash_map
*/
#include <bits/stdc++.h>
using namespace std;

class IntHashMap {
    vector<list<pair<int, int>>> buckets;
    size_t entry_count = 0;

    size_t bucket_for(int key, size_t count) const {
        return hash<int>{}(key) % count;
    }

    void grow() {
        if (buckets.size() > buckets.max_size() / 2) {
            throw length_error("hash map cannot grow further");
        }
        vector<list<pair<int, int>>> replacement(buckets.size() * 2);
        for (const auto& bucket : buckets) {
            for (const auto& entry : bucket) {
                replacement[bucket_for(entry.first, replacement.size())].push_back(entry);
            }
        }
        buckets.swap(replacement);
    }

public:
    explicit IntHashMap(size_t initial_buckets = 8) : buckets(initial_buckets) {
        if (initial_buckets == 0) throw invalid_argument("bucket count must be positive");
    }
    IntHashMap(const IntHashMap&) = default;
    IntHashMap& operator=(const IntHashMap&) = default;

    size_t size() const { return entry_count; }
    bool empty() const { return entry_count == 0; }
    size_t bucket_count() const { return buckets.size(); }

    optional<int> get(int key) const {
        const auto& bucket = buckets[bucket_for(key, buckets.size())];
        for (const auto& [stored_key, value] : bucket) {
            if (stored_key == key) return value;
        }
        return nullopt;
    }

    bool put(int key, int value) {
        for (auto& [stored_key, stored_value] : buckets[bucket_for(key, buckets.size())]) {
            if (stored_key == key) {
                stored_value = value;
                return false;
            }
        }
        if (entry_count == buckets.size()) grow();
        buckets[bucket_for(key, buckets.size())].emplace_back(key, value);
        ++entry_count;
        return true;
    }

    bool erase(int key) {
        auto& bucket = buckets[bucket_for(key, buckets.size())];
        for (auto position = bucket.begin(); position != bucket.end(); ++position) {
            if (position->first == key) {
                bucket.erase(position);
                --entry_count;
                return true;
            }
        }
        return false;
    }
};

int main() {
    IntHashMap dictionary;
    dictionary.put(1, 10);
    dictionary.put(9, 90);
    dictionary.put(1, 11);
    cout << *dictionary.get(1) << '\n'; // 11
    dictionary.erase(9);
    cout << boolalpha << dictionary.get(9).has_value() << '\n'; // false
    return 0;
}
