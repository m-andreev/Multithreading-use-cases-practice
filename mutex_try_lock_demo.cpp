// Pattern: Non-blocking mutex acquisition with try_lock and backoff.
// Nature: Synchronous; each try_lock attempt completes immediately.
// Synchronization: The mutex provides mutual exclusion; a sleep-based backoff avoids busy spinning.
#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>

static void hold_lock(std::mutex& m) {
    std::lock_guard<std::mutex> lock(m);
    std::this_thread::sleep_for(std::chrono::milliseconds(300));
}

static void try_lock_loop(std::mutex& m) {
    // Time Complexity: O(k) for k attempts
    // Space Complexity: O(1)
    for (int i = 0; i < 5; ++i) {
        if (m.try_lock()) {
            std::cout << "Thread 2 acquired lock on attempt " << i << "\n";
            m.unlock();
            return;
        } else {
            std::cout << "Thread 2 failed to lock (attempt " << i << ")\n";
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(80));
    }
}

int main() {
    std::mutex m;

    std::thread t1(hold_lock, std::ref(m));
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    std::thread t2(try_lock_loop, std::ref(m));

    t1.join();
    t2.join();

    // Common mistake: spinning without sleep, which wastes CPU.
    // Best practice: combine try_lock with backoff or sleep.

    return 0;
}

// g++ -std=c++17 -O2 -Wall -Wextra -pedantic mutex_try_lock_demo.cpp -o demo
