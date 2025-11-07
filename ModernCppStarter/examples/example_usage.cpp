#include <dictionary/dictionary.hpp>
#include <iostream>
#include <vector>

void basic_usage_example() {
    std::cout << "=== Basic Dictionary Usage ===" << std::endl;
    
    // Create a dictionary
    dictionary::dictionary<std::string, int> ages;
    
    // Insert values
    ages.insert("Alice", 25);
    ages.insert("Bob", 30);
    ages.insert("Charlie", 35);
    
    // Access values
    std::cout << "Alice's age: " << ages["Alice"] << std::endl;
    std::cout << "Bob's age: " << ages.at("Bob") << std::endl;
    
    // Modify values
    ages["Alice"] = 26;
    ages["David"] = 40; // Auto-insert
    
    // Iterate
    std::cout << "\nAll ages:" << std::endl;
    for (const auto& [name, age] : ages) {
        std::cout << name << ": " << age << std::endl;
    }
}

void advanced_usage_example() {
    std::cout << "\n=== Advanced Dictionary Usage ===" << std::endl;
    
    // Initialize with values
    dictionary::dictionary<std::string, std::string> config = {
        {"host", "localhost"},
        {"port", "8080"},
        {"timeout", "30"},
        {"debug", "true"}
    };
    
    // Use string representation
    std::cout << "Config: " << config.to_string() << std::endl;
    
    // Bulk operations
    std::vector<std::pair<std::string, std::string>> additional_settings = {
        {"database", "postgres"},
        {"cache_size", "1024"}
    };
    
    for (const auto& [key, value] : additional_settings) {
        config.insert(key, value);
    }
    
    std::cout << "Updated config size: " << config.size() << std::endl;
    
    // Find and conditional logic
    if (auto it = config.find("debug"); it != config.end()) {
        if (it->second == "true") {
            std::cout << "Debug mode is enabled" << std::endl;
        }
    }
}

int main() {
    basic_usage_example();
    advanced_usage_example();
    
    return 0;
}