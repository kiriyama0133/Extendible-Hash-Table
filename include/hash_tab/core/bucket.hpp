#pragma once

#include <cstddef>
#include <memory>
#include "hash_tab/core/bucket_page.hpp"
namespace hashTab {
template<typename Key, typename Value, std::size_t Capacity = 8>
class Bucket {
public:
    using Page = BucketPage<Key, Value, Capacity>;
    using EntryType = Entry<Key, Value>;

    Bucket() = default;
    Bucket(const Bucket&) = delete; // ban copy-ctor
    Bucket& operator=(const Bucket&) = delete;

    Bucket(Bucket&&) noexcept = default;
    Bucket& operator=(Bucket&&) noexcept = default;
public:

private:
    std::unique_ptr<Page> head_;
    std::size_t size_ = 0;
};
}
