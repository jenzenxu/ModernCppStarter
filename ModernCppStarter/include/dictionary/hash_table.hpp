#pragma once
#include "traits.hpp"
#include "iterator.hpp"
#include <vector>
#include <list>
#include <functional>
#include <stdexcept>
#include <utility>
#include <algorithm>

namespace dictionary {

template<typename Key, typename Value, typename Hash = hash_function<Key>>
class hash_table {
private:
    using bucket_type = std::list<std::pair<Key, Value>>;
    using table_type = std::vector<bucket_type>;
    
    table_type table_;
    Hash hasher_;
    size_t size_ = 0;
    float max_load_factor_ = 1.0f;
    
public:
    using key_type = Key;
    using mapped_type = Value;
    using value_type = std::pair<Key, Value>;
    using size_type = size_t;
    using difference_type = std::ptrdiff_t;
    using reference = value_type&;
    using const_reference = const value_type&;
    using iterator = hash_table_iterator<hash_table, false>;
    using const_iterator = hash_table_iterator<hash_table, true>;
    
    // 声明迭代器为友元
    friend class hash_table_iterator<hash_table, false>;
    friend class hash_table_iterator<hash_table, true>;
    
    explicit hash_table(size_t bucket_count = 16, const Hash& hasher = Hash())
        : table_(bucket_count), hasher_(hasher) {}
    
    // Element access - 简化版本
    Value& operator[](const Key& key) {
        auto it = find(key);
        if (it != end()) {
            return it->second;
        }
        return emplace(key, Value{}).first->second;
    }
    
    Value& operator[](Key&& key) {
        auto it = find(key);
        if (it != end()) {
            return it->second;
        }
        return emplace(std::move(key), Value{}).first->second;
    }
    
    Value& at(const Key& key) {
        auto it = find(key);
        if (it == end()) {
            throw std::out_of_range("Key not found in dictionary");
        }
        return it->second;
    }
    
    const Value& at(const Key& key) const {
        auto it = find(key);
        if (it == end()) {
            throw std::out_of_range("Key not found in dictionary");
        }
        return it->second;
    }
    
    // Modifiers
    std::pair<iterator, bool> insert(const Key& key, const Value& value) {
        return emplace(key, value);
    }
    
    std::pair<iterator, bool> insert(Key&& key, Value&& value) {
        return emplace(std::move(key), std::move(value));
    }
    
    template<typename K, typename V>
    std::pair<iterator, bool> emplace(K&& key, V&& value) {
        check_load_factor();
        
        size_t index = hasher_(key) % table_.size();
        auto& bucket = table_[index];
        
        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            if (it->first == key) {
                return {iterator(this, index, it), false};
            }
        }
        
        bucket.emplace_back(std::forward<K>(key), std::forward<V>(value));
        ++size_;
        return {iterator(this, index, --bucket.end()), true};
    }
    
    size_type erase(const Key& key) {
        size_t index = hasher_(key) % table_.size();
        auto& bucket = table_[index];
        
        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            if (it->first == key) {
                bucket.erase(it);
                --size_;
                return 1;
            }
        }
        return 0;
    }
    
    void clear() {
        for (auto& bucket : table_) {
            bucket.clear();
        }
        size_ = 0;
    }
    
    // Lookup
    iterator find(const Key& key) {
        size_t index = hasher_(key) % table_.size();
        auto& bucket = table_[index];
        
        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            if (it->first == key) {
                return iterator(this, index, it);
            }
        }
        return end();
    }
    
    const_iterator find(const Key& key) const {
        size_t index = hasher_(key) % table_.size();
        const auto& bucket = table_[index];
        
        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            if (it->first == key) {
                return const_iterator(this, index, it);
            }
        }
        return end();
    }
    
    bool contains(const Key& key) const {
        return find(key) != end();
    }
    
    // Capacity
    bool empty() const { return size_ == 0; }
    size_type size() const { return size_; }
    size_type bucket_count() const { return table_.size(); }
    
    // Hash policy
    float load_factor() const {
        return static_cast<float>(size_) / table_.size();
    }
    
    float max_load_factor() const { return max_load_factor_; }
    void max_load_factor(float ml) { max_load_factor_ = ml; }
    
    void rehash(size_t count) {
        table_type new_table(std::max(count, size_t(1)));
        for (auto& bucket : table_) {
            for (auto& pair : bucket) {
                size_t index = hasher_(pair.first) % new_table.size();
                new_table[index].push_back(std::move(pair));
            }
        }
        table_ = std::move(new_table);
    }
    
    // Iterators
    iterator begin() {
        for (size_t i = 0; i < table_.size(); ++i) {
            if (!table_[i].empty()) {
                return iterator(this, i, table_[i].begin());
            }
        }
        return end();
    }
    
    const_iterator begin() const {
        for (size_t i = 0; i < table_.size(); ++i) {
            if (!table_[i].empty()) {
                return const_iterator(this, i, table_[i].begin());
            }
        }
        return end();
    }
    
    iterator end() {
        return iterator(this, table_.size(), typename bucket_type::iterator{});
    }
    
    const_iterator end() const {
        return const_iterator(this, table_.size(), typename bucket_type::const_iterator{});
    }
    
private:
    void check_load_factor() {
        if (load_factor() > max_load_factor_) {
            rehash(std::max(size_t(1), table_.size() * 2));
        }
    }
};

} // namespace dictionary