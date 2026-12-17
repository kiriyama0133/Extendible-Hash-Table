#pragma once

#include <sys/stat.h>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
namespace hashTab {
    enum class SplitPhase : std::uint8_t {
        idle, // no split
        preparing, // prepare to create a new bucket
        migration, // migtrating elements
        committing // commit the result of spliting
    };

    struct LinearHashState {
        std::size_t base_bucket_count = 16;
        std::size_t level = 0;
        std::size_t split_pointer = 0;
        std::size_t bucket_count = 16;
        SplitPhase split_phase = SplitPhase::idle;
        std::size_t split_old_bucket = 0;
        std::size_t split_new_bucket = 0;
        std::size_t migrated_entries = 0;
        double max_load_factor = 0.75;

        bool is_splitting() const noexcept {
            return split_phase != SplitPhase::idle;
        }

        std::size_t round_bucket_count() const {
            return checked_round_bucket_count();
        }

        std::size_t bucket_index(std::size_t hash) const {
            const std::size_t modulus = round_bucket_count();
            std::size_t index = hash % modulus;
            if (index < split_pointer) {
                index = hash % checked_double(modulus);
            }
            return index;
        }

        bool should_expand(std::size_t element_count) const noexcept {
            return  (static_cast<double>(element_count) / static_cast<double>(bucket_count))
                > max_load_factor;
        }

        private:
            // according to level now, count linear hashtable's count of bucket this round
            std::size_t checked_round_bucket_count() const {
                if (level >= std::numeric_limits<std::size_t>::digits) {
                    throw std::overflow_error("LinerHashState level overflow");
                }
                if (base_bucket_count == 0
                    ||base_bucket_count > (std::numeric_limits<std::size_t>::max() >> level)) {
                        throw std::overflow_error("LinearHashState bucket const overflow");
                    }
                return base_bucket_count << level;
            }

            static std::size_t checked_double(std::size_t value) {
                if (value > std::numeric_limits<std::size_t>::max() / 2) {
                    throw std::overflow_error("LinearHashState modules overflow");
                }
                return value * 2;
            }
    };
}
