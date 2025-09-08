# Thread-Safe Map Implementation in C++11

A comprehensive thread-safe map implementation using C++11 features, designed for high-performance concurrent access with both read and write operations.

## Features

- **Thread-Safe Operations**: All operations are protected by appropriate synchronization mechanisms
- **Read-Write Lock**: Uses `std::shared_mutex` for optimal performance with multiple concurrent readers
- **C++11 Compatible**: Built using only C++11 standard library features
- **STL-Compatible Interface**: Provides a familiar interface similar to `std::map`
- **Exception Safety**: Strong exception safety guarantees
- **Move Semantics**: Full support for move construction and assignment
- **Safe Access Methods**: Includes `safe_find()` that returns `std::optional` for safe access

## Key Components

### ThreadSafeMap Class

The main class template that provides thread-safe access to a `std::map`:

```cpp
template<typename Key, typename Value>
class ThreadSafeMap {
    // Thread-safe operations
};
```

### Synchronization Strategy

- **Read Operations**: Use `std::shared_lock<std::shared_mutex>` for concurrent read access
- **Write Operations**: Use `std::unique_lock<std::shared_mutex>` for exclusive write access
- **Deadlock Prevention**: Uses `std::lock()` for multiple mutex acquisition

## API Reference

### Core Operations

- `insert()` - Insert key-value pairs
- `emplace()` - Construct elements in-place
- `operator[]` - Access and insert elements
- `at()` - Access with bounds checking
- `find()` - Find elements
- `safe_find()` - Safe find returning `std::optional`
- `erase()` - Remove elements
- `clear()` - Remove all elements

### Query Operations

- `size()` - Get number of elements
- `empty()` - Check if map is empty
- `count()` - Count elements with specific key
- `contains()` - Check if key exists

### Iteration Operations

- `for_each()` - Apply function to all elements
- `transform()` - Transform elements to new container
- `copy()` - Create a copy of the entire map

### Utility Operations

- `swap()` - Swap contents with another map
- Copy/Move constructors and assignment operators

## Usage Examples

### Basic Usage

```cpp
#include "thread_safe_map.h"
#include <iostream>

int main() {
    ThreadSafeMap<int, std::string> map;
    
    // Insert values
    map.insert({1, "one"});
    map[2] = "two";
    
    // Safe access
    auto value = map.safe_find(1);
    if (value.has_value()) {
        std::cout << "Found: " << value.value() << std::endl;
    }
    
    // Check existence
    if (map.contains(2)) {
        std::cout << "Key 2 exists" << std::endl;
    }
    
    return 0;
}
```

### Multi-threaded Usage

```cpp
#include "thread_safe_map.h"
#include <thread>
#include <vector>

void writer_thread(ThreadSafeMap<int, int>& map, int start, int count) {
    for (int i = start; i < start + count; ++i) {
        map[i] = i * 2;
    }
}

void reader_thread(ThreadSafeMap<int, int>& map, int start, int count) {
    for (int i = start; i < start + count; ++i) {
        auto value = map.safe_find(i);
        // Process value...
    }
}

int main() {
    ThreadSafeMap<int, int> map;
    
    std::vector<std::thread> threads;
    
    // Start writer threads
    for (int i = 0; i < 4; ++i) {
        threads.emplace_back(writer_thread, std::ref(map), i * 100, 100);
    }
    
    // Start reader threads
    for (int i = 0; i < 4; ++i) {
        threads.emplace_back(reader_thread, std::ref(map), i * 100, 100);
    }
    
    // Wait for all threads
    for (auto& t : threads) {
        t.join();
    }
    
    return 0;
}
```

## Building

### Using CMake

```bash
mkdir build
cd build
cmake ..
make
```

### Manual Compilation

```bash
# Compile examples
g++ -std=c++11 -pthread -o example_usage example_usage.cpp
g++ -std=c++11 -pthread -o test_thread_safe_map test_thread_safe_map.cpp

# Run tests
./test_thread_safe_map

# Run examples
./example_usage
```

## Testing

The implementation includes comprehensive tests covering:

- Basic operations (insert, find, erase, etc.)
- Concurrent read/write operations
- Copy and move semantics
- Error handling
- Performance stress tests

Run tests with:
```bash
make test
# or
./test_thread_safe_map
```

## Performance Characteristics

- **Read Operations**: O(log n) with shared lock (allows concurrent reads)
- **Write Operations**: O(log n) with exclusive lock
- **Memory Overhead**: Minimal - only adds mutex overhead
- **Scalability**: Excellent for read-heavy workloads

## Thread Safety Guarantees

- **Individual Operations**: All operations are atomic and thread-safe
- **Multiple Operations**: Sequences of operations are not atomic unless explicitly synchronized
- **Iterator Invalidation**: Iterators may be invalidated by concurrent modifications
- **Exception Safety**: Strong exception safety for all operations

## Requirements

- C++11 compatible compiler
- Standard library with `std::shared_mutex` support (or fallback to `std::mutex`)
- Threading library (pthread on Unix systems)

## License

This implementation is provided as-is for educational and development purposes.

## Notes

- For C++11 compatibility, `std::optional` is used for safe access methods
- The implementation uses `std::shared_mutex` for optimal read performance
- All operations maintain the same complexity as `std::map`
- The interface is designed to be a drop-in replacement for `std::map` in thread-safe contexts
