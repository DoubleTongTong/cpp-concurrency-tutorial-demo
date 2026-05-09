#include <thread>
#include <iostream>
#include <exception>
#include <utility>

// --- VERSION 1: UNSAFE ---
namespace Unsafe {
    void hello() { std::cout << "[Unsafe] Hello, Thread!\n"; }

    void run() {
        try {
            std::thread thr(hello);

            // This throw skips thr.join()
            throw std::exception();

            thr.join();
        }
        catch (const std::exception& e) {
            std::cout << "[Unsafe] Exception caught. (Warning: This will likely crash/terminate now)\n";
            // Destructor for 'thr' is called here. 
            // Since it is joinable and join() wasn't called, std::terminate() is triggered.
        }
    }
}

// --- VERSION 2: SAFE (VERBOSE) ---
namespace SafeVerbose {
    void hello() { std::cout << "[SafeVerbose] Hello, Thread!\n"; }

    void run() {
        std::thread thr(hello);
        try {
            throw std::exception();
            thr.join();
        }
        catch (const std::exception& e) {
            std::cout << "[SafeVerbose] Exception caught. Manually joining...\n";
            if (thr.joinable()) {
                thr.join(); // Explicitly joining in catch block
            }
        }
    }
}

// --- VERSION 3: THREAD GUARD (RAII) ---
namespace ThreadGuard {
    class thread_guard {
        std::thread thr;
    public:
        explicit thread_guard(std::thread&& t) : thr(std::move(t)) {}

        // RAII: Destructor handles the join automatically during stack unwinding
        ~thread_guard() {
            if (thr.joinable()) {
                std::cout << "[ThreadGuard] Destructor automatically joining thread...\n";
                thr.join();
            }
        }

        // Prevent copying
        thread_guard(const thread_guard&) = delete;
        thread_guard& operator=(const thread_guard&) = delete;
    };

    void hello() { std::cout << "[ThreadGuard] Hello, Thread!\n"; }

    void run() {
        try {
            std::thread thr(hello);
            thread_guard tguard{ std::move(thr) };

            throw std::exception();
        }
        catch (const std::exception& e) {
            std::cout << "[ThreadGuard] Exception caught.\n";
        }
    }
}

// --- MAIN ENTRY POINT ---
int main() {
    std::cout << "\n--- Starting Unsafe (Expect crash) ---\n";
    // NOTE: In C++, if an std::thread is destroyed while still joinable, 
    // it calls std::terminate(). This will stop the whole program.
    
    //Unsafe::run();

    std::cout << "--- Starting SafeVerbose ---\n";
    SafeVerbose::run();

    std::cout << "\n--- Starting ThreadGuard ---\n";
    ThreadGuard::run();

    return 0;
}