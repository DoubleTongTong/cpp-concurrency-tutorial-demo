#include <thread>
#include <iostream>
#include <chrono>

using namespace std::literals;

// --- 命名空间定义 ---

namespace NativeHandleDemo {
    void hello() {
        std::cout << "[Native] Hello, Thread!" << std::endl;
    }

    void run() {
        std::thread thr(hello);
        std::cout << "[Native] Hello thread has native handle: " << thr.native_handle() << '\n';
        thr.join();
        std::cout << "[Native] After join, native handle: " << thr.native_handle() << '\n';
    }
}

namespace ThreadIdDemo {
    void hello() {
        std::cout << "[ID] Hello from thread with ID: " << std::this_thread::get_id() << '\n';
    }

    void run() {
        std::cout << "[ID] Main thread ID: " << std::this_thread::get_id() << '\n';
        std::thread thr(hello);
        std::cout << "[ID] Child thread ID: " << thr.get_id() << '\n';
        thr.join();
        std::cout << "[ID] After join, child ID: " << thr.get_id() << " (represents 'no thread')\n";
    }
}

namespace SleepDemo {
    void hello() {
        std::this_thread::sleep_for(2s);
        std::cout << "[Sleep] Hello, Thread (after 2s)!\n";
    }

    void run() {
        std::cout << "[Sleep] Starting thread...\n";
        std::thread thr(hello);
        thr.join();
    }
}

// --- 主程序入口 ---

int main() {
    std::cout << "=== Running Native Handle Demo ===\n";
    NativeHandleDemo::run();
    std::cout << "\n";

    std::cout << "=== Running Thread ID Demo ===\n";
    ThreadIdDemo::run();
    std::cout << "\n";

    std::cout << "=== Running Sleep Demo ===\n";
    SleepDemo::run();

    return 0;
}