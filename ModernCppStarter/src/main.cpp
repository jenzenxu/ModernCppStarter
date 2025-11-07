#include <dictionary/dictionary.hpp>
#include <iostream>
#include <string>

int main() {
    // Create a dictionary with string keys and values
    dictionary::dictionary<std::string, std::string> dict;
    
    // Insert some values
    dict.insert("name", "Alice");
    dict.insert("age", "30");
    dict.insert("city", "New York");
    dict.insert("country", "USA");
    
    // Access values
    std::cout << "Name: " << dict["name"] << std::endl;
    std::cout << "City: " << dict.at("city") << std::endl;
    
    // Modify values
    dict["age"] = "31";
    dict["occupation"] = "Engineer"; // Insert new key
    
    // Iterate through dictionary
    std::cout << "\nDictionary contents:" << std::endl;
    for (const auto& [key, value] : dict) {
        std::cout << key << ": " << value << std::endl;
    }
    
    // Check if key exists
    std::cout << "\nContains 'country': " << dict.contains("country") << std::endl;
    std::cout << "Contains 'email': " << dict.contains("email") << std::endl;
    
    // Remove a key
    dict.erase("country");
    std::cout << "\nAfter removing 'country', size: " << dict.size() << std::endl;
    
    // Use to_string method
    std::cout << "\nString representation: " << dict.to_string() << std::endl;
    
    // Dictionary statistics
    std::cout << "\nDictionary statistics:" << std::endl;
    std::cout << "Size: " << dict.size() << std::endl;
    std::cout << "Bucket count: " << dict.bucket_count() << std::endl;
    std::cout << "Load factor: " << dict.load_factor() << std::endl;
    
    return 0;
}