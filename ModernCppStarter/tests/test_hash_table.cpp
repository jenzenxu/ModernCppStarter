#include <iostream>
#include <cassert>
#include <dictionary/hash_table.hpp>

int main() {
    try {
        dictionary::hash_table<int, int> ht(8);

        // emplace / insert
        ht.emplace(1, 10);
        ht.insert(2, 20);

        if (ht.size() != 2) { std::cerr << "hash_table size expected 2\n"; return 1; }

        // operator[]
        ht[3] = 30;
        if (ht.at(3) != 30) { std::cerr << "at(3) mismatch\n"; return 1; }

        // find and contains
        if (!ht.contains(2)) { std::cerr << "contains(2) failed\n"; return 1; }

        // erase
        ht.erase(1);
        if (ht.contains(1)) { std::cerr << "erase(1) failed\n"; return 1; }

        // rehash and ensure values remain
        ht.rehash(16);
        if (!ht.contains(2) || !ht.contains(3)) { std::cerr << "rehash lost entries\n"; return 1; }

    } catch (const std::exception& e) {
        std::cerr << "exception: " << e.what() << "\n";
        return 1;
    }

    std::cout << "test_hash_table: PASS\n";
    return 0;
}
