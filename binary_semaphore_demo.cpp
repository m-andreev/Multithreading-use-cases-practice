// Pattern: Binary semaphore for signaling between threads.
// Nature: Synchronous; a thread blocks until a permit is released.
// Synchronization: acquire() waits on a condition variable (or std::binary_semaphore in C++20) until a single permit is available.
#include <chrono>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <thread>

#if __has_include(<semaphore>)
  #include <semaphore>
#endif

#if defined(__cpp_lib_semaphore) && __cpp_lib_semaphore >= 201907L
using BinarySemaphore = std::binary_semaphore;
#else
class BinarySemaphore {
private:
    std::mutex m_;
    std::condition_variable cv_;
    bool available_{false};

public:
    explicit BinarySemaphore(int initial = 0) : available_(initial > 0) {}

    void release() {
        std::lock_guard<std::mutex> lock(m_);
        available_ = true;
        cv_.notify_one();
    }

    void acquire() {
        std::unique_lock<std::mutex> lock(m_);
        cv_.wait(lock, [&]() { return available_; });
        available_ = false;
    }
};
#endif

int main() {
    BinarySemaphore sem(0);

    std::thread waiter([&]() {
        // Time Complexity: O(1) for acquire
        // Space Complexity: O(1)
        std::cout << "Waiting...\n";
        sem.acquire();
        std::cout << "Acquired\n";
    });

    std::thread notifier([&]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        std::cout << "Releasing\n";
        sem.release();
    });

    waiter.join();
    notifier.join();

    // Common mistake: using a semaphore as a mutex when mutual exclusion is required.
    // Best practice: use semaphores for signaling or limiting concurrency, and mutexes for exclusive access.

    return 0;
}

// g++ -std=c++17 -O2 -Wall -Wextra -pedantic binary_semaphore_demo.cpp -o demo
// For std::binary_semaphore (C++20): g++ -std=c++20 -O2 -Wall -Wextra -pedantic binary_semaphore_demo.cpp -o demo
