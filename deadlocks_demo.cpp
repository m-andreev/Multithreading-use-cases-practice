// Pattern: Deadlock demonstration with inconsistent lock ordering.
// Nature: Synchronous; threads block while acquiring mutexes.
// Synchronization: Two mutexes are acquired in different orders, illustrating how circular wait can occur.
#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>

static void lock_a_then_b(std::timed_mutex& a, std::timed_mutex& b) {
    // Time Complexity: O(1) for lock attempt (but wait time can be unbounded)
    // Space Complexity: O(1)
    std::lock_guard<std::timed_mutex> lock_a(a);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    // If we used lock() here, the program could deadlock indefinitely.
    if (b.try_lock_for(std::chrono::milliseconds(200))) {
        std::cout << "Thread 1 acquired both locks\n";
        b.unlock();
    } else {
        std::cout << "Thread 1 blocked on second lock (potential deadlock)\n";
    }
}

static void lock_b_then_a(std::timed_mutex& a, std::timed_mutex& b) {
    std::lock_guard<std::timed_mutex> lock_b(b);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    if (a.try_lock_for(std::chrono::milliseconds(200))) {
        std::cout << "Thread 2 acquired both locks\n";
        a.unlock();
    } else {
        std::cout << "Thread 2 blocked on second lock (potential deadlock)\n";
    }
}

int main() {
    std::timed_mutex m1;
    std::timed_mutex m2;

    // Two threads take locks in opposite order -> classic deadlock risk.
    std::thread t1(lock_a_then_b, std::ref(m1), std::ref(m2));
    std::thread t2(lock_b_then_a, std::ref(m1), std::ref(m2));

    t1.join();
    t2.join();

    std::cout << "If we used lock() instead of try_lock_for(), program could hang.\n";

    // Best practice: lock multiple mutexes in a consistent order or use std::lock / std::scoped_lock.
    // Common mistake: acquiring multiple mutexes in different orders across threads.

    return 0;
}
