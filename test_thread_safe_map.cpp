#include "thread_safe_map.h"
#include <cassert>
#include <thread>
#include <vector>
#include <random>
#include <chrono>
#include <iostream>

// Test basic operations
void test_basic_operations() {
    std::cout << "Testing basic operations..." << std::endl;
    
    ThreadSafeMap<int, std::string> map;
    
    // Test insert
    auto result = map.insert({1, "one"});
    assert(result.second == true);
    assert(result.first->first == 1);
    assert(result.first->second == "one");
    
    // Test duplicate insert
    result = map.insert({1, "ONE"});
    assert(result.second == false);
    assert(result.first->second == "one");
    
    // Test operator[]
    map[2] = "two";
    assert(map[2] == "two");
    
    // Test find
    auto it = map.find(1);
    assert(it != map.end());
    assert(it->second == "one");
    
    // Test safe_find
    auto value = map.safe_find(2);
    assert(value.has_value());
    assert(value.value() == "two");
    
    // Test contains
    assert(map.contains(1) == true);
    assert(map.contains(3) == false);
    
    // Test count
    assert(map.count(1) == 1);
    assert(map.count(3) == 0);
    
    // Test size
    assert(map.size() == 2);
    assert(map.empty() == false);
    
    // Test erase
    size_t erased = map.erase(1);
    assert(erased == 1);
    assert(map.size() == 1);
    assert(map.contains(1) == false);
    
    // Test clear
    map.clear();
    assert(map.empty() == true);
    assert(map.size() == 0);
    
    std::cout << "Basic operations test passed!" << std::endl;
}

// Test thread safety with concurrent writes
void test_concurrent_writes() {
    std::cout << "Testing concurrent writes..." << std::endl;
    
    ThreadSafeMap<int, int> map;
    const int num_threads = 4;
    const int operations_per_thread = 1000;
    
    std::vector<std::thread> threads;
    
    for (int t = 0; t < num_threads; ++t) {
        threads.emplace_back([&map, t, operations_per_thread]() {
            for (int i = 0; i < operations_per_thread; ++i) {
                int key = t * operations_per_thread + i;
                map[key] = key * 2;
            }
        });
    }
    
    for (auto& thread : threads) {
        thread.join();
    }
    
    // Verify all values were inserted correctly
    assert(map.size() == num_threads * operations_per_thread);
    
    for (int t = 0; t < num_threads; ++t) {
        for (int i = 0; i < operations_per_thread; ++i) {
            int key = t * operations_per_thread + i;
            auto value = map.safe_find(key);
            assert(value.has_value());
            assert(value.value() == key * 2);
        }
    }
    
    std::cout << "Concurrent writes test passed!" << std::endl;
}

// Test thread safety with concurrent reads and writes
void test_concurrent_reads_writes() {
    std::cout << "Testing concurrent reads and writes..." << std::endl;
    
    ThreadSafeMap<int, int> map;
    const int num_writers = 2;
    const int num_readers = 4;
    const int operations_per_thread = 1000;
    
    // Pre-populate the map
    for (int i = 0; i < 100; ++i) {
        map[i] = i * 2;
    }
    
    std::vector<std::thread> threads;
    
    // Writer threads
    for (int t = 0; t < num_writers; ++t) {
        threads.emplace_back([&map, t, operations_per_thread]() {
            for (int i = 0; i < operations_per_thread; ++i) {
                int key = 100 + t * operations_per_thread + i;
                map[key] = key * 2;
            }
        });
    }
    
    // Reader threads
    for (int t = 0; t < num_readers; ++t) {
        threads.emplace_back([&map, t, operations_per_thread]() {
            for (int i = 0; i < operations_per_thread; ++i) {
                int key = i % 200; // Mix of existing and new keys
                auto value = map.safe_find(key);
                // We don't assert here because writers might be adding new keys
                (void)value;
            }
        });
    }
    
    for (auto& thread : threads) {
        thread.join();
    }
    
    std::cout << "Concurrent reads and writes test passed!" << std::endl;
}

// Test copy and move operations
void test_copy_move() {
    std::cout << "Testing copy and move operations..." << std::endl;
    
    ThreadSafeMap<int, std::string> original;
    original[1] = "one";
    original[2] = "two";
    original[3] = "three";
    
    // Test copy constructor
    ThreadSafeMap<int, std::string> copied(original);
    assert(copied.size() == 3);
    assert(copied[1] == "one");
    assert(copied[2] == "two");
    assert(copied[3] == "three");
    
    // Test move constructor
    ThreadSafeMap<int, std::string> moved(std::move(original));
    assert(moved.size() == 3);
    assert(original.size() == 0);
    assert(moved[1] == "one");
    
    // Test assignment operator
    ThreadSafeMap<int, std::string> assigned;
    assigned = copied;
    assert(assigned.size() == 3);
    assert(assigned[1] == "one");
    
    // Test move assignment
    ThreadSafeMap<int, std::string> move_assigned;
    move_assigned = std::move(copied);
    assert(move_assigned.size() == 3);
    assert(copied.size() == 0);
    
    std::cout << "Copy and move operations test passed!" << std::endl;
}

