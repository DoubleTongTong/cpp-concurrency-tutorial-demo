#include <numeric>
#include <iostream>
#include <vector>
#include <execution>
#include <string>

namespace se = std::execution;

// 打印分隔符的辅助函数
void print_header(const std::string& title) {
    std::cout << "\n--- " << title << " ---\n";
}

// 1. std::accumulate 示例
namespace example_accumulate {
    void run() {
        print_header("std::accumulate");
        std::vector<int> vec{ 0, 1, 2, 3, 4, 5, 6, 7 };

        std::cout << "Vector elements: ";
        for (auto i : vec) std::cout << i << ", ";
        std::cout << '\n';

        auto sum = std::accumulate(vec.begin(), vec.end(), 0);
        std::cout << "The sum of the elements is " << sum << '\n';
    }
}

// 2. std::reduce 示例
namespace example_reduce {
    void run() {
        print_header("std::reduce");
        std::vector<int> vec{ 0, 1, 2, 3, 4, 5, 6, 7 };

        std::cout << "Vector elements: ";
        for (auto i : vec) std::cout << i << ", ";
        std::cout << '\n';

        auto sum = std::reduce(se::par, vec.begin(), vec.end(), 0);
        std::cout << "The sum of the elements is " << sum << '\n';
    }
}

// 3. std::partial_sum 示例
namespace example_partial_sum {
    void run() {
        print_header("std::partial_sum");
        std::vector<int> vec{ 1, 2, 3, 4 };
        std::vector<int> vec2(vec.size());

        std::partial_sum(vec.begin(), vec.end(), vec2.begin());

        std::cout << "Vector elements: ";
        for (auto i : vec) std::cout << i << ", ";
        std::cout << '\n';

        std::cout << "Elements of partial sum vector: ";
        for (auto i : vec2) std::cout << i << ", ";
        std::cout << '\n';
    }
}

// 4. std::inclusive_scan 示例
namespace example_inclusive_scan {
    void run() {
        print_header("std::inclusive_scan");
        std::vector<int> vec{ 1, 2, 3, 4 };
        std::vector<int> vec2(vec.size());

        std::inclusive_scan(se::par, vec.begin(), vec.end(), vec2.begin());

        std::cout << "Vector elements: ";
        for (auto i : vec) std::cout << i << ", ";
        std::cout << '\n';

        std::cout << "Elements of inclusive scan vector: ";
        for (auto i : vec2) std::cout << i << ", ";
        std::cout << '\n';
    }
}

// 5. std::exclusive_scan 示例
namespace example_exclusive_scan {
    void run() {
        print_header("std::exclusive_scan");
        std::vector<int> vec{ 1, 2, 3, 4 };
        std::vector<int> vec2(vec.size());

        std::exclusive_scan(se::par_unseq, vec.begin(), vec.end(), vec2.begin(), -1);

        std::vector<int> vec3{ -1, 1, 2, 3 };
        std::vector<int> vec4(vec.size());
        std::inclusive_scan(vec3.begin(), vec3.end() - 1, vec4.begin()); // 注意：为了逻辑对齐调整了长度

        std::cout << "Vector elements: ";
        for (auto i : vec) std::cout << i << ", ";
        std::cout << '\n';

        std::cout << "Elements of exclusive scan vector: ";
        for (auto i : vec2) std::cout << i << ", ";
        std::cout << '\n';
    }
}

int main() {
    example_accumulate::run();
    example_reduce::run();
    example_partial_sum::run();
    example_inclusive_scan::run();
    example_exclusive_scan::run();

    return 0;
}