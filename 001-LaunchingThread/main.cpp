#include <thread>
#include <iostream>

// 1：使用普通函数
namespace hello
{
    void hello()
    {
        std::cout << "Hello, Thread!\n";
    }

    void run()
    {
        std::thread thr(hello);
        thr.join();
    }
}

// 2：使用仿函数 (Functor)
namespace hello_functor
{
    class Hello
    {
    public:
        void operator()() { std::cout << "Hello, Functor Thread!\n"; }
    };

    void run()
    {
        Hello hello;
        std::thread thr(hello);
        thr.join();
    }
}

// 3：使用 Lambda 表达式
namespace hello_lambda
{
    void run()
    {
        std::thread thr([]() {
            std::cout << "Hello, Lambda Thread!\n";
            });
        thr.join();
    }
}

int main()
{
    // 依次调用三个演示
    hello::run();
    hello_functor::run();
    hello_lambda::run();

    return 0;
}