// Test for_each and transform operations
void test_iteration_operations() {
    std::cout << "Testing iteration operations..." << std::endl;
    
    ThreadSafeMap<int, int> map;
    for (int i = 0; i < 10; ++i) {
        map[i] = i * 2;
    }
    
    // Test for_each
    int sum = 0;
    map.for_each([&sum](const auto& pair) {
        sum += pair.second;
    });
    assert(sum == 90); // 0*2 + 1*2 + ... + 9*2 = 90
    
    // Test transform
    auto doubled = map.transform([](const auto& pair) {
        return pair.second * 2;
    });
    assert(doubled.size() == 10);
    assert(doubled[0] == 0); // 0*2*2 = 0
    assert(doubled[1] == 4); // 1*2*2 = 4
    assert(doubled[9] == 36); // 9*2*2 = 36
    
    std::cout << "Iteration operations test passed!" << std::endl;
}

// Test error handling
void test_error_handling() {
    std::cout << "Testing error handling..." << std::endl;
    
    ThreadSafeMap<int, std::string> map;
    map[1] = "one";
    
    // Test at() with non-existent key
    bool exception_thrown = false;
    try {
        map.at(2);
    } catch (const std::out_of_range&) {
        exception_thrown = true;
    }
    assert(exception_thrown);
    
    // Test safe_find with non-existent key
    auto value = map.safe_find(2);
    assert(!value.has_value());
    
    // Test safe_find with existing key
    value = map.safe_find(1);
    assert(value.has_value());
    assert(value.value() == "one");
    
    std::cout << "Error handling test passed!" << std::endl;
}

// Test swap operation
void test_swap() {
    std::cout << "Testing swap operation..." << std::endl;
    
    ThreadSafeMap<int, std::string> map1;
    ThreadSafeMap<int, std::string> map2;
    
    map1[1] = "one";
    map1[2] = "two";
    map2[3] = "three";
    map2[4] = "four";
    
    map1.swap(map2);
    
    assert(map1.size() == 2);
    assert(map1[3] == "three");
    assert(map1[4] == "four");
    assert(map2.size() == 2);
    assert(map2[1] == "one");
    assert(map2[2] == "two");
    
    std::cout << "Swap operation test passed!" << std::endl;
}

// Test copy operation
void test_copy() {
    std::cout << "Testing copy operation..." << std::endl;
    
    ThreadSafeMap<int, std::string> map;
    map[1] = "one";
    map[2] = "two";
    map[3] = "three";
    
    auto copied_map = map.copy();
    assert(copied_map.size() == 3);
    assert(copied_map[1] == "one");
    assert(copied_map[2] == "two");
    assert(copied_map[3] == "three");
    
    // Modify original, copied should be unchanged
    map[1] = "ONE";
    assert(copied_map[1] == "one");
    
    std::cout << "Copy operation test passed!" << std::endl;
}

// Stress test with many threads
void stress_test() {
    std::cout << "Running stress test..." << std::endl;
    
    ThreadSafeMap<int, int> map;
    const int num_threads = 8;
    const int operations_per_thread = 10000;
    
    std::vector<std::thread> threads;
    std::atomic<int> successful_operations{0};
    
    for (int t = 0; t < num_threads; ++t) {
        threads.emplace_back([&map, &successful_operations, t, operations_per_thread]() {
            std::random_device rd;
            std::mt19937 gen(rd());
            std::uniform_int_distribution<> dis(0, 1000);
            
            for (int i = 0; i < operations_per_thread; ++i) {
                int key = dis(gen);
                int value = key * 2;
                
                map[key] = value;
                auto found = map.safe_find(key);
                if (found.has_value() && found.value() == value) {
                    successful_operations++;
                }
            }
        });
    }
    
    for (auto& thread : threads) {
        thread.join();
    }
    
    std::cout << "Stress test completed. Successful operations: " 
              << successful_operations.load() << std::endl;
    std::cout << "Final map size: " << map.size() << std::endl;
}

int main() {
    std::cout << "Running Thread-Safe Map Tests" << std::endl;
    std::cout << "==============================" << std::endl;
    
    try {
        test_basic_operations();
        test_concurrent_writes();
        test_concurrent_reads_writes();
        test_copy_move();
        test_iteration_operations();
        test_error_handling();
        test_swap();
        test_copy();
        stress_test();
        
        std::cout << "\nAll tests passed successfully!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed with exception: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "Test failed with unknown exception" << std::endl;
        return 1;
    }
}
