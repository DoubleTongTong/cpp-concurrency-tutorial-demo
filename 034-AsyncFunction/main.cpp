#include <iostream>
#include <future>
#include <chrono>
#include <thread>
#include <exception>

using namespace std::literals;

// ==========================================
// 示例 1: 基础异步调用
// ==========================================
namespace BasicAsync {
    void hello() {
        std::cout << "[Basic] Hello, Async!\n";
    }

    void run() {
        std::cout << "--- 运行 BasicAsync 示例 ---\n";
        // 注意：如果不接住 async 的返回值，由于临时变量析构，它可能会变成同步阻塞
        auto handle = std::async(std::launch::async, hello);
        handle.get(); // 显式等待结束
        std::cout << std::endl;
    }
}

// ==========================================
// 示例 2: 获取异步结果 (Fibonacci)
// ==========================================
namespace AsyncResult {
    unsigned long long fibonacci(unsigned long long n) {
        if (n <= 1) return n; // 原代码这里返回1稍有误，Fib(0)=0, Fib(1)=1
        return fibonacci(n - 1) + fibonacci(n - 2);
    }

    void run() {
        std::cout << "--- 运行 AsyncResult 示例 ---\n";
        unsigned long long n = 40; // 44 可能跑得比较久，这里稍微调小一点点
        std::cout << "正在后台计算 fibonacci(" << n << ")...\n";

        auto result = std::async(std::launch::async, fibonacci, n);

        while (result.wait_for(500ms) != std::future_status::ready) {
            std::cout << "还在算，请稍候...\n";
        }

        std::cout << "结果是: " << result.get() << "\n\n";
    }
}

// ==========================================
// 示例 3: 异步异常处理
// ==========================================
namespace AsyncException {
    int produce() {
        std::this_thread::sleep_for(1s);
        std::cout << "[Exception Demo] 准备抛出异常...\n";
        throw std::out_of_range("Oops! Something went wrong in the thread.");
        return 42;
    }

    void run() {
        std::cout << "--- 运行 AsyncException 示例 ---\n";
        auto result = std::async(std::launch::async, produce);

        try {
            std::cout << "尝试调用 result.get()...\n";
            int x = result.get();
            std::cout << "获取到结果: " << x << "\n";
        }
        catch (const std::exception& e) {
            std::cout << "捕获到异步线程抛出的异常: " << e.what() << "\n";
        }
        std::cout << std::endl;
    }
}

// ==========================================
// 主函数
// ==========================================
int main() {
    // 依次调用三个命名空间中的 run 函数
    BasicAsync::run();
    AsyncResult::run();
    AsyncException::run();

    std::cout << "所有示例演示完毕。" << std::endl;
    return 0;
}