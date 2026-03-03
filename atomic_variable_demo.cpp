// Pattern: Atomic counter using std::atomic (lock-free synchronization).
// Nature: Synchronous; each atomic operation completes immediately without blocking.
// Synchronization: Atomic read-modify-write ensures race-free updates; relaxed ordering is enough for a pure counter.
#include <atomic>
#include <iostream>
#include <thread>

static void increment(std::atomic<int>& counter, int iterations) {
    // Time Complexity: O(n)
    // Space Complexity: O(1)
    for (int i = 0; i < iterations; ++i) {
        counter.fetch_add(1, std::memory_order_relaxed);
    }
}

int main() {
    const int iterations = 200000;
    std::atomic<int> counter{0};

    std::thread t1(increment, std::ref(counter), iterations);
    std::thread t2(increment, std::ref(counter), iterations);

    t1.join();
    t2.join();

    std::cout << "Expected: " << (iterations * 2) << "\n";
    std::cout << "Actual:   " << counter.load() << "\n";

    // Common mistake: mixing atomic and non-atomic accesses to the same variable.
    // Best practice: use memory_order_relaxed for counters when only atomicity is required.

    return 0;
}

// g++ -std=c++17 -O2 -Wall -Wextra -pedantic atomic_variable_demo.cpp -o demo
