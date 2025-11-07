#include <iostream>
#include <string>
#include <cassert>
#include <dictionary/hash_table.hpp>

using namespace dictionary;

void test_hash_table_basic() {
    std::cout << "Testing hash table basic operations..." << std::endl;
    
    hash_table<std::string, int> table;
    
    // Test insert
    auto [it, inserted] = table.insert("key", 42);
    assert(inserted);
    assert(it->second == 42);
    
    // Test find
    auto found = table.find("key");
    assert(found != table.end());
    assert(found->second == 42);
    
    // Test duplicate keys
    auto [it2, inserted2] = table.insert("key", 100);
    assert(!inserted2);
    assert(it2->second == 42);
    
    // Test erase
    assert(table.erase("key") == 1);
    assert(table.find("key") == table.end());
    assert(table.erase("key") == 0);
    
    std::cout << "Hash table basic operations test PASSED" << std::endl;
}

void test_rehashing() {
    std::cout << "Testing hash table rehashing..." << std::endl;
    
    hash_table<int, std::string> table(4); // Small initial size
    
    // Insert enough elements to potentially trigger rehash
    for (int i = 0; i < 8; ++i) {
        table.insert(i, "value_" + std::to_string(i));
    }
    
    assert(table.size() == 8);
    
    // All elements should still be accessible
    for (int i = 0; i < 8; ++i) {
        assert(table.contains(i));
        auto it = table.find(i);
        assert(it->second == "value_" + std::to_string(i));
    }
    
    std::cout << "Rehashing test PASSED" << std::endl;
}

void test_load_factor() {
    std::cout << "Testing load factor..." << std::endl;
    
    hash_table<std::string, int> table(10);
    
    table.insert("a", 1);
    table.insert("b", 2);
    
    float expected_load = 2.0f / table.bucket_count();
    assert(table.load_factor() == expected_load);
    
    table.max_load_factor(0.5f);
    assert(table.max_load_factor() == 0.5f);
    
    std::cout << "Load factor test PASSED" << std::endl;
}

int main() {
    std::cout << "=== Running Hash Table Tests ===" << std::endl;
    
    try {
        test_hash_table_basic();
        test_rehashing();
        test_load_factor();
        
        std::cout << "\n=== ALL HASH TABLE TESTS PASSED ===" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed with exception: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "Test failed with unknown exception" << std::endl;
        return 1;
    }
}