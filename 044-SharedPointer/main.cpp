#include <memory>
#include <iostream>
#include <thread>
#include <mutex>

// --- 1. 基本操作命名空间 ---
namespace Operations {
    void run() {
        std::cout << "--- Running Operations Example ---\n";

        // 使用构造函数（不推荐，效率较低）
        std::shared_ptr<int> ptr1(new int(42));

        // 推荐使用 std::make_shared（内存布局更紧凑，效率更高）
        auto ptr2 = std::make_shared<int>(42);

        // 解引用
        std::cout << "ptr1 value: " << *ptr1 << '\n';

        // 赋值与拷贝（增加引用计数）
        ptr1 = ptr2;
        std::shared_ptr<int> ptr3(ptr2);

        // 移动语义（ptr2 变为空，所有权转移给 ptr4，不改变引用计数）
        std::shared_ptr<int> ptr4(std::move(ptr2));

        if (ptr2 == nullptr) {
            std::cout << "ptr2 is now null after move.\n";
        }

        // 释放内存
        ptr1 = nullptr;
        std::cout << "Operations example finished.\n\n";
    }
}

// --- 2. 内部状态（引用计数）线程安全命名空间 ---
namespace InternalState {
    std::shared_ptr<int> global_shptr = std::make_shared<int>(100);

    void func() {
        // 原子操作：增加引用计数在多线程下是安全的
        std::shared_ptr<int> local_shp = global_shptr;
        // 即使多个线程同时创建拷贝，控制块内的计数器也会正确更新
    }

    void run() {
        std::cout << "--- Running Internal State (Thread Safety) Example ---\n";
        std::thread thr1(func);
        std::thread thr2(func);
        thr1.join();
        thr2.join();
        std::cout << "Reference counting remains consistent.\n\n";
    }
}

// --- 3. 外部状态（指向的数据）线程安全命名空间 ---
namespace ExternalData {
    std::shared_ptr<int> global_shptr = std::make_shared<int>(42);
    std::mutex mtx;

    void update_value(int new_val) {
        // 修改 shared_ptr 指向的内容不是原子的，必须加锁
        std::lock_guard<std::mutex> lock(mtx);
        *global_shptr = new_val;
    }

    void run() {
        std::cout << "--- Running External Data (Thread Safety) Example ---\n";
        std::cout << "Initial value: " << *global_shptr << '\n';

        std::thread thr1(update_value, 5);
        std::thread thr2(update_value, 7);

        thr1.join();
        thr2.join();

        std::cout << "Final value: " << *global_shptr << '\n';
        std::cout << "External data example finished.\n";
    }
}

// --- 主程序 ---
int main() {
    // 演示基本操作
    Operations::run();

    // 演示引用计数（内部状态）的安全性
    InternalState::run();

    // 演示指向内容（外部状态）的同步需求
    ExternalData::run();

    return 0;
}