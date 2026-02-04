#include <iostream>
#include <memory>
#include <fstream>
#include <string>
#include <mutex>

// RAII (Resource Acquisition Is Initialization) Examples

// 1. Basic RAII with File Handle
class FileHandle {
private:
    FILE* file_;
    
public:
    explicit FileHandle(const char* filename, const char* mode) {
        file_ = fopen(filename, mode);
        if (!file_) {
            throw std::runtime_error("Failed to open file");
        }
        std::cout << "File opened: " << filename << "\n";
    }
    
    ~FileHandle() {
        if (file_) {
            fclose(file_);
            std::cout << "File closed\n";
        }
    }
    
    // Delete copy operations
    FileHandle(const FileHandle&) = delete;
    FileHandle& operator=(const FileHandle&) = delete;
    
    // Allow move operations
    FileHandle(FileHandle&& other) noexcept : file_(other.file_) {
        other.file_ = nullptr;
    }
    
    FileHandle& operator=(FileHandle&& other) noexcept {
        if (this != &other) {
            if (file_) {
                fclose(file_);
            }
            file_ = other.file_;
            other.file_ = nullptr;
        }
        return *this;
    }
    
    FILE* get() const { return file_; }
};

void fileHandleDemo() {
    std::cout << "\n=== RAII File Handle Demo ===\n";
    
    try {
        FileHandle file("/tmp/test_raii.txt", "w");
        fprintf(file.get(), "Hello RAII!\n");
        
        // File is automatically closed when 'file' goes out of scope
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }
    
    std::cout << "File handle went out of scope\n";
}

// 2. RAII with Dynamic Memory
template<typename T>
class SimpleUniquePtr {
private:
    T* ptr_;
    
public:
    explicit SimpleUniquePtr(T* ptr = nullptr) : ptr_(ptr) {
        std::cout << "SimpleUniquePtr acquired resource\n";
    }
    
    ~SimpleUniquePtr() {
        delete ptr_;
        std::cout << "SimpleUniquePtr released resource\n";
    }
    
    // Delete copy operations
    SimpleUniquePtr(const SimpleUniquePtr&) = delete;
    SimpleUniquePtr& operator=(const SimpleUniquePtr&) = delete;
    
    // Move operations
    SimpleUniquePtr(SimpleUniquePtr&& other) noexcept : ptr_(other.ptr_) {
        other.ptr_ = nullptr;
    }
    
    SimpleUniquePtr& operator=(SimpleUniquePtr&& other) noexcept {
        if (this != &other) {
            delete ptr_;
            ptr_ = other.ptr_;
            other.ptr_ = nullptr;
        }
        return *this;
    }
    
    T* operator->() const { return ptr_; }
    T& operator*() const { return *ptr_; }
    T* get() const { return ptr_; }
};

void uniquePtrDemo() {
    std::cout << "\n=== RAII SimpleUniquePtr Demo ===\n";
    
    {
        SimpleUniquePtr<int> ptr(new int(42));
        std::cout << "Value: " << *ptr << "\n";
        
        // Memory is automatically freed when 'ptr' goes out of scope
    }
    
    std::cout << "SimpleUniquePtr went out of scope\n";
}

// 3. RAII Lock Guard
class SimpleLockGuard {
private:
    std::mutex& mutex_;
    
public:
    explicit SimpleLockGuard(std::mutex& mtx) : mutex_(mtx) {
        mutex_.lock();
        std::cout << "Mutex locked\n";
    }
    
    ~SimpleLockGuard() {
        mutex_.unlock();
        std::cout << "Mutex unlocked\n";
    }
    
    // Delete copy and move operations
    SimpleLockGuard(const SimpleLockGuard&) = delete;
    SimpleLockGuard& operator=(const SimpleLockGuard&) = delete;
};

