#include <thread>
#include <mutex>
#include <iostream>
#include <chrono>

using namespace std::literals;

// 定义全局互斥锁
std::mutex mut1;
std::mutex mut2;

// --- 产生死锁的情况 ---
namespace DeadlockScenario {
    void funcA() {
        std::cout << "[Deadlock] Thread A 尝试锁定 Mutex 1...\n";
        std::lock_guard<std::mutex> lck_guard(mut1);
        std::cout << "[Deadlock] Thread A 已锁定 Mutex 1\n";

        std::this_thread::sleep_for(50ms);

        std::cout << "[Deadlock] Thread A 尝试锁定 Mutex 2...\n";
        std::lock_guard<std::mutex> lck_guard2(mut2); // 这里可能陷入无限等待
        std::cout << "[Deadlock] Thread A 已锁定 Mutex 2\n";
    }

    void funcB() {
        std::cout << "[Deadlock] Thread B 尝试锁定 Mutex 2...\n";
        std::lock_guard<std::mutex> lck_guard1(mut2);
        std::cout << "[Deadlock] Thread B 已锁定 Mutex 2\n";

        std::this_thread::sleep_for(50ms);

        std::cout << "[Deadlock] Thread B 尝试锁定 Mutex 1...\n";
        std::lock_guard<std::mutex> lck_guard2(mut1); // 这里可能陷入无限等待
        std::cout << "[Deadlock] Thread B 已锁定 Mutex 1\n";
    }

    void run() {
        std::cout << "--- 启动死锁示例 (可能会卡死) ---\n";
        std::thread thrA(funcA);
        std::thread thrB(funcB);
        thrA.join(); thrB.join();
    }
}

// --- 避免死锁的情况 (一致的加锁顺序) ---
namespace SafeScenario {
    void funcA() {
        std::cout << "[Safe] Thread A 尝试锁定 Mutex 1...\n";
        std::lock_guard<std::mutex> lck_guard(mut1);
        std::cout << "[Safe] Thread A 已锁定 Mutex 1\n";

        std::this_thread::sleep_for(50ms);

        std::cout << "[Safe] Thread A 尝试锁定 Mutex 2...\n";
        std::lock_guard<std::mutex> lck_guard2(mut2);
        std::cout << "[Safe] Thread A 已锁定 Mutex 2\n";
    }

    void funcB() {
        // 关键点：加锁顺序与 Thread A 保持一致（先 1 后 2）
        std::cout << "[Safe] Thread B 尝试锁定 Mutex 1...\n";
        std::lock_guard<std::mutex> lck_guard1(mut1);
        std::cout << "[Safe] Thread B 已锁定 Mutex 1\n";

        std::this_thread::sleep_for(50ms);

        std::cout << "[Safe] Thread B 尝试锁定 Mutex 2...\n";
        std::lock_guard<std::mutex> lck_guard2(mut2);
        std::cout << "[Safe] Thread B 已锁定 Mutex 2\n";
    }

    void run() {
        std::cout << "--- 启动安全示例 (有序加锁) ---\n";
        std::thread thrA(funcA);
        std::thread thrB(funcB);
        thrA.join(); thrB.join();
        std::cout << "--- 安全示例运行成功 ---\n\n";
    }
}

int main() {
    // 1. 先运行安全示例，观察它如何顺利结束
    SafeScenario::run();

    // 2. 运行死锁示例
    // 注意：一旦运行此函数，程序通常会卡住，无法输出后续内容
    DeadlockScenario::run();

    return 0;
}