#pragma once
#include <iterator>
#include <list>
#include <vector>

namespace dictionary {

template<typename HashTable, bool IsConst>
class hash_table_iterator {
private:
    using table_type = std::conditional_t<IsConst, 
        const typename HashTable::table_type, 
        typename HashTable::table_type>;
    using bucket_iterator = std::conditional_t<IsConst, 
        typename HashTable::bucket_type::const_iterator,
        typename HashTable::bucket_type::iterator>;
    
    table_type* table_ = nullptr;
    size_t bucket_index_ = 0;
    bucket_iterator bucket_iter_{};
    
public:
    using iterator_category = std::forward_iterator_tag;
    using value_type = typename HashTable::value_type;  // 存储对等于 bucket 中的 pair<Key,Value>
    using difference_type = std::ptrdiff_t;
    using reference = std::conditional_t<IsConst, const value_type&, value_type&>;
    using pointer = std::add_pointer_t<std::remove_reference_t<reference>>;
    
    hash_table_iterator() = default;
    
    hash_table_iterator(HashTable* hash_table, size_t bucket_index, bucket_iterator bucket_iter)
        : table_(&hash_table->table_), bucket_index_(bucket_index), bucket_iter_(bucket_iter) {}

    hash_table_iterator(const HashTable* hash_table, size_t bucket_index, bucket_iterator bucket_iter)
        : table_(&hash_table->table_), bucket_index_(bucket_index), bucket_iter_(bucket_iter) {}
    
    // Allow conversion from iterator to const_iterator
    template<bool OtherConst, typename = std::enable_if_t<IsConst && !OtherConst>>
    hash_table_iterator(const hash_table_iterator<HashTable, OtherConst>& other)
        : table_(other.table_), bucket_index_(other.bucket_index_), bucket_iter_(other.bucket_iter_) {}
    
    // 返回对桶中元素的引用（对于 const/非 const 做正确类型）
    reference operator*() const {
        return *bucket_iter_;
    }

    pointer operator->() const {
        return std::addressof(*bucket_iter_);
    }
    
    hash_table_iterator& operator++() {
        if (bucket_index_ >= table_->size()) {
            return *this; // Already at end
        }
        
        ++bucket_iter_;
        
        // If we've reached the end of current bucket, find next non-empty bucket
        while (bucket_index_ < table_->size() && bucket_iter_ == (*table_)[bucket_index_].end()) {
            ++bucket_index_;
            if (bucket_index_ < table_->size()) {
                bucket_iter_ = (*table_)[bucket_index_].begin();
            } else {
                bucket_iter_ = {};
                break;
            }
        }
        
        return *this;
    }
    
    hash_table_iterator operator++(int) {
        auto temp = *this;
        ++(*this);
        return temp;
    }
    
    template<bool OtherConst>
    bool operator==(const hash_table_iterator<HashTable, OtherConst>& other) const {
        return bucket_index_ == other.bucket_index_ && bucket_iter_ == other.bucket_iter_;
    }
    
    template<bool OtherConst>
    bool operator!=(const hash_table_iterator<HashTable, OtherConst>& other) const {
        return !(*this == other);
    }
    
    // Friend declarations for access in different const contexts
    template<typename HT, bool IC>
    friend class hash_table_iterator;
};

} // namespace dictionary