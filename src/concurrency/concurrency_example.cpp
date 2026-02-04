#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <future>
#include <chrono>
#include <vector>
#include <queue>
#include <atomic>

// Concurrency and Multithreading in C++

// 1. Basic Thread Example
void basicThreadDemo() {
    std::cout << "\n=== Basic Thread Demo ===\n";
    
    auto printMessage = [](const std::string& msg, int count) {
        for (int i = 0; i < count; ++i) {
            std::cout << msg << " " << i << "\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    };
    
    std::thread t1(printMessage, "Thread 1:", 3);
    std::thread t2(printMessage, "Thread 2:", 3);
    
    t1.join();  // Wait for t1 to finish
    t2.join();  // Wait for t2 to finish
}

// 2. Mutex for Thread Safety
class Counter {
private:
    int value_;
    mutable std::mutex mutex_;
    
public:
    Counter() : value_(0) {}
    
    void increment() {
        std::lock_guard<std::mutex> lock(mutex_);
        ++value_;
    }
    
    int getValue() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return value_;
    }
};

void mutexDemo() {
    std::cout << "\n=== Mutex Demo ===\n";
    
    Counter counter;
    std::vector<std::thread> threads;
    
    // Create 10 threads, each incrementing 1000 times
    for (int i = 0; i < 10; ++i) {
        threads.emplace_back([&counter]() {
            for (int j = 0; j < 1000; ++j) {
                counter.increment();
            }
        });
    }
    
    // Wait for all threads
    for (auto& t : threads) {
        t.join();
    }
    
    std::cout << "Final counter value: " << counter.getValue() << "\n";
    std::cout << "Expected: 10000\n";
}

// 3. Condition Variable - Producer-Consumer
class Queue {
private:
    std::queue<int> queue_;
    std::mutex mutex_;
    std::condition_variable cv_;
    bool done_ = false;
    
public:
    void produce(int value) {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            queue_.push(value);
        }
        cv_.notify_one();
    }
    
    bool consume(int& value) {
        std::unique_lock<std::mutex> lock(mutex_);
        cv_.wait(lock, [this] { return !queue_.empty() || done_; });
        
        if (queue_.empty()) {
            return false;  // Done producing
        }
        
        value = queue_.front();
        queue_.pop();
        return true;
    }
    
    void setDone() {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            done_ = true;
        }
        cv_.notify_all();
    }
};

void conditionVariableDemo() {
    std::cout << "\n=== Condition Variable Demo (Producer-Consumer) ===\n";
    
    Queue queue;
    
    // Producer thread
    std::thread producer([&queue]() {
        for (int i = 0; i < 10; ++i) {
            queue.produce(i);
            std::cout << "Produced: " << i << "\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        queue.setDone();
    });
    
    // Consumer thread
    std::thread consumer([&queue]() {
        int value;
        while (queue.consume(value)) {
            std::cout << "Consumed: " << value << "\n";
        }
    });
    
    producer.join();
    consumer.join();
}

// 4. std::async and std::future
int computeSquare(int x) {
    std::this_thread::sleep_for(std::chrono::seconds(1));
    return x * x;
}

void asyncDemo() {
    std::cout << "\n=== std::async and std::future Demo ===\n";
    
    // Launch async task
    std::future<int> result = std::async(std::launch::async, computeSquare, 5);
    
    std::cout << "Computing square of 5...\n";
    
    // Do other work while computation happens
    std::cout << "Doing other work...\n";
    
    // Get result (blocks if not ready)
    int value = result.get();
    std::cout << "Square of 5 is: " << value << "\n";
    
    // Multiple async tasks
    std::vector<std::future<int>> futures;
    for (int i = 1; i <= 5; ++i) {
        futures.push_back(std::async(std::launch::async, computeSquare, i));
    }
    
    std::cout << "\nResults: ";
    for (auto& f : futures) {
        std::cout << f.get() << " ";
    }
    std::cout << "\n";
}

// 5. std::promise
void promiseDemo() {
    std::cout << "\n=== std::promise Demo ===\n";
    
    std::promise<int> promise;
    std::future<int> future = promise.get_future();
    
    std::thread worker([&promise]() {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        promise.set_value(42);
    });
    
    std::cout << "Waiting for result...\n";
    int result = future.get();
    std::cout << "Result: " << result << "\n";
    
    worker.join();
}

// 6. std::atomic
void atomicDemo() {
    std::cout << "\n=== std::atomic Demo ===\n";
    
    std::atomic<int> counter(0);
    std::vector<std::thread> threads;
    
    // Create 10 threads, each incrementing 1000 times
    for (int i = 0; i < 10; ++i) {
        threads.emplace_back([&counter]() {
            for (int j = 0; j < 1000; ++j) {
                counter++;  // Atomic operation, no mutex needed
            }
        });
    }
    
    for (auto& t : threads) {
        t.join();
    }
    
    std::cout << "Final atomic counter value: " << counter.load() << "\n";
    std::cout << "Expected: 10000\n";
}

// 7. Thread Pool (simplified version)
class ThreadPool {
private:
    std::vector<std::thread> threads_;
    std::queue<std::function<void()>> tasks_;
    std::mutex mutex_;
    std::condition_variable cv_;
    bool stop_ = false;
    
public:
    explicit ThreadPool(size_t numThreads) {
        for (size_t i = 0; i < numThreads; ++i) {
            threads_.emplace_back([this] {
                while (true) {
                    std::function<void()> task;
                    {
                        std::unique_lock<std::mutex> lock(mutex_);
                        cv_.wait(lock, [this] { return stop_ || !tasks_.empty(); });
                        
                        if (stop_ && tasks_.empty()) {
                            return;
                        }
                        
                        task = std::move(tasks_.front());
                        tasks_.pop();
                    }
                    task();
                }
            });
        }
    }
    
    ~ThreadPool() {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            stop_ = true;
        }
        cv_.notify_all();
        for (auto& thread : threads_) {
            thread.join();
        }
    }
    
    void enqueue(std::function<void()> task) {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            tasks_.push(std::move(task));
        }
        cv_.notify_one();
    }
};

void threadPoolDemo() {
    std::cout << "\n=== Thread Pool Demo ===\n";
    
    ThreadPool pool(4);  // 4 worker threads
    
    for (int i = 0; i < 10; ++i) {
        pool.enqueue([i] {
            std::cout << "Task " << i << " executed by thread " 
                      << std::this_thread::get_id() << "\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        });
    }
    
    std::this_thread::sleep_for(std::chrono::seconds(2));
}

int main() {
    std::cout << "=== Concurrency and Multithreading in C++ ===\n";
    
    basicThreadDemo();
    mutexDemo();
    conditionVariableDemo();
    asyncDemo();
    promiseDemo();
    atomicDemo();
    threadPoolDemo();
    
    std::cout << "\n=== End of Demo ===\n";
    return 0;
}
