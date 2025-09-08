#include "thread_safe_map.h"
#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include <string>
#include <cassert>

// Simple class A with int and string members
class A {
public:
    int id;
    std::string name;
    
    // Default constructor
    A() : id(0), name("") {}
    
    // Parameterized constructor
    A(int id, const std::string& name) : id(id), name(name) {}
    
    // Copy constructor
    A(const A& other) : id(other.id), name(other.name) {}
    
    // Assignment operator
    A& operator=(const A& other) {
        if (this != &other) {
            id = other.id;
            name = other.name;
        }
        return *this;
    }
    
    // Move constructor
    A(A&& other) noexcept : id(other.id), name(std::move(other.name)) {
        other.id = 0;
    }
    
    // Move assignment operator
    A& operator=(A&& other) noexcept {
        if (this != &other) {
            id = other.id;
            name = std::move(other.name);
            other.id = 0;
        }
        return *this;
    }
    
    // Equality operator for comparison
    bool operator==(const A& other) const {
        return id == other.id && name == other.name;
    }
    
    // Output operator for printing
    friend std::ostream& operator<<(std::ostream& os, const A& obj) {
        os << "A{id=" << obj.id << ", name=\"" << obj.name << "\"}";
        return os;
    }
};

// Example 1: Basic update operations
void basic_update_examples() {
    std::cout << "=== Basic Update Examples ===" << std::endl;
    
    ThreadSafeMap<int, A> map;
    map[1] = A(1, "Alice");
    map[2] = A(2, "Bob");
    map[3] = A(3, "Charlie");
    
    // Update existing value
    bool updated = map.update_if_exists(1, [](A& value) {
        value.id *= 2;
        value.name += " Updated";
    });
    std::cout << "Updated key 1: " << updated << std::endl;
    std::cout << "Value at key 1: " << map[1] << std::endl; // Should be A{id=2, name="Alice Updated"}
    
    // Update or insert
    bool was_updated = map.update_or_insert(4, [](A& value) {
        value = A(4, "David");
    });
    std::cout << "Key 4 was updated (not inserted): " << was_updated << std::endl;
    std::cout << "Value at key 4: " << map[4] << std::endl; // Should be A{id=4, name="David"}
    
    // Atomic update
    auto old_value = map.atomic_update(2, [](A& value) {
        value.id += 10;
        value.name = "Robert";
    });
    if (old_value.has_value()) {
        std::cout << "Old value of key 2: " << old_value.value() << std::endl; // Should be A{id=2, name="Bob"}
        std::cout << "New value of key 2: " << map[2] << std::endl; // Should be A{id=12, name="Robert"}
    }
}

// Example 2: Conditional updates
void conditional_update_examples() {
    std::cout << "\n=== Conditional Update Examples ===" << std::endl;
    
    ThreadSafeMap<std::string, A> map;
    map["player1"] = A(1, "Alice");
    map["player2"] = A(2, "Bob");
    map["player3"] = A(3, "Charlie");
    
    // Update only if id is less than 3
    bool updated1 = map.conditional_update("player1", 
        [](const A& value) { return value.id < 3; },
        [](A& value) { 
            value.id += 10; 
            value.name += " (Promoted)";
        }
    );
    std::cout << "Updated player1 (id < 3): " << updated1 << std::endl;
    std::cout << "New player1: " << map["player1"] << std::endl; // Should be A{id=11, name="Alice (Promoted)"}
    
    bool updated2 = map.conditional_update("player2", 
        [](const A& value) { return value.id < 3; },
        [](A& value) { 
            value.id += 10; 
            value.name += " (Promoted)";
        }
    );
    std::cout << "Updated player2 (id < 3): " << updated2 << std::endl;
    std::cout << "New player2: " << map["player2"] << std::endl; // Should be A{id=12, name="Bob (Promoted)"}
    
    bool updated3 = map.conditional_update("player3", 
        [](const A& value) { return value.id < 3; },
        [](A& value) { 
            value.id += 10; 
            value.name += " (Promoted)";
        }
    );
    std::cout << "Updated player3 (id < 3): " << updated3 << std::endl;
    std::cout << "New player3: " << map["player3"] << std::endl; // Should still be A{id=3, name="Charlie"}
}

