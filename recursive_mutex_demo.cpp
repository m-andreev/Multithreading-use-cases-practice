// Pattern: Recursive mutex to allow re-entrant locking by the same thread.
// Nature: Synchronous; other threads block until the mutex is fully released.
// Synchronization: std::recursive_mutex tracks lock count per thread and only releases when all locks are undone.
#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>

static std::recursive_mutex rm;

static void recursive_function(int depth) {
    std::lock_guard<std::recursive_mutex> lock(rm);
    std::cout << "depth=" << depth << "\n";
    if (depth > 0) {
        recursive_function(depth - 1);
    }
}

static void other_thread_try() {
    std::lock_guard<std::recursive_mutex> lock(rm);
    std::cout << "other thread acquired lock\n";
}

int main() {
    std::thread t1([]() {
        // Time Complexity: O(n) for recursion depth
        // Space Complexity: O(n) for call stack
        recursive_function(3);
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    std::thread t2(other_thread_try);

    t1.join();
    t2.join();

    // Common mistake: using recursive_mutex when a normal mutex would suffice.
    // Best practice: refactor to avoid re-entrant locking unless it is truly necessary.

    return 0;
}

// g++ -std=c++17 -O2 -Wall -Wextra -pedantic recursive_mutex_demo.cpp -o demo
