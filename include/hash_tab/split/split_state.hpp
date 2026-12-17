#pragma once

#include <cstddef>
namespace hashTab {
    struct SpliteState {
    public:
        bool active = false;
        std::size_t old_bucket_index = 0;
        std::size_t new_bucket_index = 0;
        std::size_t migrated_entries = 0;
    };
}
