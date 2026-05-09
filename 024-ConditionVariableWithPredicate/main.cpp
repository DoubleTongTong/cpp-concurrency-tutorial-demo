#include <iostream>
#include <thread>
#include <condition_variable>
#include <string>
#include <mutex>
#include <chrono>

using namespace std::chrono;

// ============================================================================
// 1. Lost Wakeup 示例：展示如果不检查状态，通知可能会在等待之前丢失
// ============================================================================
namespace LostWakeup {
    std::string sdata;
    std::mutex mut;
    std::condition_variable cond_var;

    void reader() {
        std::unique_lock<std::mutex> uniq_lck(mut);
        std::cout << "[LostWakeup] Reader thread sleeping...\n";

        // 危险：没有谓词（predicate）。如果 notify 先于 wait 发生，这里将永远阻塞。
        cond_var.wait(uniq_lck);

        std::cout << "[LostWakeup] Reader thread wakes up. Data: " << sdata << "\n";
    }

    void writer() {
        {
            std::lock_guard<std::mutex> lck_guard(mut);
            std::this_thread::sleep_for(500ms);
            sdata = "Populated (LostWakeup)";
        }
        std::cout << "[LostWakeup] Writer thread sends notification\n";
        cond_var.notify_one();
    }

    void run() {
        sdata = "Empty";
        std::thread write(writer);
        // 故意延迟启动 reader，确保 writer 先完成，导致 notify 丢失
        std::this_thread::sleep_for(1s);
        std::thread read(reader);

        write.join();
        std::cout << "[LostWakeup] Warning: Reader might be stuck now...\n";
        read.join();
    }
}

// ============================================================================
// 2. With Predicate 示例：使用 bool 标志位解决丢失唤醒和虚假唤醒问题
// ============================================================================
namespace WithPredicate {
    std::string sdata;
    std::mutex mut;
    std::condition_variable cond_var;
    bool condition = false;

    void reader() {
        std::unique_lock<std::mutex> uniq_lck(mut);
        std::cout << "[WithPredicate] Reader thread ready to wait...\n";

        // 安全：即使 notify 先发生，谓词返回 true，wait 也不会阻塞
        cond_var.wait(uniq_lck, [] { return condition; });

        std::cout << "[WithPredicate] Reader wakes up. Data: " << sdata << "\n";
    }

    void writer() {
        {
            std::lock_guard<std::mutex> lck_guard(mut);
            std::this_thread::sleep_for(1s);
            sdata = "Populated (WithPredicate)";
            condition = true;
        }
        std::cout << "[WithPredicate] Writer sends notification\n";
        cond_var.notify_one();
    }

    void run() {
        condition = false;
        sdata = "Empty";
        std::thread write(writer);
        std::this_thread::sleep_for(500ms);
        std::thread read(reader);
        write.join();
        read.join();
    }
}

// ============================================================================
// 3. Multi Reader 示例：展示 notify_all() 唤醒所有等待线程
// ============================================================================
namespace MultiReader {
    std::string sdata;
    std::mutex mut;
    std::condition_variable cond_var;
    bool condition = false;

    void reader(int id) {
        std::unique_lock<std::mutex> uniq_lck(mut);
        cond_var.wait(uniq_lck, [] { return condition; });
        std::cout << "[MultiReader] Reader " << id << " woke up. Data: " << sdata << "\n";
    }

    void writer() {
        {
            std::lock_guard<std::mutex> lck_guard(mut);
            std::this_thread::sleep_for(1s);
            sdata = "Populated (Multi)";
            condition = true;
        }
        std::cout << "[MultiReader] Writer notifying ALL\n";
        cond_var.notify_all();
    }

    void run() {
        condition = false;
        sdata = "Empty";
        std::thread read1(reader, 1);
        std::thread read2(reader, 2);
        std::thread read3(reader, 3);
        std::thread write(writer);

        write.join();
        read1.join();
        read2.join();
        read3.join();
    }
}

// ============================================================================
// Main 入口
// ============================================================================
int main() {
    std::cout << "--- Starting WithPredicate Example ---\n";
    WithPredicate::run();

    std::cout << "\n--- Starting MultiReader Example ---\n";
    MultiReader::run();

    std::cout << "\n--- Starting LostWakeup Example (Expected to hang) ---\n";
    LostWakeup::run();

    std::cout << "\nAll examples finished.\n";
    return 0;
}