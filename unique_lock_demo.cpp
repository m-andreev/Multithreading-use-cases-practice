// Pattern: Flexible locking with std::unique_lock.
// Nature: Synchronous; threads block while the mutex is held.
// Synchronization: unique_lock allows deferred locking and manual unlock/relock of the mutex.
#include <iostream>
#include <mutex>
#include <thread>

static void do_work(int& value, std::mutex& m) {
    // Time Complexity: O(1) for lock/unlock operations
    // Space Complexity: O(1)
    std::unique_lock<std::mutex> lock(m, std::defer_lock);

    // Do a protected section...
    lock.lock();
    value += 1;
    lock.unlock();

    // Do some work without the lock...

    lock.lock();
    value += 1;
}

int main() {
    int value = 0;
    std::mutex m;

    std::thread t1(do_work, std::ref(value), std::ref(m));
    std::thread t2(do_work, std::ref(value), std::ref(m));

    t1.join();
    t2.join();

    std::cout << "value=" << value << " (expected 4)\n";

    // Common mistake: using unique_lock when lock_guard would be sufficient.
    // Best practice: choose unique_lock only when you need manual lock management.

    return 0;
}

// g++ -std=c++17 -O2 -Wall -Wextra -pedantic unique_lock_demo.cpp -o demo
