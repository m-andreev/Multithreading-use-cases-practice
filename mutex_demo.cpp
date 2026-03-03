// Pattern: Mutual exclusion with std::mutex.
// Nature: Synchronous; threads block while the mutex is held.
// Synchronization: A mutex guards the shared counter; lock_guard provides scoped locking.
#include <iostream>
#include <mutex>
#include <thread>

static void increment_with_lock(int& counter, int iterations, std::mutex& m) {
    // Time Complexity: O(n)
    // Space Complexity: O(1)
    for (int i = 0; i < iterations; ++i) {
        // Protect access to shared data.
        std::lock_guard<std::mutex> lock(m);
        ++counter;
        // lock_guard releases the mutex when it goes out of scope.
    }
}

int main() {
    const int iterations = 200000;
    int counter = 0;
    std::mutex m;

    // Two threads increment the same counter, but access is serialized.
    std::thread t1(increment_with_lock, std::ref(counter), iterations, std::ref(m));
    std::thread t2(increment_with_lock, std::ref(counter), iterations, std::ref(m));

    t1.join();
    t2.join();

    std::cout << "Expected: " << (iterations * 2) << "\n";
    std::cout << "Actual:   " << counter << "\n";

    // Common mistake: manual lock()/unlock() that is not exception-safe.
    // Best practice: use std::lock_guard or std::scoped_lock.

    return 0;
}
