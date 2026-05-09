#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>

using namespace std::literals;

// ==========================================================
// 1. Recursive Mutex 示例 (递归锁)
// ==========================================================
namespace RecursiveDemo {
    std::recursive_mutex rmut;

    int bad_factorial(int n) {
        if (n <= 1) {
            std::cout << "Returning " << 1 << '\n';
            return 1;
        }

        // recursive_mutex 允许同一个线程多次锁定而不会产生死锁
        std::lock_guard<std::recursive_mutex> lck_guard(rmut);

        int retval = n * bad_factorial(n - 1);
        std::cout << "Returning " << retval << std::endl;
        return retval;
    }

    void run() {
        std::cout << "--- Starting Recursive Mutex Demo ---\n";
        std::thread thr1(bad_factorial, 10);
        std::thread thr2(bad_factorial, 11);
        thr1.join(); thr2.join();
        std::cout << "\n";
    }
}

// ==========================================================
// 2. Timed Mutex try_lock_for 示例 (时间段锁定)
// ==========================================================
namespace TryLockForDemo {
    std::timed_mutex the_mutex;

    void task1() {
        std::cout << "[Task1] Trying to lock...\n";
        the_mutex.lock();
        std::cout << "[Task1] Locked. Sleeping for 3s...\n";
        std::this_thread::sleep_for(3s);
        std::cout << "[Task1] Unlocking.\n";
        the_mutex.unlock();
    }

    void task2() {
        std::this_thread::sleep_for(500ms);
        std::cout << "[Task2] Trying to lock (timeout 1s)...\n";

        while (!the_mutex.try_lock_for(1s)) {
            std::cout << "[Task2] Could not lock, trying again...\n";
        }

        std::cout << "[Task2] Locked successfully!\n";
        the_mutex.unlock();
    }

    void run() {
        std::cout << "--- Starting try_lock_for Demo ---\n";
        std::thread thr1(task1);
        std::thread thr2(task2);
        thr1.join(); thr2.join();
        std::cout << "\n";
    }
}

// ==========================================================
// 3. Timed Mutex try_lock_until 示例 (时间点锁定)
// ==========================================================
namespace TryLockUntilDemo {
    std::timed_mutex the_mutex;

    void task1() {
        the_mutex.lock();
        std::cout << "[Task1] Locked. Sleeping for 2s...\n";
        std::this_thread::sleep_for(2s);
        the_mutex.unlock();
    }

    void task2() {
        std::this_thread::sleep_for(500ms);
        auto deadline = std::chrono::system_clock::now() + 500ms;

        while (!the_mutex.try_lock_until(deadline)) {
            std::cout << "[Task2] Deadline reached, updating and retrying...\n";
            deadline = std::chrono::system_clock::now() + 500ms;
        }

        std::cout << "[Task2] Locked at last!\n";
        the_mutex.unlock();
    }

    void run() {
        std::cout << "--- Starting try_lock_until Demo ---\n";
        std::thread thr1(task1);
        std::thread thr2(task2);
        thr1.join(); thr2.join();
        std::cout << "\n";
    }
}

// ==========================================================
// 4. Unique Lock try_lock_for 示例 (更灵活的锁管理)
// ==========================================================
namespace UniqueLockDemo {
    std::timed_mutex the_mutex;

    void task1() {
        std::lock_guard<std::timed_mutex> lck_guard(the_mutex);
        std::cout << "[Task1] Locked with lock_guard. Sleeping for 2s...\n";
        std::this_thread::sleep_for(2s);
    }

    void task2() {
        std::this_thread::sleep_for(500ms);
        // 使用 defer_lock 初始化，不立即锁定
        std::unique_lock<std::timed_mutex> uniq_lck(the_mutex, std::defer_lock);

        while (!uniq_lck.try_lock_for(800ms)) {
            std::cout << "[Task2] unique_lock try_lock_for failed, retrying...\n";
        }

        std::cout << "[Task2] unique_lock secured the mutex!\n";
    }

    void run() {
        std::cout << "--- Starting unique_lock try_lock_for Demo ---\n";
        std::thread thr1(task1);
        std::thread thr2(task2);
        thr1.join(); thr2.join();
        std::cout << "\n";
    }
}

// ==========================================================
// Main 函数
// ==========================================================
int main() {
    RecursiveDemo::run();
    TryLockForDemo::run();
    TryLockUntilDemo::run();
    UniqueLockDemo::run();

    std::cout << "All demos completed." << std::endl;
    return 0;
}