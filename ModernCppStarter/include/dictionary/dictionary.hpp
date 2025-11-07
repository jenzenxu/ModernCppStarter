#pragma once
#include "hash_table.hpp"
#include <initializer_list>
#include <algorithm>
#include <sstream>
#include <fstream>

namespace dictionary {

template<typename Key = std::string, typename Value = std::string, typename Hash = hash_function<Key>>
class dictionary {
private:
    hash_table<Key, Value, Hash> table_;
    
public:
    using key_type = Key;
    using mapped_type = Value;
    using value_type = std::pair<const Key, Value>;
    using size_type = size_t;
    using iterator = typename hash_table<Key, Value, Hash>::iterator;
    using const_iterator = typename hash_table<Key, Value, Hash>::const_iterator;
    
    // Constructors
    dictionary() = default;
    
    explicit dictionary(size_t bucket_count, const Hash& hasher = Hash())
        : table_(bucket_count, hasher) {}
    
    dictionary(std::initializer_list<value_type> init, size_t bucket_count = 16, const Hash& hasher = Hash())
        : table_(bucket_count, hasher) {
        for (const auto& pair : init) {
            table_.insert(pair.first, pair.second);
        }
    }
    
    template<typename InputIt>
    dictionary(InputIt first, InputIt last, size_t bucket_count = 16, const Hash& hasher = Hash())
        : table_(bucket_count, hasher) {
        for (auto it = first; it != last; ++it) {
            table_.insert(it->first, it->second);
        }
    }
    
    // Element access
    Value& operator[](const Key& key) {
        return table_[key];
    }
    
    Value& operator[](Key&& key) {
        return table_[std::move(key)];
    }
    
    Value& at(const Key& key) {
        return table_.at(key);
    }
    
    const Value& at(const Key& key) const {
        return table_.at(key);
    }
    
    // Modifiers
    std::pair<iterator, bool> insert(const value_type& value) {
        return table_.insert(value.first, value.second);
    }
    
    std::pair<iterator, bool> insert(value_type&& value) {
        return table_.insert(std::move(value.first), std::move(value.second));
    }

    // Convenience overloads to insert by key and value separately
    std::pair<iterator, bool> insert(const Key& key, const Value& value) {
        return table_.insert(key, value);
    }

    std::pair<iterator, bool> insert(Key&& key, Value&& value) {
        return table_.insert(std::move(key), std::move(value));
    }
    
    template<typename K, typename V>
    std::pair<iterator, bool> emplace(K&& key, V&& value) {
        return table_.emplace(std::forward<K>(key), std::forward<V>(value));
    }
    
    size_type erase(const Key& key) {
        return table_.erase(key);
    }
    
    void clear() {
        table_.clear();
    }
    
    // Lookup
    iterator find(const Key& key) {
        return table_.find(key);
    }
    
    const_iterator find(const Key& key) const {
        return table_.find(key);
    }
    
    bool contains(const Key& key) const {
        return table_.contains(key);
    }
    
    // Capacity
    bool empty() const { return table_.empty(); }
    size_type size() const { return table_.size(); }
    size_type bucket_count() const { return table_.bucket_count(); }
    
    // Hash policy
    float load_factor() const { return table_.load_factor(); }
    float max_load_factor() const { return table_.max_load_factor(); }
    void max_load_factor(float ml) { table_.max_load_factor(ml); }
    void rehash(size_t count) { table_.rehash(count); }
    
    // Iterators
    iterator begin() { return table_.begin(); }
    const_iterator begin() const { return table_.begin(); }
    iterator end() { return table_.end(); }
    const_iterator end() const { return table_.end(); }
    
    // Utility methods
    std::string to_string() const {
        std::ostringstream oss;
        oss << "{";
        bool first = true;
        for (const auto& [key, value] : *this) {
            if (!first) {
                oss << ", ";
            }
            oss << key << ": " << value;
            first = false;
        }
        oss << "}";
        return oss.str();
    }
    
    // 简化的文件操作 - 只在 Key 和 Value 都是 std::string 时可用
    template<typename K = Key, typename V = Value, typename = std::enable_if_t<is_string_v<K> && is_string_v<V>, int>>
    bool save_to_file(const std::string& filename) const {
        // 简单的实现，只处理字符串类型
        std::ofstream file(filename);
        if (!file.is_open()) return false;

        for (const auto& [key, value] : *this) {
            file << key << ":" << value << "\n";
        }
        return true;
    }

    template<typename K = Key, typename V = Value, typename = std::enable_if_t<is_string_v<K> && is_string_v<V>, int>>
    bool load_from_file(const std::string& filename) {
        // 简单的实现，只处理字符串类型
        std::ifstream file(filename);
        if (!file.is_open()) return false;

        clear();
        std::string line;
        while (std::getline(file, line)) {
            size_t pos = line.find(':');
            if (pos != std::string::npos) {
                std::string key = line.substr(0, pos);
                std::string value = line.substr(pos + 1);
                // 直接调用 insert 方法
                table_.insert(key, value);
            }
        }
        return true;
    }
};

// Non-member functions
template<typename Key, typename Value, typename Hash>
void swap(dictionary<Key, Value, Hash>& lhs, dictionary<Key, Value, Hash>& rhs) {
    auto temp = std::move(lhs);
    lhs = std::move(rhs);
    rhs = std::move(temp);
}

template<typename Key, typename Value, typename Hash>
bool operator==(const dictionary<Key, Value, Hash>& lhs, const dictionary<Key, Value, Hash>& rhs) {
    if (lhs.size() != rhs.size()) return false;
    
    for (const auto& [key, value] : lhs) {
        auto it = rhs.find(key);
        if (it == rhs.end() || it->second != value) {
            return false;
        }
    }
    return true;
}

template<typename Key, typename Value, typename Hash>
bool operator!=(const dictionary<Key, Value, Hash>& lhs, const dictionary<Key, Value, Hash>& rhs) {
    return !(lhs == rhs);
}

} // namespace dictionary