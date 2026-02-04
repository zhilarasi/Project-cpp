cmake_minimum_required(VERSION 3.14)
project(AdvancedCppConcepts VERSION 1.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enable threading support
find_package(Threads REQUIRED)

# Add compiler warnings
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
elseif(MSVC)
    add_compile_options(/W4)
endif()

# Move Semantics Example
add_executable(move_semantics src/move_semantics/move_example.cpp)

# Smart Pointers Example
add_executable(smart_pointers src/smart_pointers/smart_pointers_example.cpp)

# Template Metaprogramming Example
add_executable(template_metaprogramming src/templates/template_metaprogramming.cpp)

# Modern C++ Features Example
add_executable(modern_cpp src/modern_cpp/modern_features.cpp)

# STL Algorithms Example
add_executable(stl_algorithms src/stl_advanced/stl_algorithms.cpp)

# Concurrency Example
add_executable(concurrency src/concurrency/concurrency_example.cpp)
target_link_libraries(concurrency PRIVATE Threads::Threads)

# RAII Example
add_executable(raii src/raii/raii_examples.cpp)

# Design Patterns Example
add_executable(design_patterns src/design_patterns/design_patterns.cpp)

# Custom target to build all examples
add_custom_target(all_examples 
    DEPENDS 
        move_semantics
        smart_pointers
        template_metaprogramming
        modern_cpp
        stl_algorithms
        concurrency
        raii
        design_patterns
)

# Print build info
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
