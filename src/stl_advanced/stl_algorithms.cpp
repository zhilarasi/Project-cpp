#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <iterator>
#include <functional>
#include <string>

// Advanced STL Algorithms and Custom Iterators

// Custom Iterator Example
template<typename T>
class RangeIterator {
private:
    T current_;
    T step_;
    
public:
    using iterator_category = std::forward_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = T*;
    using reference = T&;
    
    RangeIterator(T start, T step) : current_(start), step_(step) {}
    
    T operator*() const { return current_; }
    
    RangeIterator& operator++() {
        current_ += step_;
        return *this;
    }
    
    RangeIterator operator++(int) {
        RangeIterator temp = *this;
        ++(*this);
        return temp;
    }
    
    bool operator==(const RangeIterator& other) const {
        return current_ >= other.current_;
    }
    
    bool operator!=(const RangeIterator& other) const {
        return !(*this == other);
    }
};

class Range {
private:
    int start_;
    int end_;
    int step_;
    
public:
    Range(int start, int end, int step = 1) 
        : start_(start), end_(end), step_(step) {}
    
    RangeIterator<int> begin() const {
        return RangeIterator<int>(start_, step_);
    }
    
    RangeIterator<int> end() const {
        return RangeIterator<int>(end_, step_);
    }
};

void customIteratorDemo() {
    std::cout << "\n=== Custom Iterator ===\n";
    
    std::cout << "Range(0, 10, 2): ";
    for (int i : Range(0, 10, 2)) {
        std::cout << i << " ";
    }
    std::cout << "\n";
}

