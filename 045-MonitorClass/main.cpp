#include <iostream>
#include <mutex>
#include <thread>
#include <string>

using namespace std::literals;

// =========================================================
// 方案 1: Naive (内部同步)
// 互斥锁是类成员，每个成员函数内部自行负责加锁
// =========================================================
namespace Naive {
    class Bank {
        std::mutex mut;
        // Shared data...

    public:
        void debit(const std::string& name, int amount) {
            std::lock_guard<std::mutex> lck(mut);
            std::cout << "[Naive] Debiting " << amount << " from " << name << '\n';
        }

        void credit(const std::string& name, int amount) {
            std::lock_guard<std::mutex> lck(mut);
            std::cout << "[Naive] Crediting " << amount << " to " << name << '\n';
        }

        void print(const std::string& name) {
            std::lock_guard<std::mutex> lck(mut);
            std::cout << "[Naive] Displaying account for " << name << '\n';
        }
    };
}

// =========================================================
// 方案 2: Monitor (外部包装监视器)
// 原始类不包含同步逻辑，由一个专门的监视器类来负责加锁和转发
// =========================================================
namespace Monitor {
    class Bank {
        // Shared data...
    public:
        void debit(const std::string& name, int amount) {
            std::cout << "[Monitor] Debiting " << amount << " from " << name << '\n';
        }

        void credit(const std::string& name, int amount) {
            std::cout << "[Monitor] Crediting " << amount << " to " << name << '\n';
        }

        void print(const std::string& name) {
            std::cout << "[Monitor] Displaying account for " << name << '\n';
        }
    };

    class BankMonitor {
        std::mutex mut;
        Bank bank;

    public:
        void debit(const std::string& name, int amount) {
            std::lock_guard<std::mutex> lck(mut);
            bank.debit(name, amount);
        }

        void credit(const std::string& name, int amount) {
            std::lock_guard<std::mutex> lck(mut);
            bank.credit(name, amount);
        }

        void print(const std::string& name) {
            std::lock_guard<std::mutex> lck(mut);
            bank.print(name);
        }
    };
}

// =========================================================
// 主函数：演示两种实现方式
// =========================================================
int main() {
    // 1. 测试 Naive 方案
    std::cout << "--- Testing Naive Implementation ---\n";
    Naive::Bank naive_bank;
    std::thread thr1([&naive_bank] {
        naive_bank.debit("Peter", 1000);
        naive_bank.credit("Paul", 1000);
        naive_bank.print("Peter");
        naive_bank.print("Paul");
        });
    thr1.join();

    std::cout << "\n--- Testing Monitor Implementation ---\n";

    // 2. 测试 Monitor 方案
    Monitor::BankMonitor monitor_bank;
    std::thread thr2([&monitor_bank] {
        monitor_bank.debit("Peter", 1000);
        monitor_bank.credit("Paul", 1000);
        monitor_bank.print("Peter");
        monitor_bank.print("Paul");
        });
    thr2.join();

    std::cout << "\nAll transfers done.\n";
    return 0;
}