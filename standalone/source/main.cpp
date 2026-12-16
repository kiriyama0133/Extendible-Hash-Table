#include "hash_bucket.h"
#include <iostream>
#include <string.h>

auto main(int argc, char** argv) -> int {
    hash_lab::HashBucket<std::string, int> table(4);

    table.insert_or_assign("apple", 10);
    table.insert_or_assign("banana", 20);
    table.insert_or_assign("cherry", 30);
    table.insert_or_assign("date", 40);
    table.insert_or_assign("elderberry", 50);

    // overleap
    table.insert_or_assign("banana", 25);

    if (int* val = table.find("banana"); val != nullptr) {
        std::cout << "banana = " << *val << "\n";
      }

    table.erase("apple");
      std::cout << "apple exists after erase? "
                << (table.find("apple") != nullptr ? "yes" : "no") << "\n";

    std::cout << "size = " << table.size()
                << ", buckets = " << table.bucket_count()
                << ", load_factor = " << table.load_factor() << "\n";

    return 0;
}
