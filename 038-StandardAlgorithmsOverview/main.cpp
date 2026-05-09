#include <algorithm>
#include <vector>
#include <iostream>
#include <execution>

namespace se = std::execution;

// --- 顺序执行策略 (C++17) ---
namespace policies_seq {
    void run() {
        std::cout << "=== policies_seq.cc ===" << std::endl;
        std::vector<int> vec{ 3, 1, 4, 1, 5, 9 };

        // Sort the elements of vec in reverse order
        std::sort(se::seq, vec.begin(), vec.end(), [](int a, int b) {
            return b < a;
            });

        for (auto i : vec) std::cout << i << ',';
        std::cout << "\n\n";
    }
}

// --- 并行执行策略 (带数据竞争) (C++17) ---
namespace policies_par {
    void run() {
        std::cout << "=== policies_par.cc ===" << std::endl;
        std::vector<int> vec(20'000);
        int count = 0;

        std::for_each(se::par, vec.begin(), vec.end(), [&count](int& x) {
            x = ++count;
            });

        for (auto i : vec) std::cout << i << ',';
        std::cout << "\n\n";
    }
}

// --- 矢量化执行策略 (C++20) ---
namespace policies_unseq {
    void run() {
        std::cout << "=== policies_unseq.cc ===" << std::endl;
        std::vector<int> vec{ 3, 1, 4, 1, 5, 9 };

        // Sort the elements of vec in reverse order
        std::sort(se::unseq, vec.begin(), vec.end(), [](int a, int b) {
            return b < a;
            });

        for (auto i : vec) std::cout << i << ',';
        std::cout << "\n\n";
    }
}

// --- 并行且矢量化执行策略 (C++17) ---
namespace policies_par_unseq {
    void run() {
        std::cout << "=== policies_par_unseq.cc ===" << std::endl;
        std::vector<int> vec{ 3, 1, 4, 1, 5, 9 };

        // Sort the elements of vec in reverse order
        std::sort(se::par_unseq, vec.begin(), vec.end(), [](int a, int b) {
            return b < a;
            });

        for (auto i : vec) std::cout << i << ',';
        std::cout << "\n\n";
    }
}

int main() {
    policies_seq::run();
    policies_par::run();
    policies_unseq::run();
    policies_par_unseq::run();

    return 0;
}