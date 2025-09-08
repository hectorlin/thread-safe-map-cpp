#ifndef THREAD_SAFE_MAP_H
#define THREAD_SAFE_MAP_H

#include <map>
#include <mutex>
#include <shared_mutex>
#include <memory>
#include <optional>
#include <vector>
#include <chrono>
#include <type_traits>

/**
 * Thread-safe map implementation using C++11 features
 * Uses read-write lock for better performance with multiple readers
 */
template<typename Key, typename Value>
class ThreadSafeMap {
private:
    mutable std::shared_mutex mutex_;
    std::map<Key, Value> map_;

public:
    using key_type = Key;
    using mapped_type = Value;
    using value_type = std::pair<const Key, Value>;
    using size_type = typename std::map<Key, Value>::size_type;
    using iterator = typename std::map<Key, Value>::iterator;
    using const_iterator = typename std::map<Key, Value>::const_iterator;

    // Constructor
    ThreadSafeMap() = default;
    
    // Copy constructor
    ThreadSafeMap(const ThreadSafeMap& other) {
        std::unique_lock<std::shared_mutex> lock(other.mutex_);
        map_ = other.map_;
    }
    
    // Assignment operator
    ThreadSafeMap& operator=(const ThreadSafeMap& other) {
        if (this != &other) {
            std::unique_lock<std::shared_mutex> lock1(mutex_, std::defer_lock);
            std::unique_lock<std::shared_mutex> lock2(other.mutex_, std::defer_lock);
            std::lock(lock1, lock2);
            map_ = other.map_;
        }
        return *this;
    }

    // Move constructor
    ThreadSafeMap(ThreadSafeMap&& other) noexcept {
        std::unique_lock<std::shared_mutex> lock(other.mutex_);
        map_ = std::move(other.map_);
    }
    
    // Move assignment operator
    ThreadSafeMap& operator=(ThreadSafeMap&& other) noexcept {
        if (this != &other) {
            std::unique_lock<std::shared_mutex> lock1(mutex_, std::defer_lock);
            std::unique_lock<std::shared_mutex> lock2(other.mutex_, std::defer_lock);
            std::lock(lock1, lock2);
            map_ = std::move(other.map_);
        }
        return *this;
    }

    // Destructor
    ~ThreadSafeMap() = default;

