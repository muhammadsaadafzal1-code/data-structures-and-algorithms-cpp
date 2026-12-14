#pragma once

#include <cstddef>
#include <functional>
#include <list>
#include <string>
#include <utility>
#include <vector>

// Hash table from string keys to int values, using separate chaining.
// The table rehashes (doubles) when the load factor passes 0.75, which
// keeps average insert/lookup/delete at O(1).
class HashTable {
private:
    std::vector<std::list<std::pair<std::string, int>>> buckets;
    std::size_t count;

    std::size_t bucketIndex(const std::string& key) const {
        return std::hash<std::string>{}(key) % buckets.size();
    }

    void rehash() {
        std::vector<std::list<std::pair<std::string, int>>> old =
            std::move(buckets);
        buckets.assign(old.size() * 2, {});
        count = 0;
        for (const auto& bucket : old) {
            for (const auto& entry : bucket) put(entry.first, entry.second);
        }
    }

public:
    explicit HashTable(std::size_t initialBuckets = 8)
        : buckets(initialBuckets), count(0) {}

    void put(const std::string& key, int value) {
        auto& bucket = buckets[bucketIndex(key)];
        for (auto& entry : bucket) {
            if (entry.first == key) {
                entry.second = value;  // update existing key
                return;
            }
        }
        bucket.emplace_back(key, value);
        ++count;
        if (count > buckets.size() * 3 / 4) rehash();
    }

    bool get(const std::string& key, int& valueOut) const {
        const auto& bucket = buckets[bucketIndex(key)];
        for (const auto& entry : bucket) {
            if (entry.first == key) {
                valueOut = entry.second;
                return true;
            }
        }
        return false;
    }

    bool contains(const std::string& key) const {
        int ignored = 0;
        return get(key, ignored);
    }

    bool remove(const std::string& key) {
        auto& bucket = buckets[bucketIndex(key)];
        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            if (it->first == key) {
                bucket.erase(it);
                --count;
                return true;
            }
        }
        return false;
    }

    std::size_t size() const { return count; }
    std::size_t bucketCount() const { return buckets.size(); }
};
