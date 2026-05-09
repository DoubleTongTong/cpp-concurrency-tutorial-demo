#include <iostream>
#include <mutex>
#include <thread>
#include <string>
#include <chrono>

using namespace std::literals;

// --- 第一个例子：防止输出混乱 ---
namespace Unscramble {
    std::mutex task_mutex;

    void task(const std::string& str) {
        for (int i = 0; i < 5; ++i) {
            task_mutex.lock(); // 锁定
            std::cout << str[0] << str[1] << str[2] << std::endl;
            task_mutex.unlock(); // 解锁
        }
    }

    void run() {
        std::cout << "--- 运行 Unscramble 示例 ---" << std::endl;
        std::thread thr1(task, "abc");
        std::thread thr2(task, "def");
        std::thread thr3(task, "xyz");

        thr1.join();
        thr2.join();
        thr3.join();
        std::cout << std::endl;
    }
}

// --- 第二个例子：try_lock 尝试锁定 ---
namespace MutexTryLock {
    std::mutex the_mutex;

    void task1() {
        std::cout << "Task1 尝试锁定 mutex..." << std::endl;
        the_mutex.lock();
        std::cout << "Task1 已锁定 mutex" << std::endl;
        std::this_thread::sleep_for(500ms);
        std::cout << "Task1 释放 mutex" << std::endl;
        the_mutex.unlock();
    }

    void task2() {
        std::this_thread::sleep_for(100ms);
        std::cout << "Task2 尝试锁定 mutex..." << std::endl;

        // 如果没拿到锁，就干点别的（这里是打印并睡眠）
        while (!the_mutex.try_lock()) {
            std::cout << "Task2 未能锁定 mutex，稍后再试" << std::endl;
            std::this_thread::sleep_for(100ms);
        }

        std::cout << "Task2 成功锁定 mutex" << std::endl;
        the_mutex.unlock();
    }

    void run() {
        std::cout << "--- 运行 MutexTryLock 示例 ---" << std::endl;
        std::thread thr1(task1);
        std::thread thr2(task2);

        thr1.join();
        thr2.join();
    }
}

int main() {
    // 1
    Unscramble::run();

    // 2
    MutexTryLock::run();

    return 0;
}