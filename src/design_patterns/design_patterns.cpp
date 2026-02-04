#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <map>
#include <functional>

// Design Patterns in Modern C++

// 1. Singleton Pattern
class Logger {
private:
    Logger() {
        std::cout << "Logger instance created\n";
    }
    
    // Delete copy and move operations
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    Logger(Logger&&) = delete;
    Logger& operator=(Logger&&) = delete;
    
public:
    static Logger& getInstance() {
        static Logger instance;  // Thread-safe in C++11
        return instance;
    }
    
    void log(const std::string& message) {
        std::cout << "[LOG] " << message << "\n";
    }
};

void singletonDemo() {
    std::cout << "\n=== Singleton Pattern ===\n";
    
    Logger::getInstance().log("First message");
    Logger::getInstance().log("Second message");
    
    // Both calls use the same instance
}

// 2. Factory Pattern
class Shape {
public:
    virtual ~Shape() = default;
    virtual void draw() const = 0;
};

class Circle : public Shape {
public:
    void draw() const override {
        std::cout << "Drawing Circle\n";
    }
};

class Rectangle : public Shape {
public:
    void draw() const override {
        std::cout << "Drawing Rectangle\n";
    }
};

class Triangle : public Shape {
public:
    void draw() const override {
        std::cout << "Drawing Triangle\n";
    }
};

class ShapeFactory {
public:
    enum class ShapeType { Circle, Rectangle, Triangle };
    
    static std::unique_ptr<Shape> createShape(ShapeType type) {
        switch (type) {
            case ShapeType::Circle:
                return std::make_unique<Circle>();
            case ShapeType::Rectangle:
                return std::make_unique<Rectangle>();
            case ShapeType::Triangle:
                return std::make_unique<Triangle>();
            default:
                return nullptr;
        }
    }
};

void factoryDemo() {
    std::cout << "\n=== Factory Pattern ===\n";
    
    auto circle = ShapeFactory::createShape(ShapeFactory::ShapeType::Circle);
    auto rectangle = ShapeFactory::createShape(ShapeFactory::ShapeType::Rectangle);
    auto triangle = ShapeFactory::createShape(ShapeFactory::ShapeType::Triangle);
    
    circle->draw();
    rectangle->draw();
    triangle->draw();
}

// 3. Observer Pattern
class Observer {
public:
    virtual ~Observer() = default;
    virtual void update(const std::string& message) = 0;
};

class Subject {
private:
    std::vector<Observer*> observers_;
    
public:
    void attach(Observer* observer) {
        observers_.push_back(observer);
    }
    
    void detach(Observer* observer) {
        observers_.erase(
            std::remove(observers_.begin(), observers_.end(), observer),
            observers_.end()
        );
    }
    
    void notify(const std::string& message) {
        for (auto* observer : observers_) {
            observer->update(message);
        }
    }
};

class ConcreteObserver : public Observer {
private:
    std::string name_;
    
public:
    explicit ConcreteObserver(const std::string& name) : name_(name) {}
    
    void update(const std::string& message) override {
        std::cout << "Observer " << name_ << " received: " << message << "\n";
    }
};

void observerDemo() {
    std::cout << "\n=== Observer Pattern ===\n";
    
    Subject subject;
    ConcreteObserver obs1("A");
    ConcreteObserver obs2("B");
    ConcreteObserver obs3("C");
    
    subject.attach(&obs1);
    subject.attach(&obs2);
    subject.attach(&obs3);
    
    subject.notify("Event 1 occurred");
    
    subject.detach(&obs2);
    
    subject.notify("Event 2 occurred");
}

// 4. Strategy Pattern
class SortStrategy {
public:
    virtual ~SortStrategy() = default;
    virtual void sort(std::vector<int>& data) const = 0;
};

class BubbleSort : public SortStrategy {
public:
    void sort(std::vector<int>& data) const override {
        std::cout << "Sorting using Bubble Sort\n";
        // Simplified bubble sort
        for (size_t i = 0; i < data.size(); ++i) {
            for (size_t j = 0; j < data.size() - 1; ++j) {
                if (data[j] > data[j + 1]) {
                    std::swap(data[j], data[j + 1]);
                }
            }
        }
    }
};

