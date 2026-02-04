#include <iostream>
#include <memory>
#include <vector>

// Demonstrates unique_ptr, shared_ptr, and weak_ptr

class Resource {
private:
    int id_;
public:
    explicit Resource(int id) : id_(id) {
        std::cout << "Resource " << id_ << " created\n";
    }
    
    ~Resource() {
        std::cout << "Resource " << id_ << " destroyed\n";
    }
    
    void use() const {
        std::cout << "Using Resource " << id_ << "\n";
    }
    
    int getId() const { return id_; }
};

// Custom deleter example
struct FileDeleter {
    void operator()(FILE* file) const {
        if (file) {
            std::cout << "Closing file with custom deleter\n";
            fclose(file);
        }
    }
};

void uniquePtrDemo() {
    std::cout << "\n=== unique_ptr Demo ===\n";
    
    // Basic unique_ptr
    std::unique_ptr<Resource> ptr1(new Resource(1));
    ptr1->use();
    
    // Modern way using make_unique (C++14)
    auto ptr2 = std::make_unique<Resource>(2);
    ptr2->use();
    
    // Ownership transfer
    std::unique_ptr<Resource> ptr3 = std::move(ptr2);  // ptr2 is now null
    if (!ptr2) {
        std::cout << "ptr2 is null after move\n";
    }
    ptr3->use();
    
    // unique_ptr with array
    auto arr = std::make_unique<int[]>(5);
    for (int i = 0; i < 5; ++i) {
        arr[i] = i * 10;
    }
    
    // Custom deleter with unique_ptr
    std::unique_ptr<FILE, FileDeleter> file(fopen("/tmp/test.txt", "w"));
    if (file) {
        fprintf(file.get(), "Hello from unique_ptr with custom deleter!\n");
    }
    // File automatically closed when 'file' goes out of scope
}

void sharedPtrDemo() {
    std::cout << "\n=== shared_ptr Demo ===\n";
    
    // Create shared_ptr
    auto ptr1 = std::make_shared<Resource>(10);
    std::cout << "Reference count: " << ptr1.use_count() << "\n";
    
    {
        // Share ownership
        auto ptr2 = ptr1;
        std::cout << "Reference count after sharing: " << ptr1.use_count() << "\n";
        ptr2->use();
        
        auto ptr3 = ptr1;
        std::cout << "Reference count with 3 owners: " << ptr1.use_count() << "\n";
    }  // ptr2 and ptr3 destroyed here
    
    std::cout << "Reference count after scope exit: " << ptr1.use_count() << "\n";
    ptr1->use();
    
    // shared_ptr in containers
    std::vector<std::shared_ptr<Resource>> vec;
    auto resource = std::make_shared<Resource>(20);
    vec.push_back(resource);
    vec.push_back(resource);
    std::cout << "Reference count after adding to vector twice: " << resource.use_count() << "\n";
}

void weakPtrDemo() {
    std::cout << "\n=== weak_ptr Demo ===\n";
    
    std::weak_ptr<Resource> weak;
    
    {
        auto shared = std::make_shared<Resource>(30);
        weak = shared;  // weak_ptr doesn't increase reference count
        
        std::cout << "shared_ptr use_count: " << shared.use_count() << "\n";
        std::cout << "weak_ptr expired: " << weak.expired() << "\n";
        
        // Lock to get shared_ptr
        if (auto locked = weak.lock()) {
            locked->use();
            std::cout << "Successfully locked weak_ptr\n";
        }
    }  // shared destroyed here
    
    std::cout << "After shared_ptr destroyed, weak_ptr expired: " << weak.expired() << "\n";
    
    if (auto locked = weak.lock()) {
        locked->use();
    } else {
        std::cout << "Cannot lock weak_ptr - resource is gone\n";
    }
}

// Circular reference problem and solution
class Node {
public:
    int value;
    std::shared_ptr<Node> next;
    std::weak_ptr<Node> prev;  // Use weak_ptr to break circular reference
    
    explicit Node(int val) : value(val) {
        std::cout << "Node " << value << " created\n";
    }
    
    ~Node() {
        std::cout << "Node " << value << " destroyed\n";
    }
};

void circularReferenceDemo() {
    std::cout << "\n=== Circular Reference Demo ===\n";
    
    auto node1 = std::make_shared<Node>(1);
    auto node2 = std::make_shared<Node>(2);
    
    node1->next = node2;
    node2->prev = node1;  // weak_ptr prevents circular reference
    
    std::cout << "node1 use_count: " << node1.use_count() << "\n";
    std::cout << "node2 use_count: " << node2.use_count() << "\n";
    
    // Access prev node through weak_ptr
    if (auto prev = node2->prev.lock()) {
        std::cout << "Previous node value: " << prev->value << "\n";
    }
}

int main() {
    std::cout << "=== Smart Pointers in C++ ===\n";
    
    uniquePtrDemo();
    sharedPtrDemo();
    weakPtrDemo();
    circularReferenceDemo();
    
    std::cout << "\n=== End of Demo ===\n";
    return 0;
}
