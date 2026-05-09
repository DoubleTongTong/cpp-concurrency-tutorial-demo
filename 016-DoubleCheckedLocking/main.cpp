#include <mutex>
#include <thread>
#include <iostream>

// --- 方法一：使用 std::call_once ---
namespace CallOnceExample {
    class Test {
    public:
        Test() {
            std::cout << "[CallOnce] Test constructor called\n";
        }
        void func() {
            // 执行业务逻辑
        }
    };

    Test* ptest = nullptr;
    std::once_flag ptest_flag;

    void process() {
        // 确保 lambda 表达式中的初始化逻辑在多线程环境下只执行一次
        std::call_once(ptest_flag, []() {
            ptest = new Test;
            });
        ptest->func();
    }
}

// --- 方法二：使用 Meyers Singleton (C++11 静态局部变量) ---
namespace MeyersSingletonExample {
    class Test {
    public:
        Test() {
            std::cout << "[Meyers] Test constructor called\n";
        }
        void func() {
            // 执行业务逻辑
        }
    };

    void process() {
        // C++11 起，静态局部变量的初始化是线程安全的
        static Test ptest;
        ptest.func();
    }
}


int main() {
    std::cout << "--- Starting CallOnce Example ---" << std::endl;
    {
        std::thread thr1(CallOnceExample::process);
        std::thread thr2(CallOnceExample::process);
        thr1.join();
        thr2.join();
    }

    std::cout << "\n--- Starting Meyers Singleton Example ---" << std::endl;
    {
        std::thread thr3(MeyersSingletonExample::process);
        std::thread thr4(MeyersSingletonExample::process);
        thr3.join();
        thr4.join();
    }

    return 0;
}