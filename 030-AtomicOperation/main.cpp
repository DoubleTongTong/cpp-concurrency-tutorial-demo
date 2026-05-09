#include <iostream>
#include <atomic>
#include <thread>
#include <vector>
#include <chrono>

// --- 第一个示例：原子成员函数演示 ---
namespace MemberFunctionDemo {
    void run() {
        std::cout << "--- Starting Member Functions Demo ---\n";
        std::atomic<int> x = 0;
        std::cout << "After initialization: x = " << x << '\n';

        // 原子赋值
        x = 2;

        // 原子读取并赋值给非原子变量
        int y = x;
        std::cout << "After assignment: x = " << x << ", y = " << y << '\n';

        x.store(3);
        std::cout << "After store: x = " << x.load() << '\n';

        // exchange 返回旧值并设置新值
        std::cout << "Exchange returns " << x.exchange(y) << '\n';
        std::cout << "After exchange: x = " << x << ", y = " << y << "\n\n";
    }
}

// --- 第二个示例：使用 atomic_flag 实现自旋锁 ---
namespace SpinLockDemo {
    // atomic_flag 必须初始化
    std::atomic_flag lock_cout = ATOMIC_FLAG_INIT;

    void task(int n) {
        // 自旋等待：如果 flag 已经是 true，则持续循环
        while (lock_cout.test_and_set()) {
            // 这里可以稍微让出 CPU 时间片，但在极简实现中通常空转
        }

        // 临界区开始
        using namespace std::literals;
        std::this_thread::sleep_for(50ms);
        std::cout << "Thread [" << n << "] is executing in critical section\n";
        // 临界区结束

        // 清除标志，允许其他线程获取锁
        lock_cout.clear();
    }

    void run() {
        std::cout << "--- Starting Spin Lock Demo ---\n";
        std::vector<std::thread> threads;

        for (int i = 1; i <= 5; ++i) // 为了演示方便，这里改为5个线程
            threads.push_back(std::thread(task, i));

        for (auto& thr : threads)
            thr.join();

        std::cout << "Spin Lock Demo finished.\n";
    }
}

int main() {
    // 执行第一个演示
    MemberFunctionDemo::run();

    // 执行第二个演示
    SpinLockDemo::run();

    return 0;
}