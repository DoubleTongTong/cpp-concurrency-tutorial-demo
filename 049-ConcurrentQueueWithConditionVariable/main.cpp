#include <iostream>
#include <queue>
#include <mutex>
#include <thread>
#include <condition_variable>
#include <future>
#include <string>
#include <chrono>

using namespace std::literals;

// 使用命名空间封装队列实现
namespace custom_concurrency {

    template <class T>
    class concurrent_queue_cv {
    private:
        std::mutex mut;
        std::queue<T> que;
        std::condition_variable cond_var;
        int max{ 50 };

    public:
        // 构造函数
        concurrent_queue_cv() = default;
        concurrent_queue_cv(int max) : max(max) {}

        // 禁用拷贝和移动操作（线程安全类的常见做法）
        concurrent_queue_cv(const concurrent_queue_cv&) = delete;
        concurrent_queue_cv& operator=(const concurrent_queue_cv&) = delete;
        concurrent_queue_cv(concurrent_queue_cv&&) = delete;
        concurrent_queue_cv& operator=(concurrent_queue_cv&&) = delete;

        // 向队列推送元素
        void push(T value) {
            std::unique_lock<std::mutex> uniq_lck(mut);

            // 如果队列已满，则释放锁并轮询等待（Busy-wait 变体）
            while (que.size() >= max) {
                uniq_lck.unlock();
                std::this_thread::sleep_for(50ms);
                uniq_lck.lock();
            }

            que.push(std::move(value));
            cond_var.notify_one(); // 通知等待中的 pop 操作
        }

        // 从队列弹出元素
        void pop(T& value) {
            std::unique_lock<std::mutex> uniq_lck(mut);

            // 如果队列为空，使用条件变量阻塞等待
            cond_var.wait(uniq_lck, [this] { return !que.empty(); });

            value = std::move(que.front());
            que.pop();
        }
    };

} // namespace custom_concurrency

// 全局实例
custom_concurrency::concurrent_queue_cv<std::string> conc_que;

// 读取线程函数
void reader() {
    std::string data;
    std::cout << "Reader calling pop..." << std::endl;

    for (int i = 0; i < 60; ++i) {
        conc_que.pop(data);
        std::cout << "Reader received data: " << data << std::endl;
    }
}

// 写入线程函数
void writer() {
    std::this_thread::sleep_for(2s); // 模拟耗时操作
    std::cout << "Writer calling push..." << std::endl;

    for (int i = 0; i < 60; ++i) {
        std::string data = "Item " + std::to_string(i);
        conc_que.push(data);
    }

    std::cout << "Writer finished pushing all items." << std::endl;
}

int main() {
    std::cout << "Starting application..." << std::endl;

    // 使用 std::async 启动异步任务
    std::cout << "Starting reader" << std::endl;
    auto read_fut = std::async(std::launch::async, reader);

    std::cout << "Starting writer" << std::endl;
    auto write_fut = std::async(std::launch::async, writer);

    // 等待任务完成
    read_fut.wait();
    write_fut.wait();

    std::cout << "All threads completed." << std::endl;
    return 0;
}