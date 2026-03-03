// Pattern: Race condition demonstration (unsynchronized shared state).
// Nature: Asynchronous; threads proceed without coordination.
// Synchronization: None, which intentionally exposes a data race.
#include <chrono>
#include <iostream>
#include <thread>

static void increment_without_lock(int& counter, int iterations) {
    // Time Complexity: O(n) for n increments
    // Space Complexity: O(1)
    // Warning: this is a data race (undefined behavior)!
    // ++counter is a read-modify-write operation.
    for (int i = 0; i < iterations; ++i) {
        ++counter; // unsynchronized increment
        if ((i % 10000) == 0) {
            std::this_thread::yield(); // encourage more interleaving
        }
    }
}

int main() {
    const int iterations = 500000;
    int counter = 0;

    // Step 1: start two threads that modify the same variable.
    std::thread t1(increment_without_lock, std::ref(counter), iterations);
    std::thread t2(increment_without_lock, std::ref(counter), iterations);

    // Step 2: wait for both threads to finish.
    t1.join();
    t2.join();

    // Step 3: compare expected vs actual result.
    const int expected = iterations * 2;
    std::cout << "Expected: " << expected << "\n";
    std::cout << "Actual:   " << counter << "\n";

    // If Actual < Expected, increments were lost due to races.
    // Data race = undefined behavior -> results are not reliable.

    // Common mistake: using volatile for synchronization.
    // volatile does not provide atomicity or prevent race conditions.

    // Best practice: use std::mutex or std::atomic.

    return 0;
}
