# Quick Reference Guide for Advanced C++ Concepts

## Table of Contents
- [Move Semantics](#move-semantics)
- [Smart Pointers](#smart-pointers)
- [Lambda Expressions](#lambda-expressions)
- [Template Metaprogramming](#template-metaprogramming)
- [Concurrency](#concurrency)
- [RAII](#raii)

## Move Semantics

### When to use std::move
```cpp
// Transfer ownership of resources
std::vector<int> source = {1, 2, 3};
std::vector<int> dest = std::move(source);  // source is now empty

// In return statements (usually not needed - RVO/NRVO applies)
return std::move(local_object);  // Often unnecessary

// When implementing move constructors/assignment
MyClass(MyClass&& other) noexcept : data_(std::move(other.data_)) { }
```

### Perfect Forwarding
```cpp
template<typename T>
void wrapper(T&& arg) {
    process(std::forward<T>(arg));  // Preserves value category
}
```

## Smart Pointers

### Choosing the Right Smart Pointer
| Pointer Type | Use Case |
|--------------|----------|
| `std::unique_ptr` | Exclusive ownership, no sharing |
| `std::shared_ptr` | Shared ownership, reference counting |
| `std::weak_ptr` | Non-owning reference to shared_ptr |

### Usage Patterns
```cpp
// unique_ptr - Exclusive ownership
auto ptr = std::make_unique<MyClass>(args);

// shared_ptr - Shared ownership
auto shared = std::make_shared<MyClass>(args);
auto copy = shared;  // Both own the object

// weak_ptr - Break circular references
std::weak_ptr<MyClass> weak = shared;
if (auto locked = weak.lock()) {
    // Use locked shared_ptr
}
```

## Lambda Expressions

### Capture Modes
```cpp
int x = 10;
auto by_value = [x]() { return x; };           // Capture by value
auto by_ref = [&x]() { x++; };                 // Capture by reference
auto by_all_value = [=]() { return x; };       // Capture all by value
auto by_all_ref = [&]() { x++; };              // Capture all by reference
auto mutable_lambda = [x]() mutable { x++; };  // Mutable capture
```

### Common Uses
```cpp
// With STL algorithms
std::sort(vec.begin(), vec.end(), 
    [](int a, int b) { return a > b; });

// As callbacks
button.onClick([this]() { handleClick(); });

// With std::function
std::function<int(int)> func = [](int x) { return x * 2; };
```

## Template Metaprogramming

### SFINAE with enable_if
```cpp
// Enable for integral types only
template<typename T>
typename std::enable_if<std::is_integral<T>::value, void>::type
process(T value) { /* ... */ }
```

### Type Traits
```cpp
if constexpr (std::is_pointer<T>::value) {
    // Compile-time branch for pointer types
}
```

### Variadic Templates
```cpp
template<typename... Args>
void print(Args... args) {
    (std::cout << ... << args) << "\n";  // C++17 fold expression
}
```

## Concurrency

### Thread Safety Checklist
- ✅ Protect shared data with mutexes
- ✅ Use RAII lock guards (std::lock_guard, std::unique_lock)
- ✅ Avoid deadlocks (lock in consistent order)
- ✅ Use std::atomic for simple counters
- ✅ Prefer higher-level primitives (std::async, std::future)

### Common Patterns
```cpp
// Simple mutex protection
std::mutex mtx;
{
    std::lock_guard<std::mutex> lock(mtx);
    // Critical section
}

// Condition variable
std::unique_lock<std::mutex> lock(mtx);
cv.wait(lock, []{ return ready; });

// Async execution
auto future = std::async(std::launch::async, []{ return compute(); });
auto result = future.get();

// Atomic operations
std::atomic<int> counter{0};
counter++;  // Thread-safe
```

## RAII

### Core Principle
> Resource Acquisition Is Initialization - Acquire resources in constructor, release in destructor

### Common RAII Patterns
```cpp
// File handle
class FileHandle {
    FILE* file_;
public:
    FileHandle(const char* name) : file_(fopen(name, "r")) {}
    ~FileHandle() { if (file_) fclose(file_); }
};

// Lock management
std::lock_guard<std::mutex> lock(mutex);  // RAII lock

// Smart pointers
std::unique_ptr<Resource> ptr(new Resource);  // RAII memory

// Scope guard
auto cleanup = [&]() { /* cleanup code */ };
ScopeGuard guard(cleanup);
```

## Best Practices

### Modern C++ Do's
✅ Use smart pointers instead of raw pointers  
✅ Prefer `auto` for type deduction  
✅ Use `constexpr` for compile-time constants  
✅ Use range-based for loops  
✅ Use lambda expressions for short functions  
✅ Use `nullptr` instead of NULL  
✅ Use RAII for resource management  
✅ Use move semantics to avoid copies  

### Modern C++ Don'ts
❌ Don't use `new`/`delete` directly (use smart pointers)  
❌ Don't ignore compiler warnings  
❌ Don't use raw pointers for ownership  
❌ Don't forget to make move constructors `noexcept`  
❌ Don't use `NULL` or `0` for null pointers  
❌ Don't manually lock/unlock mutexes (use RAII)  
❌ Don't copy large objects unnecessarily  

## Performance Tips

### Copy vs Move
```cpp
std::vector<int> vec = getVector();  // Move (RVO)
std::vector<int> copy = vec;         // Copy
std::vector<int> moved = std::move(vec);  // Move (vec is now empty)
```

### Pass by Value vs Reference
```cpp
void func(const std::string& str);  // Read-only, no copy
void func(std::string str);         // Copy for modification
void func(std::string&& str);       // Consume (move from)
```

### Template Instantiation
```cpp
// Better - single template instantiation
template<typename T>
void process(const T& value) { }

// Worse - multiple instantiations
template<typename T>
void process(T value) { }  // Copies each type
```

## Common Pitfalls

### 1. Dangling References
```cpp
std::string& getRef() {
    std::string str = "temp";
    return str;  // ❌ Returns reference to destroyed object
}
```

### 2. Use After Move
```cpp
std::vector<int> vec = {1, 2, 3};
auto moved = std::move(vec);
vec.push_back(4);  // ⚠️ Undefined behavior - vec is in moved-from state
```

### 3. Shared_ptr Cycles
```cpp
struct Node {
    std::shared_ptr<Node> next;  // ❌ Can create cycles
};
// Solution: Use weak_ptr for back references
```

### 4. Thread Safety
```cpp
// ❌ Race condition
int counter = 0;
std::thread t1([&]{ counter++; });
std::thread t2([&]{ counter++; });

// ✅ Thread-safe
std::atomic<int> counter{0};
std::thread t1([&]{ counter++; });
std::thread t2([&]{ counter++; });
```

## Further Reading

- [C++ Reference](https://en.cppreference.com/)
- [ISO C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)
- [Effective Modern C++](https://www.oreilly.com/library/view/effective-modern-c/9781491908419/)
- [C++ Concurrency in Action](https://www.manning.com/books/c-plus-plus-concurrency-in-action)
