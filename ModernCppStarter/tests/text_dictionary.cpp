#include <iostream>
#include <string>
#include <cassert>
#include <dictionary/dictionary.hpp>

using namespace dictionary;

void test_basic_operations() {
    std::cout << "Testing basic dictionary operations..." << std::endl;
    
    dictionary<std::string, int> dict;
    
    // Test insert
    auto [it1, inserted1] = dict.insert("one", 1);
    assert(inserted1);
    assert(it1->second == 1);
    
    auto [it2, inserted2] = dict.insert("two", 2);
    assert(inserted2);
    assert(it2->second == 2);
    
    // Test size
    assert(dict.size() == 2);
    assert(!dict.empty());
    
    // Test duplicate insertion
    auto [it3, inserted3] = dict.insert("one", 100);
    assert(!inserted3);
    assert(it3->second == 1);
    
    // Test subscript operator
    dict["three"] = 3;
    assert(dict["three"] == 3);
    
    // Test find and contains
    assert(dict.find("one") != dict.end());
    assert(dict.find("nonexistent") == dict.end());
    assert(dict.contains("two"));
    assert(!dict.contains("nonexistent"));
    
    // Test erase
    assert(dict.erase("one") == 1);
    assert(!dict.contains("one"));
    assert(dict.erase("one") == 0);
    
    std::cout << "Basic operations test PASSED" << std::endl;
}

void test_iteration() {
    std::cout << "Testing dictionary iteration..." << std::endl;
    
    dictionary<std::string, int> dict = {
        {"a", 1},
        {"b", 2},
        {"c", 3}
    };
    
    int sum = 0;
    int count = 0;
    
    for (const auto& [key, value] : dict) {
        sum += value;
        count++;
    }
    
    assert(count == 3);
    assert(sum == 6);
    
    std::cout << "Iteration test PASSED" << std::endl;
}

void test_initializer_list() {
    std::cout << "Testing initializer list..." << std::endl;
    
    dictionary<std::string, double> dict = {
        {"pi", 3.14159},
        {"e", 2.71828},
        {"sqrt2", 1.41421}
    };
    
    assert(dict.size() == 3);
    assert(dict.contains("pi"));
    assert(dict["pi"] > 3.14);
    
    std::cout << "Initializer list test PASSED" << std::endl;
}

int main() {
    std::cout << "=== Running Dictionary Tests ===" << std::endl;
    
    try {
        test_basic_operations();
        test_iteration();
        test_initializer_list();
        
        std::cout << "\n=== ALL TESTS PASSED ===" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed with exception: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "Test failed with unknown exception" << std::endl;
        return 1;
    }
}