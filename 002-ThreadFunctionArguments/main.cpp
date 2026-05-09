#include <iostream>
#include <thread>
#include <string>
#include <functional>

// 1. 普通传值
void example1_pass_by_value()
{
    auto hello = [](std::string str) {
        std::cout << "[Example 1] " << str << '\n';
        };
    std::thread thr(hello, "Hello, Thread!");
    thr.join();
}

// 2. 移动语义 (Move)
void func_move(std::string&& str)
{
    std::cout << "[Example 2] Ownership of \"" << str << "\" transferred to thread" << '\n';
}

void example2_pass_by_move()
{
    std::string str = "moveable";
    std::thread thr(func_move, std::move(str));
    thr.join();
    std::cout << "  - Is original string empty? " << (str.empty() ? "Yes" : "No") << ".\n";
}

// 3. 引用传递 (std::ref)
void hello_ref(std::string& s)
{
    s = "xyz";
}

void example3_pass_by_ref()
{
    std::string str = "abc";
    std::thread thr(hello_ref, std::ref(str));
    thr.join();
    std::cout << "[Example 3] str is now: " << str << '\n';
}

// 4. 成员函数作为入口
class greeter
{
public:
    void hello()
    {
        std::cout << "[Example 4] Hello from Member Function!\n";
    }
};

void example4_member_function()
{
    greeter greet;
    std::thread thr(&greeter::hello, &greet);
    thr.join();
}

// 5. Lambda 表达式传参
void example5_lambda_args()
{
    std::thread thr([](int i1, int i2) {
        std::cout << "[Example 5] Sum of " << i1 << " and " << i2 << " is " << i1 + i2 << '\n';
        }, 2, 3);
    thr.join();
}

// 6. Lambda 表达式捕获局部变量
void example6_lambda_capture()
{
    int i = 3;
    std::thread thr([&i] {
        i *= 2;
        });
    thr.join();
    std::cout << "[Example 6] Captured i is now: " << i << '\n';
}

// --- 主函数 ---
int main()
{
    std::cout << "=== C++ Threading Examples ===\n" << std::endl;

    example1_pass_by_value();
    std::cout << "----------------------------" << std::endl;

    example2_pass_by_move();
    std::cout << "----------------------------" << std::endl;

    example3_pass_by_ref();
    std::cout << "----------------------------" << std::endl;

    example4_member_function();
    std::cout << "----------------------------" << std::endl;

    example5_lambda_args();
    std::cout << "----------------------------" << std::endl;

    example6_lambda_capture();

    std::cout << "\nAll threads finished successfully!" << std::endl;
    return 0;
}