#include <iostream>
#include <numeric>
#include <algorithm>
#include <vector>
#include <future>
#include <random>
#include <thread>

// 全共享的随机数设置
static std::mt19937 mt;
std::uniform_real_distribution<double> dist(0, 100);

// --- 命名空间 1: 使用 std::async ---
namespace async_example {
    double accum(double* beg, double* end) {
        return std::accumulate(beg, end, 0.0);
    }

    double add_parallel(std::vector<double>& vec) {
        auto vec0 = &vec[0];
        auto vsize = vec.size();

        // std::async 自动管理线程的创建和关联的 future
        auto fut1 = std::async(std::launch::async, accum, vec0, vec0 + vsize / 4);
        auto fut2 = std::async(std::launch::async, accum, vec0 + vsize / 4, vec0 + 2 * vsize / 4);
        auto fut3 = std::async(std::launch::async, accum, vec0 + 2 * vsize / 4, vec0 + 3 * vsize / 4);
        auto fut4 = std::async(std::launch::async, accum, vec0 + 3 * vsize / 4, vec0 + vsize);

        return fut1.get() + fut2.get() + fut3.get() + fut4.get();
    }
}

// --- 命名空间 2: 使用 std::packaged_task ---
namespace packaged_task_example {
    double accum(double* beg, double* end) {
        return std::accumulate(beg, end, 0.0);
    }

    double add_parallel(std::vector<double>& vec) {
        using task_type = double(double*, double*);

        // 需要手动包装任务
        std::packaged_task<task_type> ptask1(accum);
        std::packaged_task<task_type> ptask2(accum);
        std::packaged_task<task_type> ptask3(accum);
        std::packaged_task<task_type> ptask4(accum);

        // 从包装的任务中提取 future
        auto fut1 = ptask1.get_future();
        auto fut2 = ptask2.get_future();
        auto fut3 = ptask3.get_future();
        auto fut4 = ptask4.get_future();

        auto vec0 = &vec[0];
        auto vsize = vec.size();

        // 必须手动创建 std::thread 并移动 (move) 任务进去执行
        std::thread thr1(std::move(ptask1), vec0, vec0 + vsize / 4);
        std::thread thr2(std::move(ptask2), vec0 + vsize / 4, vec0 + 2 * vsize / 4);
        std::thread thr3(std::move(ptask3), vec0 + 2 * vsize / 4, vec0 + 3 * vsize / 4);
        std::thread thr4(std::move(ptask4), vec0 + 3 * vsize / 4, vec0 + vsize);

        // 需要手动管理线程的生命周期 (join)
        thr1.join(); thr2.join(); thr3.join(); thr4.join();

        return fut1.get() + fut2.get() + fut3.get() + fut4.get();
    }
}

int main() {
    // 准备数据
    std::vector<double> vec(16);
    std::iota(vec.begin(), vec.end(), 1.0);

    std::vector<double> vrand(10'000);
    std::generate(vrand.begin(), vrand.end(), []() { return dist(mt); });

    std::cout << "=== Testing std::async ===" << std::endl;
    std::cout << "Sum (1-16): " << async_example::add_parallel(vec) << '\n';
    std::cout << "Sum (random): " << async_example::add_parallel(vrand) << "\n\n";

    std::cout << "=== Testing std::packaged_task ===" << std::endl;
    std::cout << "Sum (1-16): " << packaged_task_example::add_parallel(vec) << '\n';
    std::cout << "Sum (random): " << packaged_task_example::add_parallel(vrand) << '\n';

    return 0;
}