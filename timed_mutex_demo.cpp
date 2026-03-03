// Pattern: Timed mutex with bounded waiting.
// Nature: Synchronous; a thread blocks up to a timeout when acquiring the mutex.
// Synchronization: try_lock_for waits for the mutex and returns failure if the timeout expires.
#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>

static void lock_long(std::timed_mutex& m) {
    std::lock_guard<std::timed_mutex> lock(m);
    std::this_thread::sleep_for(std::chrono::milliseconds(300));
}

static void try_timed(std::timed_mutex& m) {
    // Time Complexity: O(1) for the lock attempt
    // Space Complexity: O(1)
    if (m.try_lock_for(std::chrono::milliseconds(150))) {
        std::cout << "Thread 2 acquired lock\n";
        m.unlock();
    } else {
        std::cout << "Thread 2 timed out\n";
    }
}

int main() {
    std::timed_mutex m;

    std::thread t1(lock_long, std::ref(m));
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    std::thread t2(try_timed, std::ref(m));

    t1.join();
    t2.join();

    // Common mistake: ignoring the timeout result and assuming the lock was acquired.
    // Best practice: handle timeout failures and keep critical sections short.

    return 0;
}

// g++ -std=c++17 -O2 -Wall -Wextra -pedantic timed_mutex_demo.cpp -o demo
