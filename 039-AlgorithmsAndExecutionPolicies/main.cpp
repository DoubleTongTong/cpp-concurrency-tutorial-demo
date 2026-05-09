#include <algorithm>
#include <vector>
#include <exception>
#include <iostream>
#include <execution>
#include <string>

namespace se = std::execution;

// --- 逻辑版本 1：不带执行策略 ---
namespace NoPolicy {
    void run() {
        std::cout << "=== Running NoPolicy (Standard) ===\n";
        std::vector<int> vec{ 3, 1, 4, 1, 5, 9 };
        try {
            std::sort(vec.begin(), vec.end(), [](int a, int b) {
                throw std::out_of_range("Exception from NoPolicy");
                return a < b;
                });
        }
        catch (const std::exception& e) {
            std::cout << "Caught exception: " << e.what() << '\n';
        }
    }
}

// --- 逻辑版本 2：带执行策略 (std::execution::seq) ---
namespace WithPolicy {
    void run() {
        std::cout << "\n=== Running WithPolicy (std::execution::seq) ===\n";
        std::vector<int> vec{ 3, 1, 4, 1, 5, 9 };
        try {
            // 当提供了执行策略时，如果谓词抛出异常，
            // C++ 标准规定通常会直接调用 std::terminate() 而不是允许传播异常。
            std::sort(se::seq, vec.begin(), vec.end(), [](int a, int b) {
                throw std::out_of_range("Exception from WithPolicy");
                return a < b;
                });
        }
        catch (const std::exception& e) {
            std::cout << "Caught exception: " << e.what() << '\n';
        }
    }
}

int main() {
    // 运行第一个测试
    NoPolicy::run();

    // 运行第二个测试
    // 注意：在大多数编译器实现中，WithPolicy 会导致程序直接崩溃 (std::terminate)
    // 而不会进入上面的 catch 块。
    WithPolicy::run();

    return 0;
}