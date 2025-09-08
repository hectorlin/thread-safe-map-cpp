cmake_minimum_required(VERSION 3.10)
project(ThreadSafeMap)

# Set C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set compiler flags
if(MSVC)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /W4")
else()
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic")
endif()

# Check if C++11 shared_mutex is available
include(CheckCXXCompilerFlag)
check_cxx_compiler_flag("-std=c++11" COMPILER_SUPPORTS_CXX11)

if(NOT COMPILER_SUPPORTS_CXX11)
    message(FATAL_ERROR "Compiler does not support C++11")
endif()

# For older compilers that don't have std::shared_mutex, we'll use std::mutex
# This is a fallback for compilers that don't support C++17 features in C++11 mode
option(USE_SHARED_MUTEX "Use std::shared_mutex if available" ON)

# Create the example executable
add_executable(example_usage example_usage.cpp)
target_compile_features(example_usage PRIVATE cxx_std_11)

# Create the test executable
add_executable(test_thread_safe_map test_thread_safe_map.cpp)
target_compile_features(test_thread_safe_map PRIVATE cxx_std_11)

# Link with pthread on Unix systems
if(UNIX)
    target_link_libraries(example_usage pthread)
    target_link_libraries(test_thread_safe_map pthread)
endif()

# Enable testing
enable_testing()

# Add test
add_test(NAME ThreadSafeMapTest COMMAND test_thread_safe_map)

# Set test properties
set_tests_properties(ThreadSafeMapTest PROPERTIES
    TIMEOUT 60
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
)

# Create a simple benchmark executable
add_executable(benchmark_usage example_usage.cpp)
target_compile_features(benchmark_usage PRIVATE cxx_std_11)
if(UNIX)
    target_link_libraries(benchmark_usage pthread)
endif()

# Installation rules
install(FILES thread_safe_map.h DESTINATION include)
install(TARGETS example_usage test_thread_safe_map DESTINATION bin)

# Print configuration summary
message(STATUS "Thread-Safe Map Configuration:")
message(STATUS "  C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  Compiler: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "  Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  Use Shared Mutex: ${USE_SHARED_MUTEX}")

# Add custom target for running tests
add_custom_target(run_tests
    COMMAND ${CMAKE_CTEST_COMMAND} --verbose
    DEPENDS test_thread_safe_map
    COMMENT "Running all tests"
)

# Add custom target for running examples
add_custom_target(run_examples
    COMMAND example_usage
    DEPENDS example_usage
    COMMENT "Running examples"
)
