#include <doctest/doctest.h>
#include "hash_tab/core/bucket.hpp"

TEST_CASE("Bucket insertion") {
    using MyBucket = hashTab::Bucket<int, int, 8>;

    MyBucket old_bucket;
    MyBucket new_bucket;

    CHECK(old_bucket.emplace_unchecked(10, 100, 10) != nullptr);
    CHECK(old_bucket.emplace_unchecked(17, 170, 17) != nullptr);
    CHECK(old_bucket.emplace_unchecked(25, 250, 25) != nullptr);
    CHECK(old_bucket.emplace_unchecked(33, 330, 33) != nullptr);

    CHECK(old_bucket.size() == 4);
    CHECK(new_bucket.size() == 0);
}
