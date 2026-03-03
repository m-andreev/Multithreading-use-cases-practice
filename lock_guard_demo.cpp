// Pattern: RAII-based locking with std::lock_guard.
// Nature: Synchronous; threads block when the mutex is held.
// Synchronization: lock_guard acquires the mutex on construction and releases it on destruction.
#include <iostream>
#include <mutex>
#include <thread>

static void safe_increment(int& counter, int iterations, std::mutex& m) {
    // Time Complexity: O(n)
    // Space Complexity: O(1)
    for (int i = 0; i < iterations; ++i) {
        std::lock_guard<std::mutex> lock(m);
        ++counter;
    }
}

int main() {
    int counter = 0;
    std::mutex m;
    const int iterations = 100000;

    std::thread t1(safe_increment, std::ref(counter), iterations, std::ref(m));
    std::thread t2(safe_increment, std::ref(counter), iterations, std::ref(m));

    t1.join();
    t2.join();

    std::cout << "Expected: " << (iterations * 2) << "\n";
    std::cout << "Actual:   " << counter << "\n";

    // Common mistake: manual lock/unlock that can leak a lock on early return or exception.
    // Best practice: use lock_guard to guarantee exception-safe unlocking.

    return 0;
}

// g++ -std=c++17 -O2 -Wall -Wextra -pedantic lock_guard_demo.cpp -o demo
