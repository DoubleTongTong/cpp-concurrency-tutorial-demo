#include <future>
#include <iostream>
#include <thread>
#include <chrono>
#include <exception>
#include <string>

// ==========================================================
// 1. 基础用法示例：传递一个简单的值
// ==========================================================
namespace Basic {
    void produce(std::promise<int>& px) {
        using namespace std::literals;
        int x = 42;
        std::this_thread::sleep_for(2s);
        std::cout << "[Basic] Promise sets shared state to " << x << '\n';
        px.set_value(x);
    }

    void consume(std::future<int>& fx) {
        std::cout << "[Basic] Future calling get()...\n";
        int x = fx.get();
        std::cout << "[Basic] Future returns. The answer is " << x << '\n';
    }

    void run() {
        std::cout << "--- Running Basic Example ---\n";
        std::promise<int> prom;
        std::future<int> fut = prom.get_future();

        std::thread thr_producer(produce, std::ref(prom));
        std::thread thr_consumer(consume, std::ref(fut));

        thr_consumer.join();
        thr_producer.join();
        std::cout << std::endl;
    }
}

// ==========================================================
// 2. 异常捕获示例：通过 try-catch 捕获异常后转发
// ==========================================================
namespace ExceptionTryCatch {
    void produce(std::promise<int>& px) {
        try {
            using namespace std::literals;
            std::this_thread::sleep_for(1s);

            // 模拟可能抛出异常的代码
            throw std::out_of_range("[ExceptionTryCatch] Oops! Something went wrong.");
        }
        catch (...) {
            // 将捕获到的当前异常存储到共享状态中
            px.set_exception(std::current_exception());
        }
    }

    void consume(std::future<int>& fx) {
        std::cout << "[ExceptionTryCatch] Future calling get()...\n";
        try {
            int x = fx.get();
            std::cout << "[ExceptionTryCatch] Result: " << x << '\n';
        }
        catch (const std::exception& e) {
            std::cout << "[ExceptionTryCatch] Caught: " << e.what() << '\n';
        }
    }

    void run() {
        std::cout << "--- Running Exception Try-Catch Example ---\n";
        std::promise<int> prom;
        std::future<int> fut = prom.get_future();

        std::thread thr_producer(produce, std::ref(prom));
        std::thread thr_consumer(consume, std::ref(fut));

        thr_consumer.join();
        thr_producer.join();
        std::cout << std::endl;
    }
}

// ==========================================================
// 3. 直接构造异常示例：使用 std::make_exception_ptr
// ==========================================================
namespace ExceptionPtr {
    void produce(std::promise<int>& px) {
        using namespace std::literals;
        std::this_thread::sleep_for(1s);

        // 直接创建一个异常指针并设置，无需手动写 try-catch
        px.set_exception(std::make_exception_ptr(std::logic_error("[ExceptionPtr] Direct exception!")));
    }

    void consume(std::future<int>& fx) {
        std::cout << "[ExceptionPtr] Future calling get()...\n";
        try {
            int x = fx.get();
            std::cout << "[ExceptionPtr] Result: " << x << '\n';
        }
        catch (const std::exception& e) {
            std::cout << "[ExceptionPtr] Caught: " << e.what() << '\n';
        }
    }

    void run() {
        std::cout << "--- Running ExceptionPtr Example ---\n";
        std::promise<int> prom;
        std::future<int> fut = prom.get_future();

        std::thread thr_producer(produce, std::ref(prom));
        std::thread thr_consumer(consume, std::ref(fut));

        thr_consumer.join();
        thr_producer.join();
        std::cout << std::endl;
    }
}


int main() {
    Basic::run();
    ExceptionTryCatch::run();
    ExceptionPtr::run();

    std::cout << "All demonstrations completed." << std::endl;
    return 0;
}