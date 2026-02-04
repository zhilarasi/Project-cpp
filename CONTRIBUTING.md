# Contributing to Advanced C++ Concepts

Thank you for your interest in contributing to this educational repository! This guide will help you get started.

## How to Contribute

### Adding New Examples

1. **Choose a Topic**: Pick an advanced C++ concept not yet covered or enhance existing examples
2. **Follow the Structure**: Create a new `.cpp` file in an appropriate directory under `src/`
3. **Write Comprehensive Code**: Include detailed comments explaining the concept
4. **Add to CMakeLists.txt**: Add your new example as a build target
5. **Update Documentation**: Add your example to README.md and QUICK_REFERENCE.md if applicable

### Code Style Guidelines

#### 1. File Organization
```cpp
#include <system_headers>
#include <standard_library>

// Brief file description
// Explains what concepts are demonstrated

// Helper classes/functions

// Demonstration functions
void demoFunction() {
    std::cout << "\n=== Feature Name ===\n";
    // Implementation
}

int main() {
    std::cout << "=== Main Topic ===\n";
    demoFunction1();
    demoFunction2();
    std::cout << "\n=== End of Demo ===\n";
    return 0;
}
```

#### 2. Naming Conventions
- **Classes**: `PascalCase` (e.g., `ThreadPool`, `SmartPointer`)
- **Functions**: `camelCase` (e.g., `processData`, `createObject`)
- **Variables**: `snake_case` with trailing underscore for members (e.g., `data_`, `value_`)
- **Constants**: `UPPER_CASE` or `kPascalCase` (e.g., `MAX_SIZE`, `kDefaultValue`)

#### 3. Comments
- Use `//` for single-line comments
- Add section headers like `// 1. Feature Name`
- Explain the "why" not just the "what"
- Include references to C++ standard when relevant

Example:
```cpp
// 1. Move Constructor (C++11)
// Transfers ownership of resources from 'other' to this object
// Mark as noexcept to enable move optimization in containers
MyClass(MyClass&& other) noexcept : data_(std::move(other.data_)) {
    other.data_ = nullptr;  // Leave 'other' in valid state
}
```

#### 4. Output Format
```cpp
std::cout << "\n=== Section Name ===\n";  // Major sections
std::cout << "\n1. Feature Name:\n";      // Subsections
std::cout << "Result: " << value << "\n"; // Results
```

### Example Submission Checklist

- [ ] Code compiles without errors or warnings
- [ ] Follows the project's style guidelines
- [ ] Includes comprehensive comments
- [ ] Demonstrates best practices
- [ ] Added to CMakeLists.txt
- [ ] Updated README.md with description
- [ ] Tested and verified output

### Example Template

Here's a template for a new example:

```cpp
#include <iostream>
// Include other necessary headers

// Brief description of what this file demonstrates

// Helper classes/functions (if needed)
class ExampleClass {
    // Implementation
};

// Demonstration function
void basicDemo() {
    std::cout << "\n=== Basic Demo ===\n";
    
    // Example code with comments
    ExampleClass obj;
    
    std::cout << "Explanation of what happened\n";
}

void advancedDemo() {
    std::cout << "\n=== Advanced Demo ===\n";
    
    // More complex example
}

int main() {
    std::cout << "=== Your Concept Name ===\n";
    
    basicDemo();
    advancedDemo();
    
    std::cout << "\n=== End of Demo ===\n";
    return 0;
}
```

### Topics We're Looking For

Consider contributing examples for:

- **C++20 Features**: Concepts, Ranges, Coroutines, Modules
- **More Design Patterns**: Decorator, Proxy, Command, State
- **Advanced Concurrency**: Memory ordering, lock-free data structures
- **Optimization Techniques**: Cache-friendly code, SIMD, profiling
- **Memory Management**: Custom allocators, pool allocators
- **Error Handling**: Exception safety, std::expected (C++23)
- **Compile-Time Programming**: More template metaprogramming tricks
- **Type Erasure**: std::function, std::any implementation details
- **Functional Programming**: Higher-order functions, monads in C++

### Building and Testing

Before submitting:

1. Build your changes:
```bash
mkdir build && cd build
cmake ..
cmake --build .
```

2. Test your example:
```bash
./your_example_name
```

3. Check for warnings:
```bash
cmake .. -DCMAKE_CXX_FLAGS="-Wall -Wextra -Wpedantic -Werror"
cmake --build .
```

### Pull Request Process

1. **Fork** the repository
2. **Create a branch** with a descriptive name (e.g., `feature/coroutines-example`)
3. **Make your changes** following the guidelines above
4. **Test** your changes thoroughly
5. **Commit** with a clear message describing what you added
6. **Push** to your fork
7. **Submit a Pull Request** with:
   - Clear title describing the addition
   - Description of what concept is covered
   - Why this addition is valuable for learners

### Commit Message Format

```
Add [concept name] example

- Brief description of what was added
- Any important implementation details
- References to C++ standard features used
```

Example:
```
Add coroutines example with generators

- Demonstrates C++20 coroutine basics
- Includes generator pattern implementation
- Shows co_await, co_yield, and co_return usage
```

### Code Review

All contributions will be reviewed for:
- **Correctness**: Does it compile and run correctly?
- **Educational Value**: Does it clearly demonstrate the concept?
- **Code Quality**: Does it follow best practices?
- **Documentation**: Are comments clear and helpful?
- **Style Consistency**: Does it match the project style?

### Questions?

If you have questions about contributing:
- Open an issue for discussion
- Check existing examples for reference
- Refer to the [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)

### License

By contributing, you agree that your contributions will be included under the same license as the project.

## Thank You!

Your contributions help make this a better learning resource for the C++ community!
