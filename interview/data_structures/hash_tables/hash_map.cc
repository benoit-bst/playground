/*
Goal: Implement an int-to-int hash map using buckets of entries.
1. Hash the key to choose a bucket.
2. Search that bucket for the exact key (different keys can collide).
3. Double the bucket count when a new entry would exceed one entry per bucket
   on average. Rehash all entries because their bucket indices can change.

put returns true for a new key, false for an update. get returns nullopt on a miss.
Negative keys and all int values are supported. Copies are independent.
Expected: get/erase O(1), put amortized O(1), assuming well-distributed hashes.
Worst case: get/erase O(N), put O(N + B) during growth. Space: O(N + B).

Compile: g++ -std=c++20 hash_map.cc -o /tmp/hash_map
Run: /tmp/hash_map
*/
#include <bits/stdc++.h>
using namespace std;

class IntHashMap {
    struct Entry {
        int key;
        int value;
    };

    vector<list<Entry>> buckets;
    size_t entry_count = 0;

    size_t bucketIndex(int key, size_t bucket_count) const {
        return hash<int>{}(key) % bucket_count;
    }

    void grow() {
        if (buckets.size() > buckets.max_size() / 2)
            throw length_error("hash map cannot grow further");

        vector<list<Entry>> larger(buckets.size() * 2);
        for (const auto& bucket : buckets) {
            for (const auto& entry : bucket) {
                const size_t index = bucketIndex(entry.key, larger.size());
                larger[index].push_back(entry);
            }
        }
        buckets.swap(larger);
    }

public:
    explicit IntHashMap(size_t bucket_count = 8) : buckets(bucket_count) {
        if (bucket_count == 0)
            throw invalid_argument("bucket count must be positive");
    }

    size_t size() const { return entry_count; }
    bool empty() const { return entry_count == 0; }
    size_t bucket_count() const { return buckets.size(); }

    optional<int> get(int key) const {
        const size_t index = bucketIndex(key, buckets.size());
        const auto& bucket = buckets[index];
        for (const auto& entry : bucket) {
            if (entry.key == key)
                return entry.value;
        }
        return nullopt;
    }

    bool put(int key, int value) {
        size_t index = bucketIndex(key, buckets.size());
        for (auto& entry : buckets[index]) {
            if (entry.key == key) {
                entry.value = value;
                return false;
            }
        }

        if (entry_count == buckets.size()) {
            grow();
            index = bucketIndex(key, buckets.size()); // The bucket may change.
        }
        buckets[index].push_back({key, value});
        ++entry_count;
        return true;
    }

    bool erase(int key) {
        const size_t index = bucketIndex(key, buckets.size());
        auto& bucket = buckets[index];
        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            if (it->key == key) {
                bucket.erase(it);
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
    dictionary.put(9, 90); // May share a bucket with another key.
    dictionary.put(1, 11); // Update the existing value.
    cout << *dictionary.get(1) << '\n'; // 11
    dictionary.erase(9);
    cout << boolalpha << dictionary.get(9).has_value() << '\n'; // false
    return 0;
}
