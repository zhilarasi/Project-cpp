#!/bin/bash
# Build and run script for Advanced C++ Examples

set -e  # Exit on error

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

echo -e "${BLUE}=== Advanced C++ Examples Build Script ===${NC}\n"

# Create build directory
if [ ! -d "build" ]; then
    echo -e "${YELLOW}Creating build directory...${NC}"
    mkdir -p build
fi

# Navigate to build directory
cd build

# Configure with CMake
echo -e "${YELLOW}Configuring with CMake...${NC}"
cmake .. || { echo -e "${RED}CMake configuration failed!${NC}"; exit 1; }

# Build all examples
echo -e "${YELLOW}Building all examples...${NC}"
cmake --build . --target all_examples -j$(nproc) || { echo -e "${RED}Build failed!${NC}"; exit 1; }

echo -e "\n${GREEN}Build successful!${NC}\n"

# Function to run an example
run_example() {
    local name=$1
    local description=$2
    
    echo -e "${BLUE}═══════════════════════════════════════════════════════════${NC}"
    echo -e "${BLUE}Running: ${description}${NC}"
    echo -e "${BLUE}═══════════════════════════════════════════════════════════${NC}"
    
    if [ -f "./$name" ]; then
        ./"$name"
        echo ""
    else
        echo -e "${RED}Executable $name not found!${NC}"
    fi
}

# Check if user wants to run a specific example
if [ $# -eq 0 ]; then
    echo -e "${YELLOW}Available examples:${NC}"
    echo "  1. move_semantics"
    echo "  2. smart_pointers"
    echo "  3. template_metaprogramming"
    echo "  4. modern_cpp"
    echo "  5. stl_algorithms"
    echo "  6. concurrency"
    echo "  7. raii"
    echo "  8. design_patterns"
    echo "  all - Run all examples"
    echo ""
    read -p "Enter example name or number (or 'all'): " choice
    
    case $choice in
        1|move_semantics)
            run_example "move_semantics" "Move Semantics and Perfect Forwarding"
            ;;
        2|smart_pointers)
            run_example "smart_pointers" "Smart Pointers"
            ;;
        3|template_metaprogramming)
            run_example "template_metaprogramming" "Template Metaprogramming"
            ;;
        4|modern_cpp)
            run_example "modern_cpp" "Modern C++ Features"
            ;;
        5|stl_algorithms)
            run_example "stl_algorithms" "Advanced STL Algorithms"
            ;;
        6|concurrency)
            run_example "concurrency" "Concurrency and Multithreading"
            ;;
        7|raii)
            run_example "raii" "RAII (Resource Acquisition Is Initialization)"
            ;;
        8|design_patterns)
            run_example "design_patterns" "Design Patterns"
            ;;
        all)
            run_example "move_semantics" "Move Semantics and Perfect Forwarding"
            run_example "smart_pointers" "Smart Pointers"
            run_example "template_metaprogramming" "Template Metaprogramming"
            run_example "modern_cpp" "Modern C++ Features"
            run_example "stl_algorithms" "Advanced STL Algorithms"
            run_example "concurrency" "Concurrency and Multithreading"
            run_example "raii" "RAII (Resource Acquisition Is Initialization)"
            run_example "design_patterns" "Design Patterns"
            ;;
        *)
            echo -e "${RED}Invalid choice!${NC}"
            exit 1
            ;;
    esac
else
    # Run the specified example
    case $1 in
        move_semantics|smart_pointers|template_metaprogramming|modern_cpp|stl_algorithms|concurrency|raii|design_patterns)
            run_example "$1" "$1"
            ;;
        all)
            run_example "move_semantics" "Move Semantics and Perfect Forwarding"
            run_example "smart_pointers" "Smart Pointers"
            run_example "template_metaprogramming" "Template Metaprogramming"
            run_example "modern_cpp" "Modern C++ Features"
            run_example "stl_algorithms" "Advanced STL Algorithms"
            run_example "concurrency" "Concurrency and Multithreading"
            run_example "raii" "RAII (Resource Acquisition Is Initialization)"
            run_example "design_patterns" "Design Patterns"
            ;;
        *)
            echo -e "${RED}Unknown example: $1${NC}"
            echo "Available: move_semantics, smart_pointers, template_metaprogramming, modern_cpp, stl_algorithms, concurrency, raii, design_patterns, all"
            exit 1
            ;;
    esac
fi

echo -e "${GREEN}Done!${NC}"