void algorithmDemo() {
    std::cout << "\n=== STL Algorithms ===\n";
    
    std::vector<int> numbers = {5, 2, 8, 1, 9, 3, 7, 4, 6};
    
    // 1. Transform
    std::cout << "\n1. Transform (square each element):\n";
    std::vector<int> squared(numbers.size());
    std::transform(numbers.begin(), numbers.end(), squared.begin(),
                   [](int x) { return x * x; });
    for (auto n : squared) std::cout << n << " ";
    std::cout << "\n";
    
    // 2. Accumulate
    std::cout << "\n2. Accumulate (sum):\n";
    int sum = std::accumulate(numbers.begin(), numbers.end(), 0);
    std::cout << "Sum: " << sum << "\n";
    
    // Product
    int product = std::accumulate(numbers.begin(), numbers.end(), 1,
                                   std::multiplies<int>());
    std::cout << "Product: " << product << "\n";
    
    // 3. Partial Sum
    std::cout << "\n3. Partial Sum:\n";
    std::vector<int> partial(numbers.size());
    std::partial_sum(numbers.begin(), numbers.end(), partial.begin());
    for (auto n : partial) std::cout << n << " ";
    std::cout << "\n";
    
    // 4. Adjacent Difference
    std::cout << "\n4. Adjacent Difference:\n";
    std::vector<int> diff(numbers.size());
    std::adjacent_difference(numbers.begin(), numbers.end(), diff.begin());
    for (auto n : diff) std::cout << n << " ";
    std::cout << "\n";
    
    // 5. Find_if
    std::cout << "\n5. Find_if (first element > 5):\n";
    auto it = std::find_if(numbers.begin(), numbers.end(),
                           [](int x) { return x > 5; });
    if (it != numbers.end()) {
        std::cout << "Found: " << *it << "\n";
    }
    
    // 6. Count_if
    std::cout << "\n6. Count_if (count elements > 5):\n";
    int count = std::count_if(numbers.begin(), numbers.end(),
                              [](int x) { return x > 5; });
    std::cout << "Count: " << count << "\n";
    
    // 7. Partition
    std::cout << "\n7. Partition (even numbers first):\n";
    std::vector<int> nums = numbers;
    std::partition(nums.begin(), nums.end(), [](int x) { return x % 2 == 0; });
    for (auto n : nums) std::cout << n << " ";
    std::cout << "\n";
    
    // 8. Remove_if (doesn't actually remove, returns new end)
    std::cout << "\n8. Remove_if (remove odd numbers):\n";
    nums = numbers;
    auto new_end = std::remove_if(nums.begin(), nums.end(),
                                   [](int x) { return x % 2 != 0; });
    nums.erase(new_end, nums.end());
    for (auto n : nums) std::cout << n << " ";
    std::cout << "\n";
    
    // 9. Unique (removes consecutive duplicates)
    std::cout << "\n9. Unique:\n";
    std::vector<int> with_dupes = {1, 1, 2, 2, 3, 3, 3, 4, 5, 5};
    auto unique_end = std::unique(with_dupes.begin(), with_dupes.end());
    with_dupes.erase(unique_end, with_dupes.end());
    for (auto n : with_dupes) std::cout << n << " ";
    std::cout << "\n";
    
    // 10. Binary Search (requires sorted sequence)
    std::cout << "\n10. Binary Search:\n";
    std::vector<int> sorted = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    bool found = std::binary_search(sorted.begin(), sorted.end(), 5);
    std::cout << "5 found: " << (found ? "yes" : "no") << "\n";
    
    // 11. Lower_bound and Upper_bound
    std::cout << "\n11. Lower_bound and Upper_bound:\n";
    auto lower = std::lower_bound(sorted.begin(), sorted.end(), 5);
    auto upper = std::upper_bound(sorted.begin(), sorted.end(), 5);
    std::cout << "Lower bound index: " << (lower - sorted.begin()) << "\n";
    std::cout << "Upper bound index: " << (upper - sorted.begin()) << "\n";
    
    // 12. Set operations
    std::cout << "\n12. Set Operations:\n";
    std::vector<int> set1 = {1, 2, 3, 4, 5};
    std::vector<int> set2 = {4, 5, 6, 7, 8};
    std::vector<int> result;
    
    // Union
    std::set_union(set1.begin(), set1.end(), set2.begin(), set2.end(),
                   std::back_inserter(result));
    std::cout << "Union: ";
    for (auto n : result) std::cout << n << " ";
    std::cout << "\n";
    
    // Intersection
    result.clear();
    std::set_intersection(set1.begin(), set1.end(), set2.begin(), set2.end(),
                          std::back_inserter(result));
    std::cout << "Intersection: ";
    for (auto n : result) std::cout << n << " ";
    std::cout << "\n";
    
    // 13. Generate
    std::cout << "\n13. Generate:\n";
    std::vector<int> generated(10);
    int value = 0;
    std::generate(generated.begin(), generated.end(), [&value]() { return value++; });
    for (auto n : generated) std::cout << n << " ";
    std::cout << "\n";
}

void iteratorAdapterDemo() {
    std::cout << "\n=== Iterator Adapters ===\n";
    
    std::vector<int> vec = {1, 2, 3, 4, 5};
    
    // 1. Back Inserter
    std::cout << "\n1. Back Inserter:\n";
    std::vector<int> dest;
    std::copy(vec.begin(), vec.end(), std::back_inserter(dest));
    for (auto n : dest) std::cout << n << " ";
    std::cout << "\n";
    
    // 2. Reverse Iterator
    std::cout << "\n2. Reverse Iterator:\n";
    for (auto it = vec.rbegin(); it != vec.rend(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << "\n";
    
    // 3. Move Iterator
    std::cout << "\n3. Move Iterator:\n";
    std::vector<std::string> strings = {"Hello", "World", "!"};
    std::vector<std::string> moved(
        std::make_move_iterator(strings.begin()),
        std::make_move_iterator(strings.end())
    );
    std::cout << "Moved strings: ";
    for (const auto& s : moved) std::cout << s << " ";
    std::cout << "\n";
}

int main() {
    std::cout << "=== Advanced STL Algorithms and Iterators ===\n";
    
    customIteratorDemo();
    algorithmDemo();
    iteratorAdapterDemo();
    
    std::cout << "\n=== End of Demo ===\n";
    return 0;
}
