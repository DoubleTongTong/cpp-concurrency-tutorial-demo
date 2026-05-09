#include <iostream>
#include <mutex>
#include <thread>
#include <chrono>
#include <string>
#include <vector>

using namespace std::literals;

// --- 方案 A: 原始手动上锁 (存在死锁风险) ---
namespace ExceptionRisk {
    std::mutex task_mutex;

    void task(const std::string& str) {
        for (int i = 0; i < 5; ++i) {
            try {
                task_mutex.lock(); // 手动加锁

                std::cout << "[Risk] " << str << std::endl;

                // 抛出异常，导致下方的 unlock() 被跳过
                throw std::runtime_error("Error in Risk Task");

                task_mutex.unlock(); // 永远不会执行
            }
            catch (const std::exception& e) {
                std::cout << "Caught: " << e.what() << " (Mutex is still LOCKED!)\n";
                // 注意：此时互斥锁仍处于锁定状态，其他线程将永远阻塞
                return; // 为了防止程序彻底卡死，我们在捕获后直接退出
            }
        }
    }
}

// --- 方案 B: 使用 std::lock_guard (异常安全) ---
namespace SafeLock {
    std::mutex print_mutex;

    void task(const std::string& str) {
        for (int i = 0; i < 5; ++i) {
            try {
                // RAII 控制：构造时加锁，离开作用域（包括异常）时自动析构解锁
                std::lock_guard<std::mutex> lck_guard(print_mutex);

                std::cout << "[Safe] " << str << std::endl;

                throw std::runtime_error("Error in Safe Task");

                std::this_thread::sleep_for(50ms);
            }
            catch (const std::exception& e) {
                // 此时 lck_guard 已经析构，mutex 已释放
                std::cout << "Caught: " << e.what() << " (Mutex is safely released)\n";
            }
        }
    }
}

// --- 辅助函数：启动测试 ---
void run_test(const std::string& name, void (*func)(const std::string&)) {
    std::cout << "\n=== Starting Test: " << name << " ===\n";
    std::thread thr1(func, "abc");
    std::thread thr2(func, "def");
    std::thread thr3(func, "xyz");

    thr1.join(); thr2.join(); thr3.join();
    std::cout << "=== Finished Test: " << name << " ===\n";
}

int main() {
    // 1. 先运行安全版本，展示正常逻辑
    run_test("Safe (std::lock_guard)", SafeLock::task);

    // 2. 运行危险版本
    // 注意：这个版本会导致死锁，通常只能看到第一个线程打印一次，然后程序卡死
    run_test("Risk (Manual lock/unlock)", ExceptionRisk::task);

    return 0;
}