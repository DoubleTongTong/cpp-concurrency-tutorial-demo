#include <thread>
#include <iostream>
#include <vector>
#include <atomic>

// --- 使用 atomic 的版本 ---
namespace AtomicExample {
    std::atomic<int> counter{ 0 };

    void task() {
        for (int i = 0; i < 100'000; ++i)
            ++counter;
    }

    void run() {
        std::vector<std::thread> tasks;
        for (int i = 0; i < 10; ++i)
            tasks.push_back(std::thread(task));

        for (auto& thr : tasks)
            thr.join();

        std::cout << "Atomic Counter Result:   " << counter << "\n";
    }
}

// --- 使用 volatile 的版本 ---
namespace VolatileExample {
    volatile int counter = 0;

    void task() {
        for (int i = 0; i < 100'000; ++i)
            ++counter;
    }

    void run() {
        // 重置计数器（防止多次运行 main 时出错）
        counter = 0;
        std::vector<std::thread> tasks;
        for (int i = 0; i < 10; ++i)
            tasks.push_back(std::thread(task));

        for (auto& thr : tasks)
            thr.join();

        std::cout << "Volatile Counter Result: " << counter << " (Expected 1000000)\n";
    }
}

int main() {
    std::cout << "Starting Atomic test...\n";
    AtomicExample::run();

    std::cout << "\nStarting Volatile test (Data Race expected)...\n";
    VolatileExample::run();

    return 0;
}