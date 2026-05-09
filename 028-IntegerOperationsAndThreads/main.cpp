#include <thread>
#include <iostream>
#include <vector>
#include <mutex>

// --- 存在数据竞态的版本 ---
namespace unsynced {
    int counter = 0;

    void task() {
        for (int i = 0; i < 100'000; ++i) {
            ++counter;
        }
    }

    void run() {
        counter = 0;
        std::vector<std::thread> tasks;
        for (int i = 0; i < 10; ++i)
            tasks.push_back(std::thread(task));
        for (auto& thr : tasks)
            thr.join();
        std::cout << "Unsynced Counter Result: " << counter << " (Expected 1,000,000)" << std::endl;
    }
}

// --- 使用 Mutex 同步的版本 ---
namespace synced {
    std::mutex mut;
    int counter = 0;

    void task() {
        for (int i = 0; i < 100'000; ++i) {
            // 使用 lock_guard 确保同一时间只有一个线程能执行 ++counter
            std::lock_guard<std::mutex> lck_guard(mut);
            ++counter;
        }
    }

    void run() {
        counter = 0;
        std::vector<std::thread> tasks;
        for (int i = 0; i < 10; ++i)
            tasks.push_back(std::thread(task));
        for (auto& thr : tasks)
            thr.join();
        std::cout << "Synced Counter Result:   " << counter << std::endl;
    }
}

int main() {
    std::cout << "Starting multithreading tests...\n" << std::endl;

    // 执行不安全的代码
    unsynced::run();

    // 执行安全的代码
    synced::run();

    return 0;
}