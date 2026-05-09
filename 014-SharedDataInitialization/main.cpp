#include <iostream>
#include <thread>
#include <vector>

// ==========================================
// 1. Classic Singleton Namespace
// ==========================================
namespace Classic {
    class Singleton {
    private:
        static Singleton* single; // 静态指针声明
        Singleton() { std::cout << "Initializing Classic Singleton" << std::endl; }

    public:
        // 禁用拷贝和移动
        Singleton(const Singleton&) = delete;
        Singleton& operator=(const Singleton&) = delete;
        Singleton(Singleton&&) = delete;
        Singleton& operator=(Singleton&&) = delete;

        static Singleton* get_Singleton() {
            if (single == nullptr) {
                single = new Singleton;
            }
            return single;
        }
    };

    // 静态成员变量在命名空间内初始化
    Singleton* Singleton::single = nullptr;

    void task() {
        Singleton* s = Singleton::get_Singleton();
        std::cout << "[Classic] Address: " << s << std::endl;
    }
}

// ==========================================
// 2. C++11 (Meyers) Singleton Namespace
// ==========================================
namespace Modern {
    class Singleton {
    public:
        Singleton() { std::cout << "Initializing Modern Singleton" << std::endl; }

        // 禁用拷贝和移动
        Singleton(const Singleton&) = delete;
        Singleton& operator=(const Singleton&) = delete;
        Singleton(Singleton&&) = delete;
        Singleton& operator=(Singleton&&) = delete;
    };

    // Meyers Singleton 实现：利用 C++11 局部静态变量的线程安全性
    Singleton& get_Singleton() {
        static Singleton single;
        return single;
    }

    void task() {
        Singleton& s = get_Singleton();
        std::cout << "[Modern]  Address: " << &s << std::endl;
    }
}

// ==========================================
// 主函数
// ==========================================
int main() {
    std::vector<std::thread> threads;

    // 测试 Classic 版本 (注意：多线程下可能不安全，可能看到多次 Initializing)
    std::cout << "--- Testing Classic Singleton ---" << std::endl;
    for (int i = 0; i < 10; ++i)
        threads.push_back(std::thread(Classic::task));

    for (auto& thr : threads) thr.join();
    threads.clear();

    std::cout << "\n--- Testing Modern Singleton ---" << std::endl;
    // 测试 Modern 版本 (C++11 标准保证线程安全)
    for (int i = 0; i < 10; ++i)
        threads.push_back(std::thread(Modern::task));

    for (auto& thr : threads) thr.join();

    return 0;
}