#include <iostream>
#include <type_traits>
#include <string>
#include <vector>

// Advanced template metaprogramming concepts

// 1. Template Specialization
template<typename T>
class Container {
public:
    void print() {
        std::cout << "Generic container\n";
    }
};

// Specialization for int
template<>
class Container<int> {
public:
    void print() {
        std::cout << "Specialized container for int\n";
    }
};

// 2. Compile-time factorial using template recursion
template<int N>
struct Factorial {
    static constexpr int value = N * Factorial<N - 1>::value;
};

template<>
struct Factorial<0> {
    static constexpr int value = 1;
};

// 3. SFINAE (Substitution Failure Is Not An Error)
// Enable if T is integral
template<typename T>
typename std::enable_if<std::is_integral<T>::value, void>::type
processNumber(T value) {
    std::cout << "Processing integral type: " << value << "\n";
}

// Enable if T is floating point
template<typename T>
typename std::enable_if<std::is_floating_point<T>::value, void>::type
processNumber(T value) {
    std::cout << "Processing floating point type: " << value << "\n";
}

// 4. Type Traits
template<typename T>
void analyzeType(T value) {
    std::cout << "\nAnalyzing type:\n";
    std::cout << "  Is integral: " << std::is_integral<T>::value << "\n";
    std::cout << "  Is floating point: " << std::is_floating_point<T>::value << "\n";
    std::cout << "  Is pointer: " << std::is_pointer<T>::value << "\n";
    std::cout << "  Is class: " << std::is_class<T>::value << "\n";
    std::cout << "  Is const: " << std::is_const<T>::value << "\n";
    std::cout << "  Size: " << sizeof(T) << " bytes\n";
}

// 5. Variadic Templates
template<typename T>
void print(const T& value) {
    std::cout << value << "\n";
}

template<typename T, typename... Args>
void print(const T& first, const Args&... rest) {
    std::cout << first << " ";
    print(rest...);
}

// 6. Template Template Parameters
template<typename T, template<typename, typename> class Container>
class DataProcessor {
private:
    Container<T, std::allocator<T>> data_;
public:
    void add(const T& item) {
        data_.push_back(item);
    }
    
    void display() const {
        for (const auto& item : data_) {
            std::cout << item << " ";
        }
        std::cout << "\n";
    }
};

// 7. constexpr if (C++17)
template<typename T>
auto getValue(T t) {
    if constexpr (std::is_pointer<T>::value) {
        return *t;  // Dereference if pointer
    } else {
        return t;   // Return value as-is
    }
}

// 8. Fold Expressions (C++17)
template<typename... Args>
auto sum(Args... args) {
    return (... + args);  // Unary left fold
}

template<typename... Args>
void printAll(const Args&... args) {
    (std::cout << ... << args) << "\n";  // Unary left fold with operator<<
}

// 9. CRTP (Curiously Recurring Template Pattern)
template<typename Derived>
class Base {
public:
    void interface() {
        static_cast<Derived*>(this)->implementation();
    }
};

class Derived1 : public Base<Derived1> {
public:
    void implementation() {
        std::cout << "Derived1 implementation\n";
    }
};

class Derived2 : public Base<Derived2> {
public:
    void implementation() {
        std::cout << "Derived2 implementation\n";
    }
};

int main() {
    std::cout << "=== Template Metaprogramming in C++ ===\n";
    
    // 1. Template Specialization
    std::cout << "\n1. Template Specialization:\n";
    Container<double> c1;
    Container<int> c2;
    c1.print();
    c2.print();
    
    // 2. Compile-time Factorial
    std::cout << "\n2. Compile-time Factorial:\n";
    std::cout << "Factorial<5> = " << Factorial<5>::value << "\n";
    std::cout << "Factorial<10> = " << Factorial<10>::value << "\n";
    
    // 3. SFINAE
    std::cout << "\n3. SFINAE:\n";
    processNumber(42);
    processNumber(3.14);
    
    // 4. Type Traits
    std::cout << "\n4. Type Traits:\n";
    analyzeType(42);
    analyzeType(std::string("hello"));
    
    // 5. Variadic Templates
    std::cout << "\n5. Variadic Templates:\n";
    print("Hello", "World", 42, 3.14, "!");
    
    // 6. Template Template Parameters
    std::cout << "\n6. Template Template Parameters:\n";
    DataProcessor<int, std::vector> processor;
    processor.add(1);
    processor.add(2);
    processor.add(3);
    processor.display();
    
    // 7. constexpr if
    std::cout << "\n7. constexpr if:\n";
    int x = 10;
    int* ptr = &x;
    std::cout << "Value from pointer: " << getValue(ptr) << "\n";
    std::cout << "Value directly: " << getValue(x) << "\n";
    
    // 8. Fold Expressions
    std::cout << "\n8. Fold Expressions:\n";
    std::cout << "Sum: " << sum(1, 2, 3, 4, 5) << "\n";
    printAll("Hello", " ", "from", " ", "fold", " ", "expressions!");
    
    // 9. CRTP
    std::cout << "\n9. CRTP:\n";
    Derived1 d1;
    Derived2 d2;
    d1.interface();
    d2.interface();
    
    std::cout << "\n=== End of Demo ===\n";
    return 0;
}
