#include <iostream>
#include <queue>
#include <mutex>
#include <string>
#include <future>
#include <thread>
#include <stdexcept>

// --- 命名空间：包含原始 concurrent_queue.h 的实现 ---
namespace custom {

    // 异常类型定义
    class concurrent_queue_empty : public std::runtime_error {
    public:
        concurrent_queue_empty() : std::runtime_error("Queue is empty") {}
        concurrent_queue_empty(const char* s) : std::runtime_error(s) {}
    };

    class concurrent_queue_full : public std::runtime_error {
    public:
        concurrent_queue_full() : std::runtime_error("Queue is full") {}
        explicit concurrent_queue_full(const char* s) : std::runtime_error(s) {}
    };

    // 并发队列类模板
    template <class T>
    class concurrent_queue {
    private:
        std::mutex mut;
        std::queue<T> que;
        int max{ 50 };

    public:
        concurrent_queue() = default;
        concurrent_queue(int max) : max(max) {};

        // 禁用拷贝和移动
        concurrent_queue(const concurrent_queue&) = delete;
        concurrent_queue& operator =(const concurrent_queue&) = delete;
        concurrent_queue(concurrent_queue&&) = delete;
        concurrent_queue& operator =(concurrent_queue&&) = delete;

        void push(T value) {
            std::lock_guard<std::mutex> lck_guard(mut);
            // 修正判断逻辑：如果当前大小已经达到max，则抛出异常
            if (que.size() >= static_cast<size_t>(max)) {
                throw concurrent_queue_full();
            }
            que.push(value);
        }

        void pop(T& value) {
            std::unique_lock<std::mutex> uniq_lck(mut);
            if (que.empty()) {
                throw concurrent_queue_empty();
            }
            value = que.front();
            que.pop();
        }
    };
}

// --- 全局共享对象 ---
custom::concurrent_queue<std::string> conc_que(50);

// --- 对应 main.cc 的任务函数 ---
void reader_v1() {
    using namespace std::literals;
    std::this_thread::sleep_for(1s); // 减少等待时间以加快演示
    std::string sdata;

    std::cout << "[V1] Reader calling pop..." << std::endl;
    try {
        for (int i = 0; i < 50; ++i) {
            conc_que.pop(sdata);
            std::cout << "[V1] Reader received: " << sdata << std::endl;
        }
    }
    catch (const std::exception& e) {
        std::cout << "[V1] Reader Exception: " << e.what() << std::endl;
    }
}

void writer_v1() {
    std::cout << "[V1] Writer starting push..." << std::endl;
    try {
        for (int i = 0; i < 50; ++i) {
            conc_que.push("Item " + std::to_string(i));
        }
        std::cout << "[V1] Writer finished push." << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "[V1] Writer Exception: " << e.what() << std::endl;
    }
}

// --- 对应 main_except.cc 的任务函数 (演示空队列异常) ---
void reader_v2() {
    std::string sdata;
    std::cout << "[V2] Reader calling pop (expecting exception)..." << std::endl;
    // 这里故意直接pop，而不等待writer，很大概率触发空队列异常
    conc_que.pop(sdata);
    std::cout << "[V2] Reader received: " << sdata << std::endl;
}

void writer_v2() {
    using namespace std::literals;
    std::this_thread::sleep_for(1s);
    std::cout << "[V2] Writer calling push..." << std::endl;
    conc_que.push("Late Data");
}

// --- 主函数 ---
int main() {
    // --- 第一部分：正常并发测试 ---
    std::cout << "=== Test 1: Normal Concurrent Flow ===" << std::endl;
    {
        auto w = std::async(std::launch::async, writer_v1);
        auto r = std::async(std::launch::async, reader_v1);
        w.get();
        r.get();
    }

    std::cout << "\n=== Test 2: Exception Handling (Queue Empty) ===" << std::endl;
    // --- 第二部分：异常触发测试 ---
    // 此时队列为空，reader_v2 内部没有 sleep，而 writer_v2 有 sleep
    {
        auto w = std::async(std::launch::async, writer_v2);
        auto r = std::async(std::launch::async, reader_v2);

        try {
            r.get();
        }
        catch (const std::exception& e) {
            std::cout << "Caught expected exception in main: " << e.what() << std::endl;
        }
        w.get();
    }

    return 0;
}