// Example 3: Custom operations on class A
void custom_operations_examples() {
    std::cout << "\n=== Custom Operations Examples ===" << std::endl;
    
    ThreadSafeMap<std::string, A> employees;
    employees["emp1"] = A(1, "Alice");
    employees["emp2"] = A(2, "Bob");
    employees["emp3"] = A(3, "Charlie");
    
    // Update employee ID and add title
    bool updated1 = employees.update_if_exists("emp1", [](A& emp) {
        emp.id += 1000; // Give employee ID
        emp.name = "Ms. " + emp.name;
    });
    std::cout << "Updated emp1: " << updated1 << std::endl;
    std::cout << "New emp1: " << employees["emp1"] << std::endl; // Should be A{id=1001, name="Ms. Alice"}
    
    // Promote employee
    bool updated2 = employees.update_if_exists("emp2", [](A& emp) {
        emp.id *= 10; // Promote to higher level
        emp.name = "Senior " + emp.name;
    });
    std::cout << "Updated emp2: " << updated2 << std::endl;
    std::cout << "New emp2: " << employees["emp2"] << std::endl; // Should be A{id=20, name="Senior Bob"}
    
    // Update with validation - only allow names longer than 5 characters
    bool validated = employees.update_with_validation("emp3", 
        [](A& emp) { 
            emp.name = "Dr. " + emp.name; 
        },
        [](const A& emp) { 
            return emp.name.length() > 5; 
        }
    );
    std::cout << "Updated emp3 with validation: " << validated << std::endl;
    std::cout << "New emp3: " << employees["emp3"] << std::endl; // Should be A{id=3, name="Dr. Charlie"}
}

// Example 4: String operations on class A
void string_operations_examples() {
    std::cout << "\n=== String Operations Examples ===" << std::endl;
    
    ThreadSafeMap<std::string, A> users;
    users["user1"] = A(1, "john");
    users["user2"] = A(2, "jane");
    
    // Update name with string operations
    bool updated1 = users.update_if_exists("user1", [](A& user) {
        user.name = "Mr. " + user.name; // Prepend
        user.name += " Smith"; // Append
    });
    std::cout << "Updated user1 name: " << updated1 << std::endl;
    std::cout << "New user1: " << users["user1"] << std::endl; // Should be A{id=1, name="Mr. john Smith"}
    
    // Update name with title case
    bool updated2 = users.update_if_exists("user2", [](A& user) {
        user.name[0] = std::toupper(user.name[0]); // Capitalize first letter
        user.name = "Ms. " + user.name;
    });
    std::cout << "Updated user2 name: " << updated2 << std::endl;
    std::cout << "New user2: " << users["user2"] << std::endl; // Should be A{id=2, name="Ms. Jane"}
}

// Example 5: Batch operations
void batch_operations_examples() {
    std::cout << "\n=== Batch Operations Examples ===" << std::endl;
    
    ThreadSafeMap<int, A> map;
    for (int i = 1; i <= 5; ++i) {
        map[i] = A(i, "Person" + std::to_string(i));
    }
    
    // Batch update multiple keys
    std::vector<int> keys_to_update = {1, 3, 5};
    size_t updated_count = map.batch_update(keys_to_update, [](A& value) {
        value.id += 100; // Promote to higher level
        value.name = "Senior " + value.name;
    });
    std::cout << "Batch updated " << updated_count << " keys" << std::endl;
    
    // Check some results
    std::cout << "Key 1: " << map[1] << std::endl; // Should be A{id=101, name="Senior Person1"}
    std::cout << "Key 2: " << map[2] << std::endl; // Should be A{id=2, name="Person2"} (not updated)
    std::cout << "Key 3: " << map[3] << std::endl; // Should be A{id=103, name="Senior Person3"}
}

// Example 6: Validation and rollback
void validation_examples() {
    std::cout << "\n=== Validation Examples ===" << std::endl;
    
    ThreadSafeMap<std::string, A> students;
    students["student1"] = A(1, "Alice");
    students["student2"] = A(2, "Bob");
    
    // Update with validation (only allow names longer than 3 characters)
    bool validated1 = students.update_with_validation("student1", 
        [](A& student) { 
            student.name = "Dr. " + student.name; 
        }, // Try to set to "Dr. Alice"
        [](const A& student) { 
            return student.name.length() > 3; 
        }
    );
    std::cout << "Updated student1 with validation: " << validated1 << std::endl;
    std::cout << "Student1: " << students["student1"] << std::endl; // Should be A{id=1, name="Dr. Alice"}
    
    // Update with validation that will fail (name too short)
    bool validated2 = students.update_with_validation("student2", 
        [](A& student) { 
            student.name = "X"; // Try to set to very short name
        },
        [](const A& student) { 
            return student.name.length() > 3; 
        }
    );
    std::cout << "Updated student2 with validation: " << validated2 << std::endl;
    std::cout << "Student2: " << students["student2"] << std::endl; // Should still be A{id=2, name="Bob"} (rolled back)
}

