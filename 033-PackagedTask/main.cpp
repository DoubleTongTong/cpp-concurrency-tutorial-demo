#include <future>
#include <iostream>
#include <chrono>
#include <thread>

using namespace std::literals;

// 命名空间：在当前线程执行任务
namespace CurrentThread {
    void run() {
        std::cout << "--- 执行：CurrentThread 示例 ---" << std::endl;

        // 创建 packaged_task
        std::packaged_task<int(int, int)> ptask([](int a, int b) {
            std::this_thread::sleep_for(2s);
            return a + b;
            });

        // 获取关联的 future
        std::future<int> fut = ptask.get_future();

        // 在当前主线程中直接调用
        // 注意：这会阻塞主线程 2 秒，直到任务完成
        ptask(6, 7);

        std::cout << "Waiting for result..." << std::endl;
        std::cout << "6 + 7 is " << fut.get() << "\n\n";
    }
}

// 命名空间：在独立线程执行任务
namespace NewThread {
    void run() {
        std::cout << "--- 执行：NewThread 示例 ---" << std::endl;

        std::packaged_task<int(int, int)> ptask([](int a, int b) {
            std::this_thread::sleep_for(2s);
            return a + b;
            });

        auto fut = ptask.get_future();

        // 将任务移动到新线程执行
        // 主线程会立即继续执行下一行代码
        std::thread thr(std::move(ptask), 6, 7);

        std::cout << "Waiting for result (non-blocking until fut.get())..." << std::endl;

        // fut.get() 会等待子线程计算完成
        std::cout << "6 + 7 is " << fut.get() << '\n';

        if (thr.joinable()) {
            thr.join();
        }
    }
}

int main() {
    // 调用第一个示例
    CurrentThread::run();

    // 调用第二个示例
    NewThread::run();

    return 0;
}