    // Insert operations
    std::pair<iterator, bool> insert(const value_type& value) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        return map_.insert(value);
    }

    std::pair<iterator, bool> insert(value_type&& value) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        return map_.insert(std::move(value));
    }

    template<typename P>
    std::pair<iterator, bool> insert(P&& value) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        return map_.insert(std::forward<P>(value));
    }

    // Emplace operation
    template<typename... Args>
    std::pair<iterator, bool> emplace(Args&&... args) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        return map_.emplace(std::forward<Args>(args)...);
    }

    // Operator[] for access and insertion
    Value& operator[](const Key& key) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        return map_[key];
    }

    Value& operator[](Key&& key) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        return map_[std::move(key)];
    }

    // At method with bounds checking
    Value& at(const Key& key) {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        return map_.at(key);
    }

    const Value& at(const Key& key) const {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        return map_.at(key);
    }

    // Find operations
    iterator find(const Key& key) {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        return map_.find(key);
    }

    const_iterator find(const Key& key) const {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        return map_.find(key);
    }

    // Safe find that returns optional
    std::optional<Value> safe_find(const Key& key) const {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        auto it = map_.find(key);
        if (it != map_.end()) {
            return it->second;
        }
        return std::nullopt;
    }

    // Count operation
    size_type count(const Key& key) const {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        return map_.count(key);
    }

    // Contains operation (C++20 style, but implemented for C++11)
    bool contains(const Key& key) const {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        return map_.find(key) != map_.end();
    }

    // Erase operations
    size_type erase(const Key& key) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        return map_.erase(key);
    }

    iterator erase(const_iterator pos) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        return map_.erase(pos);
    }

    iterator erase(const_iterator first, const_iterator last) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        return map_.erase(first, last);
    }

    // Clear operation
    void clear() {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        map_.clear();
    }

    // Size operations
    bool empty() const {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        return map_.empty();
    }

    size_type size() const {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        return map_.size();
    }

    size_type max_size() const {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        return map_.max_size();
    }

    // Iterator operations (note: these are not thread-safe for external use)
    iterator begin() {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        return map_.begin();
    }

    const_iterator begin() const {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        return map_.begin();
    }

    const_iterator cbegin() const {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        return map_.cbegin();
    }

    iterator end() {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        return map_.end();
    }

    const_iterator end() const {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        return map_.end();
    }

    const_iterator cend() const {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        return map_.cend();
    }

    // Swap operation
    void swap(ThreadSafeMap& other) {
        if (this != &other) {
            std::unique_lock<std::shared_mutex> lock1(mutex_, std::defer_lock);
            std::unique_lock<std::shared_mutex> lock2(other.mutex_, std::defer_lock);
            std::lock(lock1, lock2);
            map_.swap(other.map_);
        }
    }

    // Thread-safe copy of entire map
    std::map<Key, Value> copy() const {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        return map_;
    }

    // Thread-safe for_each operation
    template<typename Function>
    void for_each(Function func) const {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        for (const auto& pair : map_) {
            func(pair);
        }
    }

    // Thread-safe transform operation
    template<typename Function>
    auto transform(Function func) const -> std::vector<decltype(func(std::declval<value_type>()))> {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        std::vector<decltype(func(std::declval<value_type>()))> result;
        result.reserve(map_.size());
        for (const auto& pair : map_) {
            result.push_back(func(pair));
        }
        return result;
    }

    // ==================== UPDATING FUNCTIONS ====================

    // Update existing value or insert if not exists
    template<typename UpdateFunction>
    bool update_or_insert(const Key& key, UpdateFunction update_func) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        auto it = map_.find(key);
        if (it != map_.end()) {
            update_func(it->second);
            return true; // Updated existing
        } else {
            Value new_value{};
            update_func(new_value);
            map_.emplace(key, std::move(new_value));
            return false; // Inserted new
        }
    }

    // Update existing value or insert with default value
    template<typename UpdateFunction>
    bool update_or_insert_default(const Key& key, const Value& default_value, UpdateFunction update_func) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        auto it = map_.find(key);
        if (it != map_.end()) {
            update_func(it->second);
            return true; // Updated existing
        } else {
            Value new_value = default_value;
            update_func(new_value);
            map_.emplace(key, std::move(new_value));
            return false; // Inserted new
        }
    }

    // Update existing value, return false if key doesn't exist
    template<typename UpdateFunction>
    bool update_if_exists(const Key& key, UpdateFunction update_func) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        auto it = map_.find(key);
        if (it != map_.end()) {
            update_func(it->second);
            return true; // Updated
        }
        return false; // Key not found
    }

    // Atomic update: update value and return old value
    template<typename UpdateFunction>
    std::optional<Value> atomic_update(const Key& key, UpdateFunction update_func) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        auto it = map_.find(key);
        if (it != map_.end()) {
            Value old_value = it->second;
            update_func(it->second);
            return old_value;
        }
        return std::nullopt; // Key not found
    }

    // Atomic update or insert: update existing or insert new value
    template<typename UpdateFunction>
    std::optional<Value> atomic_update_or_insert(const Key& key, const Value& default_value, UpdateFunction update_func) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        auto it = map_.find(key);
        if (it != map_.end()) {
            Value old_value = it->second;
            update_func(it->second);
            return old_value;
        } else {
            Value new_value = default_value;
            update_func(new_value);
            map_.emplace(key, std::move(new_value));
            return std::nullopt; // Inserted new
        }
    }

    // Conditional update: update only if condition is met
    template<typename ConditionFunction, typename UpdateFunction>
    bool conditional_update(const Key& key, ConditionFunction condition_func, UpdateFunction update_func) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        auto it = map_.find(key);
        if (it != map_.end() && condition_func(it->second)) {
            update_func(it->second);
            return true; // Updated
        }
        return false; // Not updated
    }

    // Safe update: update with exception safety
    template<typename UpdateFunction>
    bool safe_update(const Key& key, UpdateFunction update_func) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        auto it = map_.find(key);
        if (it != map_.end()) {
            try {
                Value old_value = it->second;
                update_func(it->second);
                return true; // Updated successfully
            } catch (...) {
                // Exception occurred, value remains unchanged
                return false;
            }
        }
        return false; // Key not found
    }

    // Batch update: update multiple keys at once
    template<typename UpdateFunction>
    size_type batch_update(const std::vector<Key>& keys, UpdateFunction update_func) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        size_type updated_count = 0;
        for (const auto& key : keys) {
            auto it = map_.find(key);
            if (it != map_.end()) {
                update_func(it->second);
                ++updated_count;
            }
        }
        return updated_count;
    }

    // Batch update with key-value pairs
    template<typename UpdateFunction>
    size_type batch_update_pairs(const std::vector<std::pair<Key, Value>>& key_value_pairs, UpdateFunction update_func) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        size_type updated_count = 0;
        for (const auto& pair : key_value_pairs) {
            auto it = map_.find(pair.first);
            if (it != map_.end()) {
                update_func(it->second, pair.second);
                ++updated_count;
            }
        }
        return updated_count;
    }

    // Update with timeout (non-blocking if possible)
    template<typename UpdateFunction>
    bool update_with_timeout(const Key& key, UpdateFunction update_func, std::chrono::milliseconds timeout) {
        std::unique_lock<std::shared_mutex> lock(mutex_, timeout);
        if (!lock.owns_lock()) {
            return false; // Timeout occurred
        }
        
        auto it = map_.find(key);
        if (it != map_.end()) {
            update_func(it->second);
            return true; // Updated
        }
        return false; // Key not found
    }

    // Increment/decrement operations for numeric types
    template<typename T = Value>
    typename std::enable_if<std::is_arithmetic<T>::value, bool>::type
    increment(const Key& key, const T& amount = T(1)) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        auto it = map_.find(key);
        if (it != map_.end()) {
            it->second += amount;
            return true; // Updated
        }
        return false; // Key not found
    }

    template<typename T = Value>
    typename std::enable_if<std::is_arithmetic<T>::value, bool>::type
    decrement(const Key& key, const T& amount = T(1)) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        auto it = map_.find(key);
        if (it != map_.end()) {
            it->second -= amount;
            return true; // Updated
        }
        return false; // Key not found
    }

    // Multiply/divide operations for numeric types
    template<typename T = Value>
    typename std::enable_if<std::is_arithmetic<T>::value, bool>::type
    multiply(const Key& key, const T& factor) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        auto it = map_.find(key);
        if (it != map_.end()) {
            it->second *= factor;
            return true; // Updated
        }
        return false; // Key not found
    }

    template<typename T = Value>
    typename std::enable_if<std::is_arithmetic<T>::value, bool>::type
    divide(const Key& key, const T& divisor) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        auto it = map_.find(key);
        if (it != map_.end() && divisor != T(0)) {
            it->second /= divisor;
            return true; // Updated
        }
        return false; // Key not found or division by zero
    }

    // String concatenation for string types
    template<typename T = Value>
    typename std::enable_if<std::is_same<T, std::string>::value, bool>::type
    append(const Key& key, const std::string& suffix) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        auto it = map_.find(key);
        if (it != map_.end()) {
            it->second += suffix;
            return true; // Updated
        }
        return false; // Key not found
    }

    template<typename T = Value>
    typename std::enable_if<std::is_same<T, std::string>::value, bool>::type
    prepend(const Key& key, const std::string& prefix) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        auto it = map_.find(key);
        if (it != map_.end()) {
            it->second = prefix + it->second;
            return true; // Updated
        }
        return false; // Key not found
    }

    // Update with validation
    template<typename UpdateFunction, typename ValidationFunction>
    bool update_with_validation(const Key& key, UpdateFunction update_func, ValidationFunction validation_func) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        auto it = map_.find(key);
        if (it != map_.end()) {
            Value old_value = it->second;
            update_func(it->second);
            if (validation_func(it->second)) {
                return true; // Updated and validated
            } else {
                it->second = old_value; // Rollback
                return false; // Validation failed
            }
        }
        return false; // Key not found
    }

    // Get and update atomically
    template<typename UpdateFunction>
    std::optional<Value> get_and_update(const Key& key, UpdateFunction update_func) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        auto it = map_.find(key);
        if (it != map_.end()) {
            Value old_value = it->second;
            update_func(it->second);
            return old_value;
        }
        return std::nullopt; // Key not found
    }

    // Update and get atomically
    template<typename UpdateFunction>
    std::optional<Value> update_and_get(const Key& key, UpdateFunction update_func) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        auto it = map_.find(key);
        if (it != map_.end()) {
            update_func(it->second);
            return it->second;
        }
        return std::nullopt; // Key not found
    }

    // Update with retry mechanism
    template<typename UpdateFunction>
    bool update_with_retry(const Key& key, UpdateFunction update_func, int max_retries = 3) {
        for (int i = 0; i < max_retries; ++i) {
            std::unique_lock<std::shared_mutex> lock(mutex_);
            auto it = map_.find(key);
            if (it != map_.end()) {
                try {
                    update_func(it->second);
                    return true; // Updated successfully
                } catch (...) {
                    if (i == max_retries - 1) {
                        return false; // Failed after all retries
                    }
                    // Continue to next retry
                }
            } else {
                return false; // Key not found
            }
        }
        return false;
    }
};

// Non-member swap function
template<typename Key, typename Value>
void swap(ThreadSafeMap<Key, Value>& lhs, ThreadSafeMap<Key, Value>& rhs) {
    lhs.swap(rhs);
}

#endif // THREAD_SAFE_MAP_H
