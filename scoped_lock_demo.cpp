// Pattern: Scoped locking of multiple mutexes with std::scoped_lock.
// Nature: Synchronous; threads block until all mutexes are acquired.
// Synchronization: scoped_lock uses std::lock internally to avoid deadlock and unlocks on scope exit.
#include <iostream>
#include <mutex>
#include <thread>

static void update_both(int& a, int& b, std::mutex& m1, std::mutex& m2) {
    // Time Complexity: O(1)
    // Space Complexity: O(1)
    std::scoped_lock lock(m1, m2);
    ++a;
    ++b;
    std::cout << "updated a and b\n";
}

int main() {
    int a = 0;
    int b = 0;
    std::mutex m1;
    std::mutex m2;

    std::thread t1(update_both, std::ref(a), std::ref(b), std::ref(m1), std::ref(m2));
    std::thread t2(update_both, std::ref(a), std::ref(b), std::ref(m1), std::ref(m2));

    t1.join();
    t2.join();

    std::cout << "a=" << a << " b=" << b << "\n";

    // Common mistake: manually locking multiple mutexes in different orders.
    // Best practice: use scoped_lock or std::lock for consistent lock ordering.

    return 0;
}

// g++ -std=c++17 -O2 -Wall -Wextra -pedantic scoped_lock_demo.cpp -o demo