void lockGuardDemo() {
    std::cout << "\n=== RAII Lock Guard Demo ===\n";
    
    std::mutex mtx;
    
    {
        SimpleLockGuard lock(mtx);
        std::cout << "Critical section\n";
        
        // Mutex is automatically unlocked when 'lock' goes out of scope
    }
    
    std::cout << "Lock guard went out of scope\n";
}

// 4. RAII Timer
class Timer {
private:
    std::string name_;
    std::chrono::time_point<std::chrono::high_resolution_clock> start_;
    
public:
    explicit Timer(const std::string& name) : name_(name) {
        start_ = std::chrono::high_resolution_clock::now();
        std::cout << "Timer '" << name_ << "' started\n";
    }
    
    ~Timer() {
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start_);
        std::cout << "Timer '" << name_ << "' elapsed: " 
                  << duration.count() << " microseconds\n";
    }
};

void timerDemo() {
    std::cout << "\n=== RAII Timer Demo ===\n";
    
    {
        Timer timer("Operation");
        
        // Simulate some work
        int sum = 0;
        for (int i = 0; i < 1000000; ++i) {
            sum += i;
        }
        
        std::cout << "Work completed (sum: " << sum << ")\n";
        
        // Timer automatically prints elapsed time when going out of scope
    }
}

// 5. RAII Connection Manager
class DatabaseConnection {
private:
    std::string connectionString_;
    bool connected_;
    
public:
    explicit DatabaseConnection(const std::string& connStr) 
        : connectionString_(connStr), connected_(false) {
        // Simulate connection
        std::cout << "Connecting to database: " << connectionString_ << "\n";
        connected_ = true;
    }
    
    ~DatabaseConnection() {
        if (connected_) {
            std::cout << "Disconnecting from database\n";
            connected_ = false;
        }
    }
    
    // Delete copy operations
    DatabaseConnection(const DatabaseConnection&) = delete;
    DatabaseConnection& operator=(const DatabaseConnection&) = delete;
    
    void executeQuery(const std::string& query) {
        if (connected_) {
            std::cout << "Executing query: " << query << "\n";
        }
    }
};

void connectionDemo() {
    std::cout << "\n=== RAII Database Connection Demo ===\n";
    
    {
        DatabaseConnection conn("server=localhost;database=test");
        conn.executeQuery("SELECT * FROM users");
        conn.executeQuery("INSERT INTO logs VALUES ('event')");
        
        // Connection is automatically closed when 'conn' goes out of scope
    }
    
    std::cout << "Connection went out of scope\n";
}

// 6. Scope Guard (Generic RAII)
template<typename Func>
class ScopeGuard {
private:
    Func func_;
    bool active_;
    
public:
    explicit ScopeGuard(Func f) : func_(std::move(f)), active_(true) {}
    
    ~ScopeGuard() {
        if (active_) {
            func_();
        }
    }
    
    void dismiss() {
        active_ = false;
    }
    
    ScopeGuard(const ScopeGuard&) = delete;
    ScopeGuard& operator=(const ScopeGuard&) = delete;
    
    ScopeGuard(ScopeGuard&& other) noexcept 
        : func_(std::move(other.func_)), active_(other.active_) {
        other.active_ = false;
    }
};

template<typename Func>
ScopeGuard<Func> makeScopeGuard(Func f) {
    return ScopeGuard<Func>(std::move(f));
}

void scopeGuardDemo() {
    std::cout << "\n=== RAII Scope Guard Demo ===\n";
    
    int* resource = new int(100);
    
    auto guard = makeScopeGuard([resource]() {
        delete resource;
        std::cout << "Scope guard cleaned up resource\n";
    });
    
    std::cout << "Using resource: " << *resource << "\n";
    
    // Resource is automatically cleaned up when 'guard' goes out of scope
}

int main() {
    std::cout << "=== RAII (Resource Acquisition Is Initialization) ===\n";
    
    fileHandleDemo();
    uniquePtrDemo();
    lockGuardDemo();
    timerDemo();
    connectionDemo();
    scopeGuardDemo();
    
    std::cout << "\n=== End of Demo ===\n";
    return 0;
}
