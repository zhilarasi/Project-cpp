#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
#include <map>
#include <optional>
#include <variant>
#include <any>

// Modern C++ Features (C++11/14/17/20)

// 1. Auto keyword
void autoDemo() {
    std::cout << "\n=== Auto Keyword ===\n";
    
    auto x = 42;                    // int
    auto y = 3.14;                  // double
    auto str = std::string("auto"); // std::string
    auto vec = std::vector<int>{1, 2, 3, 4, 5};
    
    // Auto with iterators
    for (auto it = vec.begin(); it != vec.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << "\n";
    
    // Auto in function return type (C++14)
    auto lambda = [](int a, int b) { return a + b; };
    std::cout << "Lambda result: " << lambda(5, 3) << "\n";
}

// 2. Range-based for loops
void rangeForDemo() {
    std::cout << "\n=== Range-based For Loops ===\n";
    
    std::vector<int> numbers = {1, 2, 3, 4, 5};
    
    // By value
    for (auto num : numbers) {
        std::cout << num << " ";
    }
    std::cout << "\n";
    
    // By reference (modifiable)
    for (auto& num : numbers) {
        num *= 2;
    }
    
    // By const reference
    for (const auto& num : numbers) {
        std::cout << num << " ";
    }
    std::cout << "\n";
}

// 3. Lambda Expressions
void lambdaDemo() {
    std::cout << "\n=== Lambda Expressions ===\n";
    
    // Basic lambda
    auto add = [](int a, int b) { return a + b; };
    std::cout << "5 + 3 = " << add(5, 3) << "\n";
    
    // Lambda with capture
    int multiplier = 3;
    auto multiply = [multiplier](int x) { return x * multiplier; };
    std::cout << "4 * 3 = " << multiply(4) << "\n";
    
    // Lambda with mutable capture
    auto counter = [count = 0]() mutable { return ++count; };
    std::cout << "Counter: " << counter() << ", " << counter() << ", " << counter() << "\n";
    
    // Lambda with std::algorithm
    std::vector<int> nums = {5, 2, 8, 1, 9, 3};
    std::sort(nums.begin(), nums.end(), [](int a, int b) { return a > b; });
    
    std::cout << "Sorted descending: ";
    for (auto n : nums) std::cout << n << " ";
    std::cout << "\n";
    
    // Generic lambda (C++14)
    auto print = [](const auto& x) { std::cout << x << " "; };
    print(42);
    print(3.14);
    print("Hello");
    std::cout << "\n";
}

// 4. constexpr
constexpr int factorial(int n) {
    return n <= 1 ? 1 : n * factorial(n - 1);
}

void constexprDemo() {
    std::cout << "\n=== constexpr ===\n";
    
    constexpr int x = 10;
    constexpr int result = factorial(5);  // Computed at compile time
    
    std::cout << "Factorial of 5: " << result << "\n";
    
    // Can also be used at runtime
    int n = 7;
    std::cout << "Factorial of 7: " << factorial(n) << "\n";
}

// 5. nullptr
void nullptrDemo() {
    std::cout << "\n=== nullptr ===\n";
    
    int* ptr = nullptr;  // Better than NULL or 0
    
    if (ptr == nullptr) {
        std::cout << "Pointer is null\n";
    }
    
    // Function overload resolution
    auto process = [](int x) { std::cout << "Processing int: " << x << "\n"; };
    auto processPtr = [](int* ptr) { std::cout << "Processing pointer\n"; };
    
    processPtr(nullptr);  // Calls pointer version
}

// 6. std::optional (C++17)
std::optional<int> divide(int a, int b) {
    if (b == 0) {
        return std::nullopt;
    }
    return a / b;
}

void optionalDemo() {
    std::cout << "\n=== std::optional ===\n";
    
    auto result1 = divide(10, 2);
    if (result1.has_value()) {
        std::cout << "10 / 2 = " << result1.value() << "\n";
    }
    
    auto result2 = divide(10, 0);
    if (!result2) {
        std::cout << "Division by zero!\n";
    }
    
    // Using value_or
    std::cout << "Result or default: " << result2.value_or(-1) << "\n";
}

// 7. std::variant (C++17)
void variantDemo() {
    std::cout << "\n=== std::variant ===\n";
    
    std::variant<int, double, std::string> var;
    
    var = 42;
    std::cout << "Integer: " << std::get<int>(var) << "\n";
    
    var = 3.14;
    std::cout << "Double: " << std::get<double>(var) << "\n";
    
    var = std::string("Hello");
    std::cout << "String: " << std::get<std::string>(var) << "\n";
    
    // Visit
    std::visit([](const auto& value) {
        std::cout << "Visiting: " << value << "\n";
    }, var);
}

// 8. Structured Bindings (C++17)
void structuredBindingsDemo() {
    std::cout << "\n=== Structured Bindings ===\n";
    
    std::map<std::string, int> scores = {{"Alice", 95}, {"Bob", 87}};
    
    for (const auto& [name, score] : scores) {
        std::cout << name << ": " << score << "\n";
    }
    
    // With std::pair
    auto [x, y] = std::make_pair(10, 20);
    std::cout << "x: " << x << ", y: " << y << "\n";
}

// 9. Initializer Lists
void initializerListDemo() {
    std::cout << "\n=== Initializer Lists ===\n";
    
    std::vector<int> vec = {1, 2, 3, 4, 5};
    std::map<std::string, int> map = {{"one", 1}, {"two", 2}, {"three", 3}};
    
    for (const auto& [key, value] : map) {
        std::cout << key << " = " << value << "\n";
    }
}

// 10. Move Semantics in STL
void moveInSTLDemo() {
    std::cout << "\n=== Move Semantics in STL ===\n";
    
    std::vector<std::string> source = {"Hello", "World", "!"};
    std::cout << "Source size before move: " << source.size() << "\n";
    
    std::vector<std::string> destination = std::move(source);
    std::cout << "Source size after move: " << source.size() << "\n";
    std::cout << "Destination size: " << destination.size() << "\n";
}

int main() {
    std::cout << "=== Modern C++ Features ===\n";
    
    autoDemo();
    rangeForDemo();
    lambdaDemo();
    constexprDemo();
    nullptrDemo();
    optionalDemo();
    variantDemo();
    structuredBindingsDemo();
    initializerListDemo();
    moveInSTLDemo();
    
    std::cout << "\n=== End of Demo ===\n";
    return 0;
}
