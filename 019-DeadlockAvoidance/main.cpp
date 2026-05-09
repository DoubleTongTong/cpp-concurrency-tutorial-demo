#include <thread>
#include <mutex>
#include <iostream>
#include <chrono>

using namespace std::literals;

// 定义全局互斥量，供所有示例使用
std::mutex mut1;
std::mutex mut2;

// --- 方案 1: 使用 C++17 的 std::scoped_lock (推荐) ---
namespace ScopedLock {
    void funcA() {
        std::cout << "[ScopedLock] Thread A trying to lock...\n";
        std::scoped_lock scoped_lck(mut1, mut2);
        std::cout << "[ScopedLock] Thread A has locked 1 and 2\n";
        std::this_thread::sleep_for(50ms);
    }

    void funcB() {
        std::cout << "[ScopedLock] Thread B trying to lock...\n";
        std::scoped_lock scoped_lck(mut2, mut1);
        std::cout << "[ScopedLock] Thread B has locked 2 and 1\n";
        std::this_thread::sleep_for(50ms);
    }
}

// --- 方案 2: 使用 std::lock + std::adopt_lock ---
namespace AdoptLock {
    void funcA() {
        std::cout << "[AdoptLock] Thread A trying to lock...\n";
        std::lock(mut1, mut2);
        std::unique_lock<std::mutex> uniq_lk1(mut1, std::adopt_lock);
        std::unique_lock<std::mutex> uniq_lk2(mut2, std::adopt_lock);
        std::cout << "[AdoptLock] Thread A has adopted 1 and 2\n";
        std::this_thread::sleep_for(50ms);
    }

    void funcB() {
        std::cout << "[AdoptLock] Thread B trying to lock...\n";
        std::lock(mut2, mut1);
        std::unique_lock<std::mutex> uniq_lk2(mut2, std::adopt_lock);
        std::unique_lock<std::mutex> uniq_lk1(mut1, std::adopt_lock);
        std::cout << "[AdoptLock] Thread B has adopted 2 and 1\n";
        std::this_thread::sleep_for(50ms);
    }
}

// --- 方案 3: 使用 std::defer_lock + std::lock ---
namespace DeferLock {
    void funcA() {
        std::unique_lock<std::mutex> uniq_lk1(mut1, std::defer_lock);
        std::unique_lock<std::mutex> uniq_lk2(mut2, std::defer_lock);
        std::cout << "[DeferLock] Thread A trying to lock...\n";
        std::lock(uniq_lk1, uniq_lk2);
        std::cout << "[DeferLock] Thread A has locked 1 and 2\n";
        std::this_thread::sleep_for(50ms);
    }

    void funcB() {
        std::unique_lock<std::mutex> uniq_lk2(mut2, std::defer_lock);
        std::unique_lock<std::mutex> uniq_lk1(mut1, std::defer_lock);
        std::cout << "[DeferLock] Thread B trying to lock...\n";
        std::lock(uniq_lk2, uniq_lk1);
        std::cout << "[DeferLock] Thread B has locked 2 and 1\n";
        std::this_thread::sleep_for(50ms);
    }
}

// --- 方案 4: 使用 std::try_lock (非阻塞尝试) ---
namespace TryLock {
    void funcA() {
        std::unique_lock<std::mutex> uniq_lk1(mut1, std::defer_lock);
        std::unique_lock<std::mutex> uniq_lk2(mut2, std::defer_lock);
        std::cout << "[TryLock] Thread A trying...\n";

        if (std::try_lock(uniq_lk1, uniq_lk2) == -1) {
            std::cout << "[TryLock] Thread A success\n";
            std::this_thread::sleep_for(50ms);
        }
        else {
            std::cout << "[TryLock] Thread A failed to get all locks\n";
        }
    }

    void funcB() {
        std::unique_lock<std::mutex> uniq_lk2(mut2, std::defer_lock);
        std::unique_lock<std::mutex> uniq_lk1(mut1, std::defer_lock);
        std::cout << "[TryLock] Thread B trying...\n";

        if (std::try_lock(uniq_lk2, uniq_lk1) == -1) {
            std::cout << "[TryLock] Thread B success\n";
            std::this_thread::sleep_for(50ms);
        }
        else {
            std::cout << "[TryLock] Thread B failed to get all locks\n";
        }
    }
}

// --- 执行器函数 ---
void run_demo(void (*fA)(), void (*fB)()) {
    std::thread thrA(fA);
    std::thread thrB(fB);
    thrA.join();
    thrB.join();
    std::cout << "--- Demo Finished ---\n\n";
}

int main() {
    std::cout << "Running ScopedLock Demo:\n";
    run_demo(ScopedLock::funcA, ScopedLock::funcB);

    std::cout << "Running AdoptLock Demo:\n";
    run_demo(AdoptLock::funcA, AdoptLock::funcB);

    std::cout << "Running DeferLock Demo:\n";
    run_demo(DeferLock::funcA, DeferLock::funcB);

    std::cout << "Running TryLock Demo:\n";
    run_demo(TryLock::funcA, TryLock::funcB);

    return 0;
}