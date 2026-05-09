#include <iostream>
#include <thread>
#include <vector>
#include <mutex>
#include <condition_variable>
#include <chrono>

// --- 命名空间：Counting ---
namespace Counting {
    class Semaphore {
    private:
        std::mutex mtx;
        std::condition_variable cv;
        int counter{ 0 };
    public:
        void release() {
            std::lock_guard<std::mutex> lock(mtx);
            std::cout << "[Counting] Adding item. ";
            ++counter;
            count();
            cv.notify_all();
        }

        void acquire() {
            std::unique_lock<std::mutex> lock(mtx);
            std::cout << "[Counting] Attempting to remove... ";
            while (counter == 0) {
                cv.wait(lock);
            }
            --counter;
            count();
        }

        void count() const {
            std::cout << "Current counter: " << counter << std::endl;
        }
    };
}

// --- 命名空间：Binary ---
namespace Binary {
    class Semaphore {
    private:
        std::mutex mtx;
        std::condition_variable cv;
        int counter{ 0 };
        const int max_count{ 1 };
    public:
        void release() {
            std::lock_guard<std::mutex> lock(mtx);
            std::cout << "[Binary] Adding item. ";
            if (counter < max_count) {
                ++counter;
            }
            count();
            cv.notify_all();
        }

        void acquire() {
            std::unique_lock<std::mutex> lock(mtx);
            std::cout << "[Binary] Attempting to remove... ";
            while (counter == 0) {
                cv.wait(lock);
            }
            --counter;
            count();
        }

        void count() const {
            std::cout << "Current counter: " << counter << std::endl;
        }
    };
}

// --- 通用测试函数模板 ---
template <typename T>
void run_test(const std::string& type_name) {
    std::cout << "\n--- Starting " << type_name << " Test ---\n";
    T sem;
    std::vector<std::thread> tasks;

    auto insert = [&sem]() {
        sem.release();
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        };

    auto relinquish = [&sem] {
        sem.acquire();
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        };

    // 混合测试：2个释放，4个获取，再3个释放
    for (int i = 0; i < 2; ++i) tasks.push_back(std::thread(insert));
    for (int i = 0; i < 4; ++i) tasks.push_back(std::thread(relinquish));
    for (int i = 0; i < 3; ++i) tasks.push_back(std::thread(insert));

    for (auto& task : tasks) {
        if (task.joinable()) task.join();
    }
    std::cout << "--- " << type_name << " Test Finished ---\n";
}

int main() {
    // 测试计数信号量
    run_test<Counting::Semaphore>("Counting Semaphore");

    // 测试二元信号量
    run_test<Binary::Semaphore>("Binary Semaphore");

    return 0;
}