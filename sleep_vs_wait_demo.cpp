// Pattern: Comparing fixed sleep vs condition-variable wait.
// Nature: Synchronous; wait() blocks until signaled, while sleep_for() just delays.
// Synchronization: condition_variable provides event-driven signaling; sleep_for provides no synchronization.
#include <chrono>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <thread>

static void run_sleep_example() {
    std::mutex m;
    bool ready = false;

    std::thread notifier([&]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        std::lock_guard<std::mutex> lock(m);
        ready = true;
    });

    auto start = std::chrono::steady_clock::now();
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    bool observed = false;
    {
        std::lock_guard<std::mutex> lock(m);
        observed = ready;
    }
    auto end = std::chrono::steady_clock::now();
    std::cout << "sleep_for waited "
              << std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count()
              << "ms, ready=" << (observed ? "true" : "false") << "\n";

    notifier.join();
}

static void run_wait_example() {
    std::mutex m;
    std::condition_variable cv;
    bool ready = false;

    std::thread notifier([&]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        {
            std::lock_guard<std::mutex> lock(m);
            ready = true;
        }
        cv.notify_one();
    });

    auto start = std::chrono::steady_clock::now();
    std::unique_lock<std::mutex> lock(m);
    cv.wait(lock, [&]() { return ready; });
    auto end = std::chrono::steady_clock::now();

    std::cout << "wait() returned after "
              << std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count()
              << "ms\n";

    notifier.join();
}

int main() {
    run_sleep_example();
    run_wait_example();

    // Common mistake: using sleep_for for synchronization.
    // Best practice: use condition_variable for event-driven coordination.

    return 0;
}

// g++ -std=c++17 -O2 -Wall -Wextra -pedantic sleep_vs_wait_demo.cpp -o demo
