#include <algorithm>
#include <iostream>
#include <vector>
#include <numeric>
#include <execution>

// --- Namespace for std::transform (Unary) ---
namespace TransformUnary {
    void run() {
        std::cout << "--- std::transform (Unary) ---\n";
        std::vector<int> vec{ 1, 2, 3, 4 };
        std::vector<int> vec2;

        std::transform(vec.begin(), vec.end(),
            std::back_inserter(vec2),
            [](int n) { return 2 * n; });

        std::cout << "Input vector:  ";
        for (auto i : vec) std::cout << i << ", ";
        std::cout << "\nOutput vector: ";
        for (auto i : vec2) std::cout << i << ", ";
        std::cout << "\n\n";
    }
}

// --- Namespace for std::transform (Binary) ---
namespace TransformBinary {
    void run() {
        std::cout << "--- std::transform (Binary) ---\n";
        std::vector<int> vec{ 1, 2, 3, 4 };
        std::vector<int> vec2{ 5, 6, 7, 8 };
        std::vector<int> vec3;

        // Fixed the syntax error from the original snippet
        std::transform(vec.begin(), vec.end(),
            vec2.begin(),
            std::back_inserter(vec3),
            [](int n1, int n2) { return n1 + n2; });

        std::cout << "First input vector:  ";
        for (auto i : vec) std::cout << i << ", ";
        std::cout << "\nSecond input vector: ";
        for (auto i : vec2) std::cout << i << ", ";
        std::cout << "\nOutput vector:       ";
        for (auto i : vec3) std::cout << i << ", ";
        std::cout << "\n\n";
    }
}

// --- Namespace for std::transform_reduce ---
namespace TransformReduce {
    namespace se = std::execution;

    void run() {
        std::cout << "--- std::transform_reduce ---\n";
        std::vector<int> x{ 1, 2, 3, 4, 5 };
        std::vector<int> y{ 5, 4, 3, 2, 1 };

        auto result = std::transform_reduce(se::par,
            x.begin(), x.end(),
            y.begin(),
            0);

        std::cout << "First vector:  ";
        for (auto i : x) std::cout << i << ", ";
        std::cout << "\nSecond vector: ";
        for (auto i : y) std::cout << i << ", ";
        std::cout << "\nResult is " << result << "\n\n";
    }
}

// --- Namespace for std::inner_product ---
namespace InnerProduct {
    void run() {
        std::cout << "--- std::inner_product ---\n";
        std::vector<int> x{ 1, 2, 3, 4, 5 };
        std::vector<int> y{ 5, 4, 3, 2, 1 };

        auto result = std::inner_product(x.begin(), x.end(),
            y.begin(),
            0);

        std::cout << "First vector:  ";
        for (auto i : x) std::cout << i << ", ";
        std::cout << "\nSecond vector: ";
        for (auto i : y) std::cout << i << ", ";
        std::cout << "\nResult is " << result << "\n\n";
    }
}

// --- Main Execution ---
int main() {
    TransformUnary::run();
    TransformBinary::run();
    TransformReduce::run();
    InnerProduct::run();

    return 0;
}