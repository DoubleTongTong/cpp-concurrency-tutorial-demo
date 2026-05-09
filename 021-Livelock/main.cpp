#include <thread>
#include <mutex>
#include <iostream>
#include <string>
#include <chrono>

using namespace std::literals;

// 定义全局互斥锁
std::mutex mut1, mut2;

// --- 命名空间 1: 展示活锁问题 ---
namespace LivelockExample {
    void funcA() {
        std::this_thread::sleep_for(10ms);
        bool locked = false;
        while (!locked) {
            // 锁定第一个，尝试第二个
            std::lock_guard<std::mutex> lck_guard(mut1);
            std::cout << "[Livelock] Thread A: After you, Claude!\n";
            std::this_thread::sleep_for(500ms); // 缩短了时间方便演示

            locked = mut2.try_lock(); // 如果失败，lck_guard 在循环结束时释放 mut1
            if (!locked) {
                std::cout << "[Livelock] Thread A: Failed to get mut2, retrying...\n";
            }
        }
        std::cout << "[Livelock] Thread A has locked both mutexes!\n";
        mut2.unlock(); // 手动解锁 try_lock 成功的部分
    }

    void funcB() {
        bool locked = false;
        while (!locked) {
            std::lock_guard<std::mutex> lk(mut2);
            std::cout << "[Livelock] Thread B: After you, Cecil!\n";
            std::this_thread::sleep_for(500ms);

            locked = mut1.try_lock();
            if (!locked) {
                std::cout << "[Livelock] Thread B: Failed to get mut1, retrying...\n";
            }
        }
        std::cout << "[Livelock] Thread B has locked both mutexes!\n";
        mut1.unlock();
    }

    void run() {
        std::cout << "--- Starting Livelock Demo (Wait for it...) ---\n";
        std::thread thrA(funcA);
        std::this_thread::sleep_for(10ms);
        std::thread thrB(funcB);
        thrA.join(); thrB.join();
    }
}

// --- 命名空间 2: 使用 std::scoped_lock 解决问题 ---
namespace SafeExample {
    void funcA() {
        std::this_thread::sleep_for(10ms);
        std::cout << "[Safe] Thread A: Attempting to lock both...\n";

        // std::scoped_lock 一次性锁定多个互斥量，内部算法避免死锁和活锁
        std::scoped_lock scoped_lck(mut1, mut2);

        std::cout << "[Safe] Thread A: After you, Claude! (Locked both)\n";
        std::this_thread::sleep_for(1s);
        std::cout << "[Safe] Thread A has finished.\n";
    }

    void funcB() {
        std::cout << "[Safe] Thread B: Attempting to lock both...\n";

        std::scoped_lock scoped_lck(mut2, mut1);

        std::cout << "[Safe] Thread B: After you, Cecil! (Locked both)\n";
        std::this_thread::sleep_for(1s);
        std::cout << "[Safe] Thread B has finished.\n";
    }

    void run() {
        std::cout << "\n--- Starting Safe Demo (Using scoped_lock) ---\n";
        std::thread thrA(funcA);
        std::this_thread::sleep_for(10ms);
        std::thread thrB(funcB);
        thrA.join(); thrB.join();
    }
}

int main() {
    // 运行安全版本
    SafeExample::run();

    // 注意：LivelockExample 会导致程序几乎永远无法结束
    LivelockExample::run();

    return 0;
}