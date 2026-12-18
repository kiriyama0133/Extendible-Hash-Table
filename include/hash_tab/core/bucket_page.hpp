#pragma once

#include <array>
#include <cstddef>
#include <memory>
#include <optional>
#include <type_traits>
#include <utility>
namespace hashTab {
    template <typename Key, typename Value>
    struct Entry {
        Key key;
        Value value;
        std::size_t hash;

        template <typename K, typename V,
                typename = std::enable_if_t<!std::is_same_v<std::decay_t<K>, Entry>
                    && !std::is_same_v<std::decay_t<V>, Entry>>>
        Entry(K&& k, V&& v, std::size_t h)
            : key(std::forward<K>(k)),
              value(std::forward<V>(v)),
              hash(h) {}
    };

    // TODO: insert up to 8 Entries
    // solve empty slot when inserting entry
    // find entry with hash and key
    // free the slot when delete entry
    // manager the next overflow page
    template <typename Key, typename Value, std::size_t Capacity = 8>
    class BucketPage {
    public:
        using EntryType = Entry<Key, Value>;
        static_assert(Capacity > 0, "BucketPage Capacity must be greater than 0");
        std::size_t size() const noexcept {
            return size_;
        }
        bool full() const noexcept {
            return size_ == Capacity;
        }
        bool empty() const noexcept {
            return size_ == 0;
        }
        static constexpr std::size_t capacity() noexcept {
            return Capacity;
        }
    public:
        template<typename K, typename V>
        EntryType* emplace(K&& key, V&& value, std::size_t hash) {
            if (full()) {
                return nullptr;
            }
            for (auto& slot : entries_) {
                if (!slot.has_value()) {
                    slot.emplace(std::forward<K>(key), std::forward<V>(value), hash);
                    ++size_;
                    return std::addressof(*slot);
                }
            }
            return nullptr;
        }

        EntryType* find(std::size_t hash, const Key& key) {
            for (auto& slot : entries_) {
                if (!slot.has_value()) {
                    continue;
                }
                EntryType& entry = *slot;
                if (entry.hash == hash && entry.key == key) {
                    return std::addressof(entry);
                }
            }
            return nullptr;
        }

        const EntryType* find(std::size_t hash, const Key& key) const {
            for (const auto& slot : entries_) {
                if (!slot.has_value()) {
                    continue;
                }
                const EntryType& entry = *slot;
                if (entry.hash == hash && entry.key == key) {
                    return std::addressof(entry);
                }
            }
            return nullptr;
        }

        bool erase(std::size_t hash, const Key& key) {
            for (auto& slot : entries_) {
                if (!slot.has_value()) {
                    continue;
                }
                EntryType& entry = *slot;
                if (entry.hash == hash && entry.key == key) {
                    slot.reset();
                    --size_;
                    return true;
                }
            }
            return false;
        }

        BucketPage* next() noexcept {
            return next_.get();
        }

        const BucketPage* next() const noexcept {
            return next_.get();
        }

        BucketPage& ensure_next() {
            if (!next_) {
                next_ = std::make_unique<BucketPage>();
            }
            return *next_;
        }

        template<typename Function>
        void for_each(Function&& function) {
            for (auto& slot : entries_) {
                if (slot.has_value()) {
                    function(*slot);
                }
            }
        }

        template<typename Function>
        void for_each(Function&& function) const {
            for (const auto& slot : entries_) {
                if (slot.has_value()) {
                    function(*slot);
                }
            }
        }

        EntryType* emplace_entry(EntryType&& entry) {
                if (full()) {
                    return nullptr;
                }
                for (auto& slot : entries_) {
                    if (!slot) {
                        slot.emplace(std::move(entry));
                        ++size_;
                        return std::addressof(*slot);
                    }
                }
                return nullptr;
            }

    private:
        std::array<std::optional<EntryType>, Capacity> entries_ {}; // storage
        std::size_t size_ = 0; // count of Entry this page
        std::unique_ptr<BucketPage> next_; // next overflow page
    };

}
