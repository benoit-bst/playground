/*
Goal: Support insertion, removal, and uniform random selection of distinct ints.
Example: insert(10) -> true; insert(10) -> false; insert(20) -> true;
         erase(10) -> true; get_random() -> 20.

What this container is:
  A set with random access to its members. An ordinary hash set supports
  membership efficiently, but advancing to an arbitrary element is not O(1).

Operations and complexity:
  insert(value), erase(value), contains(value): expected O(1); insertion is
    amortized because vector growth and hash-table rehashing may take O(n).
  get_random(), size(), empty(): O(1), with expected O(1) random sampling.
  Worst-case hashing can be O(n). Storage: O(n).

Invariants and implementation:
  A dense vector stores every member once; a hash map records each vector index.
  Remove by moving the last member into the erased slot, updating its index,
  and popping the vector. This deliberately does NOT preserve element order.
  Sample a uniform index with uniform_int_distribution (not rng() % size).

Contract and pitfalls:
  Duplicates do not change the set. Empty get_random() returns nullopt.
  A caller-supplied seed makes tests reproducible within a standard-library
  implementation; the default seed comes from random_device.
  Each current member has equal selection probability. This is NOT a
  cryptographically secure random generator. Values are returned by copy.

When to use / STL alternative:
  Random sampling from a frequently changing collection. unordered_set alone
  lacks indexed access; vector alone needs O(n) searches for arbitrary removal.
  Follow-up: allow duplicates by mapping each value to a set of indices.

Compile (from this directory): g++ -std=c++20 randomized_set.cc -o /tmp/randomized_set
Run: /tmp/randomized_set
*/
#include <bits/stdc++.h>
using namespace std;

class RandomizedSet {
    vector<int> values;
    unordered_map<int, size_t> positions;
    mt19937 generator;

public:
    explicit RandomizedSet(uint32_t seed = random_device{}()) : generator(seed) {}

    size_t size() const { return values.size(); }
    bool empty() const { return values.empty(); }
    bool contains(int value) const { return positions.contains(value); }

    bool insert(int value) {
        if (contains(value)) return false;
        values.push_back(value);
        try {
            positions.emplace(value, values.size() - 1);
        } catch (...) {
            values.pop_back();
            throw;
        }
        return true;
    }

    bool erase(int value) {
        const auto found = positions.find(value);
        if (found == positions.end()) return false;
        const size_t index = found->second;
        const int last = values.back();
        values[index] = last;
        positions.find(last)->second = index;
        values.pop_back();
        positions.erase(found);
        return true;
    }

    optional<int> get_random() {
        if (empty()) return nullopt;
        uniform_int_distribution<size_t> choose(0, values.size() - 1);
        return values[choose(generator)];
    }
};

int main() {
    RandomizedSet values(42);
    values.insert(10);
    values.insert(20);
    values.erase(10);
    cout << *values.get_random() << '\n'; // 20
    return 0;
}
