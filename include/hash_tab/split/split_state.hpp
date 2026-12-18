#pragma once

#include <cstddef>
#include <cstdint>

namespace hashTab {

enum class SplitPhase : std::uint8_t {
    idle,
    preparing,
    migration,
    committing
};

struct SplitState {
    SplitPhase phase = SplitPhase::idle;

    std::size_t old_bucket_index = 0;
    std::size_t new_bucket_index = 0;

    std::size_t migrated_entries = 0;

    bool active() const noexcept {
        return phase != SplitPhase::idle;
    }
};

}
