// Pattern: Deadlock-free locking of multiple mutexes with std::lock.
// Nature: Synchronous; threads block until all mutexes are acquired.
// Synchronization: std::lock acquires all mutexes atomically; adopt_lock hands ownership to lock_guard.
#include <iostream>
#include <mutex>
#include <thread>

static void work(std::mutex& m1, std::mutex& m2, int& x) {
    // Time Complexity: O(1)
    // Space Complexity: O(1)
    std::lock(m1, m2);
    std::lock_guard<std::mutex> lk1(m1, std::adopt_lock);
    std::lock_guard<std::mutex> lk2(m2, std::adopt_lock);
    ++x;
    std::cout << "work done\n";
}

int main() {
    std::mutex m1;
    std::mutex m2;
    int x = 0;

    std::thread t1(work, std::ref(m1), std::ref(m2), std::ref(x));
    std::thread t2(work, std::ref(m1), std::ref(m2), std::ref(x));

    t1.join();
    t2.join();

    std::cout << "x=" << x << "\n";

    // Common mistake: locking m1 and m2 in different orders across threads.
    // Best practice: use std::lock + adopt_lock or std::scoped_lock.

    return 0;
}

// g++ -std=c++17 -O2 -Wall -Wextra -pedantic std_lock_demo.cpp -o demo
