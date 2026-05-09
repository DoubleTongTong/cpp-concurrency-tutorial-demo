#include <thread>
#include <iostream>
#include <chrono>
#include <exception>

using namespace std::literals;

// ==========================================================
// 1. 演示通过移动语义（Move）传递线程对象
// ==========================================================
namespace PassThreadByMove {
    void hello() {
        std::this_thread::sleep_for(1s);
        std::cout << "[PassByMove] Hello, Thread!\n";
    }

    void func(std::thread thr) {
        std::cout << "[PassByMove] Received thread with ID " << thr.get_id() << std::endl;
        // 此时 thr 拥有底层系统线程的所有权，必须负责 join
        thr.join();
    }

    void run() {
        std::thread thr(hello);
        std::cout << "[PassByMove] Hello thread has ID " << thr.get_id() << '\n';

        // std::thread 不可拷贝，只能通过 std::move 转移所有权
        func(std::move(thr));
    }
}

// ==========================================================
// 2. 演示从函数返回线程对象
// ==========================================================
namespace ReturnThread {
    void hello() {
        std::cout << "[ReturnThread] Hello, Thread!\n";
    }

    std::thread func() {
        std::thread thr(hello);
        // 返回局部对象会自动触发移动语义
        return thr;
    }

    void run() {
        std::thread thr = func();
        std::cout << "[ReturnThread] Received thread with ID " << thr.get_id() << '\n';
        thr.join();
    }
}

// ==========================================================
// 3. 演示线程内部捕获异常
// ==========================================================
namespace ExceptionHandled {
    void hello() {
        try {
            throw std::runtime_error("Something went wrong in thread");
        }
        catch (const std::exception& e) {
            std::cout << "[ExceptionHandled] Exception caught inside thread: " << e.what() << '\n';
        }
        std::cout << "[ExceptionHandled] Hello, Thread (still running)!\n";
    }

    void run() {
        std::thread thr(hello);
        thr.join();
        std::cout << "[ExceptionHandled] Main program finished safely.\n";
    }
}

// ==========================================================
// 4. 演示未捕获异常导致程序崩溃（警告：此示例会导致 std::terminate）
// ==========================================================
namespace UncaughtException {
    void hello() {
        // 在子线程抛出异常但不捕获，会导致 std::terminate() 被调用
        throw std::runtime_error("Uncaught exception!");
        std::cout << "This will never print.\n";
    }

    void run() {
        try {
            std::thread thr(hello);
            thr.join();
        }
        catch (const std::exception& e) {
            // 注意：主线程无法捕获子线程抛出的异常！
            std::cout << "Main caught: " << e.what() << '\n';
        }
    }
}

int main() {
    std::cout << "--- Running PassThreadByMove ---\n";
    PassThreadByMove::run();
    std::cout << "\n";

    std::cout << "--- Running ReturnThread ---\n";
    ReturnThread::run();
    std::cout << "\n";

    std::cout << "--- Running ExceptionHandled ---\n";
    ExceptionHandled::run();
    std::cout << "\n";

    // 注意：运行下面这个函数会导致程序直接中止，因为主线程无法跨线程捕获异常
    // std::cout << "--- Running UncaughtException (Will crash) ---\n";
    // UncaughtException::run();

    return 0;
}