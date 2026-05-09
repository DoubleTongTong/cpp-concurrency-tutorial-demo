#include <future>
#include <string>
#include <iostream>
#include <mutex>
#include <vector>
#include <chrono>
#include <thread>

using namespace std::literals;

// --- 通用组件 ---

/**
 * Monitor 模板类
 * 封装了数据 T 和一个互斥锁。
 * 通过重载 operator()，强制要求用户通过 lambda/函数访问内部数据，
 * 从而确保每次访问都是线程安全的。
 */
template <typename T>
class Monitor {
    T data;
    std::mutex mut;
public:
    Monitor<T>(T data = T{}) : data(data) {}

    // 接收一个可调用对象 Func，并自动加锁
    template <typename Func>
    auto operator() (Func func) {
        std::lock_guard<std::mutex> lck_guard(mut);
        return func(data);
    }
};

// --- 业务逻辑命名空间 ---

namespace BankExample {
    class Bank {
    public:
        void debit(const std::string& name, int amount) {
            std::cout << "Debiting " << amount << " from " << name << '\n';
        }
        void credit(const std::string& name, int amount) {
            std::cout << "Crediting " << amount << " to " << name << '\n';
        }
        void print(const std::string& name) {
            std::cout << "Displaying account for " << name << '\n';
        }
    };

    void run() {
        std::cout << "--- Running Bank Example ---\n";
        Monitor<Bank> mon;

        // 整个交易块被视为一个原子操作
        mon([](Bank& bank) {
            bank.debit("Peter", 1000);
            bank.credit("Paul", 1000);
            bank.print("Peter");
            bank.print("Paul");
            });
        std::cout << "Bank transaction complete.\n\n";
    }
}

namespace StringExample {
    void run() {
        std::cout << "--- Running String Example (Single Thread) ---\n";
        Monitor<std::string> str_mon("start: "s);

        for (int i = 0; i < 3; ++i) {
            str_mon([i](std::string& arg) {
                arg += std::to_string(i) + ", ";
                });

            str_mon([](const std::string& arg) {
                std::cout << "Current string: " << arg << '\n';
                });
        }
        std::cout << "String loop complete.\n\n";
    }
}

namespace AsyncExample {
    void run() {
        std::cout << "--- Running String Example (Multi-Threaded) ---\n";
        Monitor<std::string> str_mon("start: "s);
        std::vector<std::future<void>> futs;

        for (int i = 0; i < 5; ++i) {
            futs.push_back(std::async(std::launch::async, [&str_mon, i] {
                // 修改数据
                str_mon([i](std::string& arg) {
                    std::this_thread::sleep_for(10ms);
                    arg += "Thread " + std::to_string(i) + " | ";
                    });

                // 读取并打印
                str_mon([](const std::string& arg) {
                    std::cout << arg << '\n';
                    });
                }));
        }

        for (auto& fut : futs) fut.wait();
        std::cout << "Async threads complete.\n";
    }
}

// --- 统一入口 ---

int main() {
    BankExample::run();
    StringExample::run();
    AsyncExample::run();

    std::cout << "\nAll examples finished.\n";
    return 0;
}