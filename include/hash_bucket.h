#pragma once

#include <cstddef>
#include <forward_list>
#include <functional>
#include <utility>
#include <vector>

namespace hash_lab {

template <typename Key, typename Value, typename Hash = std::hash<Key>>
class HashBucket {
public:
    using Entry = std::pair<Key, Value>;
    using Bucket = std::forward_list<Entry>;

    explicit HashBucket(std::size_t bucket_count = 16, const Hash& hasher = Hash{})
        : buckets_(bucket_count > 0 ? bucket_count : 1), hasher_(hasher) {}

    bool insert_or_assign(const Key& key, const Value& value) {
        Bucket& bucket = buckets_[bucket_index(key)];
        for (auto& [k, v] : bucket) {
            if (k == key) {
                v = value;
                return false;
            }
        }
        bucket.emplace_front(key, value);
        ++size_;
        return true;
    }

    Value* find(const Key& key) {
        Bucket& bucket = buckets_[bucket_index(key)];
        for (auto& [k, v] : bucket) {
            if (k == key) {
                return &v;
            }
        }
        return nullptr;
    }

    const Value* find(const Key& key) const {
        const Bucket& bucket = buckets_[bucket_index(key)];
        for (const auto& [k, v] : bucket) {
            if (k == key) {
                return &v;
            }
        }
        return nullptr;
    }

    bool erase(const Key& key) {
        Bucket& bucket = buckets_[bucket_index(key)];
        auto prev = bucket.before_begin();
        for (auto curr = bucket.begin(); curr != bucket.end(); ++curr) {
            if (curr->first == key) {
                bucket.erase_after(prev);
                --size_;
                return true;
            }
            prev = curr;
        }
        return false;
    }

    std::size_t size() const noexcept { return size_; }
    std::size_t bucket_count() const noexcept { return buckets_.size(); }
    bool empty() const noexcept { return size_ == 0; }

    double load_factor() const noexcept {
        return static_cast<double>(size_) / static_cast<double>(buckets_.size());
    }

private:
    std::size_t bucket_index(const Key& key) const {
        return hasher_(key) % buckets_.size();
    }

    std::vector<Bucket> buckets_;
    Hash hasher_;
    std::size_t size_ = 0;
};

}  // namespace hash_lab
