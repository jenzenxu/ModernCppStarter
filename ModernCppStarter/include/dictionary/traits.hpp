#pragma once
#include <type_traits>
#include <string>
#include <utility>
#include <algorithm>
#include <functional>

namespace dictionary {

// 主模板 - 适用于所有类型
template<typename Key>
struct hash_function {
    size_t operator()(const Key& key) const {
        return std::hash<Key>{}(key);
    }
};

// 特化 for std::string with case-insensitive option
template<>
struct hash_function<std::string> {
    bool case_sensitive = true;
    
    explicit hash_function(bool case_sensitive = true) : case_sensitive(case_sensitive) {}
    
    size_t operator()(const std::string& key) const {
        if (case_sensitive) {
            return std::hash<std::string>{}(key);
        } else {
            std::string lower_key = key;
            std::transform(lower_key.begin(), lower_key.end(), lower_key.begin(), 
                          [](unsigned char c) { return std::tolower(c); });
            return std::hash<std::string>{}(lower_key);
        }
    }
};

// 类型特征
template<typename T>
struct is_string : std::false_type {};

template<>
struct is_string<std::string> : std::true_type {};

template<>
struct is_string<const std::string> : std::true_type {};

template<>
struct is_string<std::string&> : std::true_type {};

template<>
struct is_string<const std::string&> : std::true_type {};

template<typename T>
inline constexpr bool is_string_v = is_string<T>::value;

template<typename T, typename U>
struct is_same_decay : std::is_same<std::decay_t<T>, std::decay_t<U>> {};

template<typename T, typename U>
inline constexpr bool is_same_decay_v = is_same_decay<T, U>::value;

template<typename T>
using enable_if_string_t = std::enable_if_t<is_string_v<T>, bool>;

template<typename T, typename U>
using enable_if_same_decay_t = std::enable_if_t<is_same_decay_v<T, U>, bool>;

} // namespace dictionary