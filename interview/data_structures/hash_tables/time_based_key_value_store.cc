/*
Goal: Store timestamped string values and retrieve the newest version no later
      than a query timestamp.
Example: set("foo", "bar", 1), set("foo", "baz", 4);
         get("foo", 3) -> "bar"; get("foo", 4) -> "baz";
         get("foo", 0) -> nullopt.

What this container is:
  A dictionary of per-key histories, not just the current value. Each history
  is a sorted vector of (timestamp, value), enabling predecessor lookup.

Operations and complexity (h versions for one key):
  set(key, value, timestamp): expected amortized O(1) container work.
  get(key, timestamp): expected O(log(h + 1)) container work.
  String hashing/comparison/copying adds key/value-length costs; hash lookups
  can degrade to O(number of keys). Storage: O(all stored keys and versions),
  including their string bytes.

Invariants and implementation:
  Each key's timestamps strictly increase. A write at its latest timestamp
  replaces that version; a newer timestamp appends. Binary search finds the
  first version AFTER a query; the previous entry is the requested version.

Contract and pitfalls:
  Writes must be nondecreasing per key; earlier writes throw invalid_argument
  and preserve history. Different keys can be written in any relative order.
  All int timestamps are allowed. Queries may arrive in any order.
  Unknown keys and queries before the first version return nullopt; a stored
  empty string is distinct from a missing version. Returned strings are copies.

When to use / STL alternative:
  Historical configuration, snapshots, and versioned lookups. unordered_map
  alone loses history; map<int, string> per key supports out-of-order writes
  in O(log h), trading vector locality for flexible insertion.
  Follow-up: allow arbitrary write order, expiration, or range-history queries.

Compile (from this directory): g++ -std=c++20 time_based_key_value_store.cc -o /tmp/time_based_key_value_store
Run: /tmp/time_based_key_value_store
*/
#include <bits/stdc++.h>
using namespace std;

class TimeMap {
    unordered_map<string, vector<pair<int, string>>> histories;

public:
    void set(string key, string value, int timestamp) {
        auto& history = histories[move(key)];
        if (!history.empty() && timestamp < history.back().first) {
            throw invalid_argument("timestamps must be nondecreasing per key");
        }
        if (!history.empty() && timestamp == history.back().first) {
            history.back().second = move(value);
        } else {
            history.emplace_back(timestamp, move(value));
        }
    }

    optional<string> get(string_view key, int timestamp) const {
        const auto found = histories.find(string(key));
        if (found == histories.end()) return nullopt;
        const auto& history = found->second;
        size_t low = 0;
        size_t high = history.size();
        while (low < high) {
            const size_t middle = low + (high - low) / 2;
            if (history[middle].first <= timestamp) low = middle + 1;
            else high = middle;
        }
        if (low == 0) return nullopt;
        return history[low - 1].second;
    }
};

int main() {
    TimeMap values;
    values.set("foo", "bar", 1);
    values.set("foo", "baz", 4);
    cout << *values.get("foo", 3) << ' ' << *values.get("foo", 4) << '\n'; // bar baz
    return 0;
}