class QuickSort : public SortStrategy {
public:
    void sort(std::vector<int>& data) const override {
        std::cout << "Sorting using Quick Sort\n";
        // Using std::sort as a stand-in for quick sort
        std::sort(data.begin(), data.end());
    }
};

class Sorter {
private:
    std::unique_ptr<SortStrategy> strategy_;
    
public:
    void setStrategy(std::unique_ptr<SortStrategy> strategy) {
        strategy_ = std::move(strategy);
    }
    
    void performSort(std::vector<int>& data) {
        if (strategy_) {
            strategy_->sort(data);
        }
    }
};

void strategyDemo() {
    std::cout << "\n=== Strategy Pattern ===\n";
    
    std::vector<int> data1 = {5, 2, 8, 1, 9};
    std::vector<int> data2 = {5, 2, 8, 1, 9};
    
    Sorter sorter;
    
    sorter.setStrategy(std::make_unique<BubbleSort>());
    sorter.performSort(data1);
    std::cout << "Result: ";
    for (auto n : data1) std::cout << n << " ";
    std::cout << "\n";
    
    sorter.setStrategy(std::make_unique<QuickSort>());
    sorter.performSort(data2);
    std::cout << "Result: ";
    for (auto n : data2) std::cout << n << " ";
    std::cout << "\n";
}

// 5. Builder Pattern
class Computer {
private:
    std::string cpu_;
    std::string ram_;
    std::string storage_;
    std::string gpu_;
    
public:
    void setCPU(const std::string& cpu) { cpu_ = cpu; }
    void setRAM(const std::string& ram) { ram_ = ram; }
    void setStorage(const std::string& storage) { storage_ = storage; }
    void setGPU(const std::string& gpu) { gpu_ = gpu; }
    
    void display() const {
        std::cout << "Computer Configuration:\n";
        std::cout << "  CPU: " << cpu_ << "\n";
        std::cout << "  RAM: " << ram_ << "\n";
        std::cout << "  Storage: " << storage_ << "\n";
        std::cout << "  GPU: " << gpu_ << "\n";
    }
};

class ComputerBuilder {
private:
    Computer computer_;
    
public:
    ComputerBuilder& withCPU(const std::string& cpu) {
        computer_.setCPU(cpu);
        return *this;
    }
    
    ComputerBuilder& withRAM(const std::string& ram) {
        computer_.setRAM(ram);
        return *this;
    }
    
    ComputerBuilder& withStorage(const std::string& storage) {
        computer_.setStorage(storage);
        return *this;
    }
    
    ComputerBuilder& withGPU(const std::string& gpu) {
        computer_.setGPU(gpu);
        return *this;
    }
    
    Computer build() {
        return computer_;
    }
};

void builderDemo() {
    std::cout << "\n=== Builder Pattern ===\n";
    
    Computer computer = ComputerBuilder()
        .withCPU("Intel i9")
        .withRAM("32GB DDR4")
        .withStorage("1TB NVMe SSD")
        .withGPU("NVIDIA RTX 3080")
        .build();
    
    computer.display();
}

// 6. Adapter Pattern
class LegacyRectangle {
public:
    void draw(int x1, int y1, int x2, int y2) {
        std::cout << "Legacy Rectangle: (" << x1 << "," << y1 
                  << ") to (" << x2 << "," << y2 << ")\n";
    }
};

class ModernShape {
public:
    virtual ~ModernShape() = default;
    virtual void draw(int x, int y, int width, int height) = 0;
};

class RectangleAdapter : public ModernShape {
private:
    LegacyRectangle legacy_;
    
public:
    void draw(int x, int y, int width, int height) override {
        legacy_.draw(x, y, x + width, y + height);
    }
};

void adapterDemo() {
    std::cout << "\n=== Adapter Pattern ===\n";
    
    std::unique_ptr<ModernShape> shape = std::make_unique<RectangleAdapter>();
    shape->draw(10, 20, 100, 50);
}

int main() {
    std::cout << "=== Design Patterns in Modern C++ ===\n";
    
    singletonDemo();
    factoryDemo();
    observerDemo();
    strategyDemo();
    builderDemo();
    adapterDemo();
    
    std::cout << "\n=== End of Demo ===\n";
    return 0;
}
