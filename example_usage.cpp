#include "thread_safe_map.h"
#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include <random>
#include <cassert>

// Example 1: Basic usage
void basic_usage_example() {
    std::cout << "=== Basic Usage Example ===" << std::endl;
    
    ThreadSafeMap<int, std::string> map;
    
    // Insert some values
    map.insert({1, "one"});
    map.insert({2, "two"});
    map.insert({3, "three"});
    
    // Access using operator[]
    map[4] = "four";
    
    // Find values
    auto it = map.find(2);
    if (it != map.end()) {
        std::cout << "Found: " << it->second << std::endl;
    }
    
    // Safe find with optional
    auto value = map.safe_find(3);
    if (value.has_value()) {
        std::cout << "Safe find result: " << value.value() << std::endl;
    }
    
    // Check if key exists
    std::cout << "Contains key 1: " << map.contains(1) << std::endl;
    std::cout << "Contains key 5: " << map.contains(5) << std::endl;
    
    // Size
    std::cout << "Map size: " << map.size() << std::endl;
    
    // Iterate through map
    std::cout << "Map contents: ";
    map.for_each([](const auto& pair) {
        std::cout << "{" << pair.first << ": " << pair.second << "} ";
    });
    std::cout << std::endl;
}

// Example 2: Multi-threaded access
void multi_threaded_example() {
    std::cout << "\n=== Multi-threaded Example ===" << std::endl;
    
    ThreadSafeMap<int, int> map;
    const int num_threads = 4;
    const int operations_per_thread = 1000;
    
    std::vector<std::thread> threads;
    
    // Writer threads
    for (int t = 0; t < num_threads / 2; ++t) {
        threads.emplace_back([&map, t, operations_per_thread]() {
            for (int i = 0; i < operations_per_thread; ++i) {
                int key = t * operations_per_thread + i;
                map[key] = key * 2;
            }
        });
    }
    
    // Reader threads
    for (int t = 0; t < num_threads / 2; ++t) {
        threads.emplace_back([&map, t, operations_per_thread]() {
            for (int i = 0; i < operations_per_thread; ++i) {
                int key = t * operations_per_thread + i;
                auto value = map.safe_find(key);
                // In a real application, you would use the value here
                (void)value; // Suppress unused variable warning
            }
        });
    }
    
    // Wait for all threads to complete
    for (auto& thread : threads) {
        thread.join();
    }
    
    std::cout << "Final map size: " << map.size() << std::endl;
}

// Example 3: Performance comparison
void performance_example() {
    std::cout << "\n=== Performance Example ===" << std::endl;
    
    const int num_operations = 100000;
    ThreadSafeMap<int, int> map;
    
    // Fill the map
    for (int i = 0; i < num_operations; ++i) {
        map[i] = i * 2;
    }
    
    // Measure read performance
    auto start = std::chrono::high_resolution_clock::now();
    
    std::vector<std::thread> readers;
    for (int t = 0; t < 4; ++t) {
        readers.emplace_back([&map, num_operations]() {
            for (int i = 0; i < num_operations; ++i) {
                auto value = map.safe_find(i % 1000);
                (void)value;
            }
        });
    }
    
    for (auto& reader : readers) {
        reader.join();
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    
    std::cout << "Read operations completed in: " << duration.count() << " ms" << std::endl;
}

// Example 4: Transform operation
void transform_example() {
    std::cout << "\n=== Transform Example ===" << std::endl;
    
    ThreadSafeMap<std::string, int> map;
    map["apple"] = 5;
    map["banana"] = 3;
    map["cherry"] = 8;
    map["date"] = 2;
    
    // Transform to uppercase keys
    auto uppercase_keys = map.transform([](const auto& pair) {
        std::string upper_key = pair.first;
        std::transform(upper_key.begin(), upper_key.end(), upper_key.begin(), ::toupper);
        return std::make_pair(upper_key, pair.second);
    });
    
    std::cout << "Transformed keys: ";
    for (const auto& pair : uppercase_keys) {
        std::cout << "{" << pair.first << ": " << pair.second << "} ";
    }
    std::cout << std::endl;
}

// Example 5: Copy and move operations
void copy_move_example() {
    std::cout << "\n=== Copy and Move Example ===" << std::endl;
    
    ThreadSafeMap<int, std::string> original;
    original[1] = "one";
    original[2] = "two";
    original[3] = "three";
    
    // Copy constructor
    ThreadSafeMap<int, std::string> copied(original);
    std::cout << "Copied map size: " << copied.size() << std::endl;
    
    // Move constructor
    ThreadSafeMap<int, std::string> moved(std::move(original));
    std::cout << "Moved map size: " << moved.size() << std::endl;
    std::cout << "Original map size after move: " << original.size() << std::endl;
    
    // Assignment
    ThreadSafeMap<int, std::string> assigned;
    assigned = copied;
    std::cout << "Assigned map size: " << assigned.size() << std::endl;
}

// Example 6: Error handling
void error_handling_example() {
    std::cout << "\n=== Error Handling Example ===" << std::endl;
    
    ThreadSafeMap<int, std::string> map;
    map[1] = "one";
    map[2] = "two";
    
    try {
        // This will throw std::out_of_range
        std::string value = map.at(3);
        std::cout << "Value at key 3: " << value << std::endl;
    } catch (const std::out_of_range& e) {
        std::cout << "Caught exception: " << e.what() << std::endl;
    }
    
    // Safe access using safe_find
    auto value = map.safe_find(3);
    if (!value.has_value()) {
        std::cout << "Key 3 not found (safe access)" << std::endl;
    }
}

int main() {
    std::cout << "Thread-Safe Map Examples" << std::endl;
    std::cout << "=========================" << std::endl;
    
    basic_usage_example();
    multi_threaded_example();
    performance_example();
    transform_example();
    copy_move_example();
    error_handling_example();
    
    std::cout << "\nAll examples completed successfully!" << std::endl;
    return 0;
}
