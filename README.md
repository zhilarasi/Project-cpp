# Advanced C++ Concepts Learning Repository

A comprehensive collection of advanced C++ programming concepts, patterns, and best practices. This repository is designed to help you master modern C++ (C++11/14/17/20) through practical, well-documented examples.

## 📚 Topics Covered

### 1. **Move Semantics and Perfect Forwarding**
- Move constructors and move assignment operators
- Rvalue references
- `std::move` and `std::forward`
- Performance optimization through move semantics
- Perfect forwarding in templates

**File:** `src/move_semantics/move_example.cpp`

### 2. **Smart Pointers**
- `std::unique_ptr` - Exclusive ownership
- `std::shared_ptr` - Shared ownership with reference counting
- `std::weak_ptr` - Breaking circular references
- Custom deleters
- Memory management best practices

**File:** `src/smart_pointers/smart_pointers_example.cpp`

### 3. **Template Metaprogramming**
- Template specialization
- Compile-time computation
- SFINAE (Substitution Failure Is Not An Error)
- Type traits and `std::enable_if`
- Variadic templates
- Template template parameters
- constexpr if (C++17)
- Fold expressions (C++17)
- CRTP (Curiously Recurring Template Pattern)

**File:** `src/templates/template_metaprogramming.cpp`

### 4. **Modern C++ Features**
- `auto` keyword and type deduction
- Range-based for loops
- Lambda expressions and closures
- `constexpr` functions
- `nullptr` vs NULL
- `std::optional` (C++17)
- `std::variant` (C++17)
- Structured bindings (C++17)
- Initializer lists
- Move semantics in STL

**File:** `src/modern_cpp/modern_features.cpp`

### 5. **Advanced STL Algorithms**
- Custom iterators
- Iterator adapters (back_inserter, reverse_iterator, move_iterator)
- Algorithm composition
- Functional programming with STL
- Numeric algorithms (accumulate, partial_sum, adjacent_difference)
- Set operations
- Search algorithms (binary_search, lower_bound, upper_bound)

**File:** `src/stl_advanced/stl_algorithms.cpp`

### 6. **Concurrency and Multithreading**
- Creating and managing threads
- Thread synchronization with mutexes
- Lock guards and unique locks
- Condition variables (producer-consumer pattern)
- `std::async` and `std::future`
- `std::promise`
- `std::atomic` operations
- Thread pools

**File:** `src/concurrency/concurrency_example.cpp`

### 7. **RAII (Resource Acquisition Is Initialization)**
- Automatic resource management
- Custom RAII wrappers
- File handle management
- Lock management
- Timer implementation
- Database connection management
- Scope guards

**File:** `src/raii/raii_examples.cpp`

### 8. **Design Patterns**
- **Singleton** - Single instance management
- **Factory** - Object creation abstraction
- **Observer** - Event notification system
- **Strategy** - Interchangeable algorithms
- **Builder** - Complex object construction
- **Adapter** - Interface compatibility

**File:** `src/design_patterns/design_patterns.cpp`

## 🔧 Building the Project

### Prerequisites
- CMake 3.14 or higher
- C++17 compatible compiler (GCC 7+, Clang 5+, MSVC 2017+)
- pthread library (for concurrency examples)

### Build Instructions

#### Quick Start (Linux/macOS)
The easiest way to build and run examples:

```bash
# Make the script executable (first time only)
chmod +x run_examples.sh

# Run the interactive menu
./run_examples.sh

# Or run a specific example directly
./run_examples.sh smart_pointers

# Or run all examples
./run_examples.sh all
```

#### Manual Build
```bash
# Clone the repository
git clone https://github.com/zhilarasi/Project-cpp.git
cd Project-cpp

# Create build directory
mkdir build
cd build

# Configure and build
cmake ..
cmake --build .

# Or build all examples at once
cmake --build . --target all_examples
```

### Running Examples

After building, you can run individual examples:

```bash
# Move semantics
./move_semantics

# Smart pointers
./smart_pointers

# Template metaprogramming
./template_metaprogramming

# Modern C++ features
./modern_cpp

# STL algorithms
./stl_algorithms

# Concurrency
./concurrency

# RAII
./raii

# Design patterns
./design_patterns
```

## 📖 Learning Path

For beginners to advanced C++, we recommend the following learning order:

1. **Start with Modern C++ Features** - Get familiar with auto, lambdas, and range-based loops
2. **Smart Pointers** - Understand automatic memory management
3. **Move Semantics** - Learn about performance optimization
4. **RAII** - Master resource management patterns
5. **STL Algorithms** - Explore the standard library
6. **Template Metaprogramming** - Dive into compile-time programming
7. **Concurrency** - Learn multithreading
8. **Design Patterns** - Apply architectural patterns

## 💡 Key Concepts

### Why Move Semantics?
Move semantics eliminate unnecessary copying of objects, significantly improving performance when dealing with large objects or containers.

### Why Smart Pointers?
Smart pointers automatically manage memory, preventing memory leaks and making code exception-safe.

### Why Templates?
Templates enable generic programming and compile-time optimization, allowing you to write reusable, type-safe code.

### Why RAII?
RAII ensures resources are properly cleaned up, even in the presence of exceptions, making code more robust and exception-safe.

### Why Concurrency?
Modern applications need to utilize multiple CPU cores. Understanding concurrency is essential for writing high-performance applications.

## 🎯 Best Practices Demonstrated

- ✅ Prefer `std::unique_ptr` over raw pointers
- ✅ Use `std::move` for transferring ownership
- ✅ Use `const` and `constexpr` where possible
- ✅ Leverage RAII for resource management
- ✅ Use lambda expressions for short, local functions
- ✅ Prefer algorithms over hand-written loops
- ✅ Use `std::lock_guard` for exception-safe locking
- ✅ Use `std::atomic` for lock-free synchronization
- ✅ Apply design patterns appropriately

## 📝 Code Style

All examples follow modern C++ best practices:
- Clear, descriptive variable and function names
- Comprehensive comments explaining concepts
- Consistent formatting
- Exception safety
- RAII principles
- Move semantics where appropriate

## 🤝 Contributing

Feel free to contribute by:
- Adding more examples
- Improving documentation
- Fixing bugs
- Suggesting new topics

## 📚 Additional Resources

- [C++ Reference](https://en.cppreference.com/)
- [ISO C++ Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)
- [Effective Modern C++](https://www.oreilly.com/library/view/effective-modern-c/9781491908419/)
- [C++ Concurrency in Action](https://www.manning.com/books/c-plus-plus-concurrency-in-action)

## 📄 License

This project is provided as-is for educational purposes.

## ⭐ Star This Repository

If you find this repository helpful for learning advanced C++, please consider giving it a star!