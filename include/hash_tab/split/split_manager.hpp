#pragma once

#include <cerrno>
#include <cstddef>
#include <stdexcept>
#include "hash_tab/core/linear_hash_state.hpp"

namespace hashTab {

template<typename LinearState,
         typename SplitStateType,
         typename BucketContainer>
class SplitManager {
public:
    using BucketType = typename BucketContainer::value_type;

    SplitManager(
        LinearState& linear_state,
        SplitStateType& split_state,
        BucketContainer& buckets,
        std::size_t migration_budget = 8
    )
        : linear_state_(linear_state),
          split_state_(split_state),
          buckets_(buckets),
          migration_budget_(migration_budget)
    {
        if (migration_budget_ == 0) {
            throw std::invalid_argument(
                "migration_budget must be greater than zero"
            );
        }
    }

    bool is_splitting() const noexcept {
        return split_state_.active();
    }

    // start a new bucket split
    bool begin_split() {
        if (is_splitting()) {
            return false;
        }
        const std::size_t modulus = linear_state_.round_bucket_count();
        if (linear_state_.split_pointer >= modulus) {
            throw std::logic_error("Invalid split_pointer");
        }
        if (linear_state_.bucket_count !=
            modulus + linear_state_.split_pointer) {
            throw std::logic_error("Inconsistent bucket_count");
        }
        if (buckets_.size() != linear_state_.bucket_count) {
            throw std::logic_error("Bucket container size mismatch");
        }
        // The bucket to split is the current split pointer.
        const std::size_t old_index = linear_state_.split_pointer;
        // The new bucket is old_index + modulus.
        if (old_index >
            std::numeric_limits<std::size_t>::max() - modulus) {
            throw std::overflow_error("New bucket index overflow");
        }
        const std::size_t new_index = old_index + modulus;
        // Create the new bucket first.
        buckets_.emplace_back();
        // Only publish the split state after bucket creation succeeds.
        split_state_.old_bucket_index = old_index;
        split_state_.new_bucket_index = new_index;
        split_state_.migrated_entries = 0;
        split_state_.phase = SplitPhase::migration;
        return true;
    }

    // Commit a split after all entries have been migrated.
    bool commit_split() {
            if (split_state_.phase != SplitPhase::migration) {
                return false;
            }

            const std::size_t modulus = linear_state_.round_bucket_count();
            // Make sure this is the split currently expected by
            // the committed linear hashing state.
            if (split_state_.old_bucket_index != linear_state_.split_pointer
                ||split_state_.new_bucket_index != split_state_.old_bucket_index + modulus) {
                throw std::logic_error("Split state mismatch");
            }

            if (buckets_.size() != linear_state_.bucket_count + 1) {
                throw std::logic_error("Unexpected bucket container size");
            }

            // Calculate the next committed state before modifying it.
            const std::size_t next_split_pointer =
                linear_state_.split_pointer + 1;

            if (next_split_pointer == modulus) {
                // The current round is complete.
                const std::size_t next_level =
                    linear_state_.level + 1;

                if (next_level >=std::numeric_limits<std::size_t>::digits) {
                    throw std::overflow_error("Linear hashing level overflow");
                }

                if (linear_state_.base_bucket_count > (std::numeric_limits<std::size_t>::max() >> next_level)) {
                    throw std::overflow_error("Bucket count overflow");
                }

                const std::size_t next_modulus = linear_state_.base_bucket_count << next_level;

                linear_state_.level = next_level;
                linear_state_.split_pointer = 0;
                linear_state_.bucket_count = next_modulus;
            } else {
                linear_state_.split_pointer = next_split_pointer;
                ++linear_state_.bucket_count;
            }

            // Reset the temporary split state.
            split_state_ = SplitStateType{};

            return true;
        }

private:
    LinearState& linear_state_;
    SplitStateType& split_state_;
    BucketContainer& buckets_;

    std::size_t migration_budget_;
};

}