// Example 7: Timeout operations
void timeout_examples() {
    std::cout << "\n=== Timeout Examples ===" << std::endl;
    
    ThreadSafeMap<int, A> map;
    map[1] = A(1, "test");
    
    // Update with timeout
    bool updated = map.update_with_timeout(1, 
        [](A& value) { 
            value.name += " updated"; 
            value.id += 100;
        },
        std::chrono::milliseconds(100)
    );
    std::cout << "Updated with timeout: " << updated << std::endl;
    std::cout << "Value: " << map[1] << std::endl; // Should be A{id=101, name="test updated"}
}

// Example 8: Get and update operations
void get_and_update_examples() {
    std::cout << "\n=== Get and Update Examples ===" << std::endl;
    
    ThreadSafeMap<std::string, A> map;
    map["employee"] = A(1, "John");
    
    // Get and update
    auto old_value = map.get_and_update("employee", [](A& value) {
        value.id *= 10;
        value.name = "Senior " + value.name;
    });
    if (old_value.has_value()) {
        std::cout << "Old value: " << old_value.value() << std::endl; // Should be A{id=1, name="John"}
    }
    std::cout << "New value: " << map["employee"] << std::endl; // Should be A{id=10, name="Senior John"}
    
    // Update and get
    auto new_value = map.update_and_get("employee", [](A& value) {
        value.id += 100;
        value.name += " Smith";
    });
    if (new_value.has_value()) {
        std::cout << "Updated value: " << new_value.value() << std::endl; // Should be A{id=110, name="Senior John Smith"}
    }
}

// Example 9: Retry mechanism
void retry_examples() {
    std::cout << "\n=== Retry Examples ===" << std::endl;
    
    ThreadSafeMap<std::string, A> map;
    map["retry_test"] = A(0, "initial");
    
    int attempt_count = 0;
    bool updated = map.update_with_retry("retry_test", 
        [&attempt_count](A& value) {
            ++attempt_count;
            if (attempt_count < 3) {
                throw std::runtime_error("Simulated failure");
            }
            value.id = 100;
            value.name = "success";
        },
        5 // max retries
    );
    
    std::cout << "Updated after retries: " << updated << std::endl;
    std::cout << "Attempts made: " << attempt_count << std::endl;
    std::cout << "Final value: " << map["retry_test"] << std::endl; // Should be A{id=100, name="success"}
}

// Example 10: Multi-threaded updates
void multi_threaded_update_examples() {
    std::cout << "\n=== Multi-threaded Update Examples ===" << std::endl;
    
    ThreadSafeMap<int, A> map;
    map[0] = A(0, "Counter"); // Initialize counter
    
    const int num_threads = 4;
    const int operations_per_thread = 1000;
    
    std::vector<std::thread> threads;
    
    for (int t = 0; t < num_threads; ++t) {
        threads.emplace_back([&map, t, operations_per_thread]() {
            for (int i = 0; i < operations_per_thread; ++i) {
                // Each thread increments the counter and updates name
                map.update_if_exists(0, [t](A& value) {
                    value.id += 1;
                    value.name = "Thread" + std::to_string(t) + "_Counter";
                });
            }
        });
    }
    
    for (auto& thread : threads) {
        thread.join();
    }
    
    std::cout << "Final counter value: " << map[0] << std::endl;
    std::cout << "Expected id: " << num_threads * operations_per_thread << std::endl;
}

int main() {
    std::cout << "Thread-Safe Map Update Examples with Class A" << std::endl;
    std::cout << "=============================================" << std::endl;
    
    basic_update_examples();
    conditional_update_examples();
    custom_operations_examples();
    string_operations_examples();
    batch_operations_examples();
    validation_examples();
    timeout_examples();
    get_and_update_examples();
    retry_examples();
    multi_threaded_update_examples();
    
    std::cout << "\nAll update examples completed successfully!" << std::endl;
    return 0;
}
