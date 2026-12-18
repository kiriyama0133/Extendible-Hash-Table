#pragma once

#include <cstddef>
#include <memory>
#include <utility>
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
    std::size_t size() const noexcept {
        return size_;
    }

    bool empty() const noexcept {
        return size_ == 0;
    }

    template<typename K, typename V>
    EntryType* emplace_unchecked(K&& key, V&& value, std::size_t hash) {
        if (!head_) {
            head_ = std::make_unique<Page>();
        }
        Page* page = head_.get();
        while (true) {
            if (!page->full()) {
                EntryType* entry = page->emplace(std::forward<K>(key), std::forward<V>(value), hash);
                if (entry != nullptr) {
                    ++size_;
                }
                return entry;
            }
            // if full
            if (page->next() == nullptr) {
                page->ensure_next();
            }
            page = page->next();
        }
    }

    EntryType* find(std::size_t hash, const Key& key) noexcept {
        for (Page* page = head_.get(); page != nullptr; page = page->next()) {
            if (EntryType* entry = page->find(hash, key)){
                return entry;
            }
        }
        return nullptr;
    }

    const EntryType* find(std::size_t hash, const Key& key) const noexcept {
        for (const Page* page = head_.get(); page != nullptr; page = page->next()) {
            if (EntryType* entry = page->find(hash, key)){
                return entry;
            }
        }
        return nullptr;
    }

    bool erase(std::size_t hash, const Key& key) {
        for (Page* page = head_.get(); page != nullptr; page = page->next()) {
            if (page->erase(hash, key)) {
                --size_;
                return true;
            }
        }
        return false;
    }

    template<typename Function>
    void for_each(Function&& function) {
        for (Page* page = head_.get(); page != nullptr; page = page->next()) {
            page->for_each(function);
        }
    }

    template<typename Function>
    void for_each(Function&& function) const {
        for (const Page* page = head_.get(); page != nullptr; page = page->next()) {
            page->for_each(function);
        }
    }

    Page* head() noexcept {
        return head_.get();
    }

    const Page* head() const noexcept {
        return head_.get();
    }


    template<typename Predicate>
    bool transfer_one_to(Bucket& destination, Predicate&& should_transfer) {
        // A bucket cannot transfer entries to itself.
        if (this == &destination || empty()) {
            return false;
        }
        // Find the first destination Page with free capacity.
        if (!destination.head_) {
            destination.head_ = std::make_unique<Page>();
        }
        Page* destination_page = destination.head_.get();
        for (Page* source_page = head_.get();
             source_page != nullptr;
             source_page = source_page->next()) {
            // Find a destination Page with free capacity.
            while (destination_page->full()) {
                if (destination_page->next() == nullptr) {
                    destination_page->ensure_next();
                }
                destination_page = destination_page->next();
            }
            // Try to transfer one matching Entry.
            if (source_page->transfer_one_to(*destination_page, should_transfer)) {
                --size_;
                ++destination.size_;
                return true;
            }
        }
        return false;
    }

private:
    std::unique_ptr<Page> head_;
    std::size_t size_ = 0;
};
}
