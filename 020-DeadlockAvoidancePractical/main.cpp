#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <string>
#include <chrono>
#include <algorithm>

using namespace std::literals;

// --- 公共配置与全局变量 ---
constexpr int nforks = 5;
constexpr int nphilosophers = nforks;
std::string names[nphilosophers] = { "A", "B", "C", "D", "E" };
int mouthfuls[nphilosophers] = { 0 };

std::mutex fork_mutex[nforks];
std::mutex print_mutex;

// 公共打印函数
void print_msg(int n, const std::string& str) {
    std::lock_guard<std::mutex> print_lock(print_mutex);
    std::cout << "Philosopher " << names[n] << " " << str << '\n';
}

void print_forks(int n, const std::string& str, int f1, int f2) {
    std::lock_guard<std::mutex> print_lock(print_mutex);
    std::cout << "Philosopher " << names[n] << " " << str << f1 << " and " << f2 << '\n';
}

// --- 方案 1: 使用 std::lock ---
namespace MultipleLocks {
    void dine(int phil_no) {
        int lfork = phil_no;
        int rfork = (phil_no + 1) % nforks;

        print_forks(phil_no, "forks are ", lfork, rfork);
        print_msg(phil_no, "is thinking...");
        std::this_thread::sleep_for(2s);

        print_forks(phil_no, "reaches for forks ", lfork, rfork);

        // 核心：std::lock 可以一次性锁定多个互斥量，不会产生死锁
        std::lock(fork_mutex[lfork], fork_mutex[rfork]);

        // 使用 adopt_lock 告诉 lock_guard 互斥量已被锁定，负责后续释放
        std::lock_guard<std::mutex> lock_l(fork_mutex[lfork], std::adopt_lock);
        std::lock_guard<std::mutex> lock_r(fork_mutex[rfork], std::adopt_lock);

        print_forks(phil_no, "picks up forks ", lfork, rfork);
        print_msg(phil_no, "is eating...");
        mouthfuls[phil_no]++;
        std::this_thread::sleep_for(1s);

        print_forks(phil_no, "puts down forks ", lfork, rfork);
        print_msg(phil_no, "is thinking...");
    }
}

// --- 方案 2: 使用 资源层级 (Hierarchical Lock) ---
namespace Hierarchical {
    void dine(int phil_no) {
        int lfork = phil_no;
        int rfork = (phil_no + 1) % nforks;

        // 核心：强制要求先拿小编号的叉子，再拿大编号的叉子
        int first = lfork;
        int second = rfork;
        if (first > second) std::swap(first, second);

        print_forks(phil_no, "forks are ", first, second);
        print_msg(phil_no, "is thinking...");
        std::this_thread::sleep_for(2s);

        // 按顺序锁定
        fork_mutex[first].lock();
        print_msg(phil_no, "picks up fork " + std::to_string(first));

        std::this_thread::sleep_for(500ms); // 模拟拿第二个叉子的间隙

        fork_mutex[second].lock();
        print_msg(phil_no, "picks up fork " + std::to_string(second));

        print_msg(phil_no, "is eating...");
        mouthfuls[phil_no]++;
        std::this_thread::sleep_for(1s);

        print_msg(phil_no, "puts down forks.");
        fork_mutex[second].unlock();
        fork_mutex[first].unlock();
    }
}

// --- Main 控制逻辑 ---
int main() {
    std::cout << "Choose Strategy:\n1. Multiple Locks (std::lock)\n2. Hierarchical Locks\nSelection: ";
    int choice;
    std::cin >> choice;

    std::vector<std::thread> philos;

    // 重置数据
    for (int i = 0; i < nphilosophers; ++i) mouthfuls[i] = 0;

    for (int i = 0; i < nphilosophers; ++i) {
        if (choice == 1)
            philos.push_back(std::thread(MultipleLocks::dine, i));
        else
            philos.push_back(std::thread(Hierarchical::dine, i));
    }

    for (auto& philo : philos) {
        philo.join();
    }

    std::cout << "\n--- Final Results ---\n";
    for (int i = 0; i < nphilosophers; ++i) {
        std::cout << "Philosopher " << names[i] << " had " << mouthfuls[i] << " mouthful(s)\n";
    }

    return 0;
}