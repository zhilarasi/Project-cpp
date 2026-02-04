#include <iostream>
#include <vector>
#include <string>
#include <utility>

// Demonstrates move semantics and perfect forwarding

class Buffer {
private:
    size_t size_;
    int* data_;

public:
    // Constructor
    explicit Buffer(size_t size) : size_(size), data_(new int[size]) {
        std::cout << "Constructor: Allocated " << size_ << " elements\n";
    }

    // Destructor
    ~Buffer() {
        delete[] data_;
        std::cout << "Destructor: Freed memory\n";
    }

    // Copy Constructor
    Buffer(const Buffer& other) : size_(other.size_), data_(new int[other.size_]) {
        std::copy(other.data_, other.data_ + size_, data_);
        std::cout << "Copy Constructor: Deep copy of " << size_ << " elements\n";
    }

    // Move Constructor (C++11)
    Buffer(Buffer&& other) noexcept : size_(other.size_), data_(other.data_) {
        other.size_ = 0;
        other.data_ = nullptr;
        std::cout << "Move Constructor: Transferred ownership\n";
    }

    // Copy Assignment
    Buffer& operator=(const Buffer& other) {
        if (this != &other) {
            delete[] data_;
            size_ = other.size_;
            data_ = new int[size_];
            std::copy(other.data_, other.data_ + size_, data_);
            std::cout << "Copy Assignment: Deep copy\n";
        }
        return *this;
    }

    // Move Assignment (C++11)
    Buffer& operator=(Buffer&& other) noexcept {
        if (this != &other) {
            delete[] data_;
            size_ = other.size_;
            data_ = other.data_;
            other.size_ = 0;
            other.data_ = nullptr;
            std::cout << "Move Assignment: Transferred ownership\n";
        }
        return *this;
    }

    size_t size() const { return size_; }
};

// Perfect Forwarding Example - Forward declarations
void process(const std::string& str);
void process(std::string&& str);

template<typename T>
void wrapper(T&& arg) {
    // Perfect forwarding preserves the value category (lvalue/rvalue)
    process(std::forward<T>(arg));
}

void process(const std::string& str) {
    std::cout << "Processing lvalue: " << str << "\n";
}

void process(std::string&& str) {
    std::cout << "Processing rvalue: " << str << "\n";
}

int main() {
    std::cout << "=== Move Semantics Demo ===\n\n";
    
    // 1. Basic move semantics
    std::cout << "1. Creating buffer b1:\n";
    Buffer b1(1000);
    
    std::cout << "\n2. Move constructing b2 from b1:\n";
    Buffer b2(std::move(b1));  // b1 is now in a valid but unspecified state
    
    std::cout << "\n3. Creating buffer b3:\n";
    Buffer b3(500);
    
    std::cout << "\n4. Move assigning b3 to b2:\n";
    b2 = std::move(b3);  // b3 is now in a valid but unspecified state
    
    // 2. Vector with move semantics
    std::cout << "\n=== Vector Move Demo ===\n";
    std::vector<Buffer> vec;
    vec.reserve(3);
    
    std::cout << "\nAdding buffer to vector:\n";
    vec.push_back(Buffer(100));  // Temporary moved into vector
    
    // 3. Perfect Forwarding
    std::cout << "\n=== Perfect Forwarding Demo ===\n";
    std::string s = "lvalue string";
    wrapper(s);  // Forwards as lvalue
    wrapper(std::string("rvalue string"));  // Forwards as rvalue
    
    std::cout << "\n=== End of Demo ===\n";
    return 0;
}
