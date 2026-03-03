// Pattern: Basic thread lifecycle (create, join, detach).
// Nature: Mixed; join is synchronous (waits), detach is asynchronous (fire-and-forget).
// Synchronization: join() blocks until completion; detach() releases ownership so the thread runs independently.
#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>

static std::mutex cout_mutex;

static void worker(const char* name, int loops, int delay_ms) {
    // Time Complexity: O(n)
    // Space Complexity: O(1)
    for (int i = 0; i < loops; ++i) {
        {
            std::lock_guard<std::mutex> lock(cout_mutex);
            std::cout << name << " step " << i << "\n";
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(delay_ms));
    }
}

int main() {
    std::thread t1(worker, "join-thread", 3, 100);
    std::thread t2(worker, "detach-thread", 3, 120);

    // join(): wait for the thread to finish.
    t1.join();

    // detach(): let the thread run independently.
    // Note: the process must stay alive long enough for detached work to complete.
    t2.detach();

    // Give the detached thread time to finish before main exits.
    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    // Common mistake: forgetting to join or detach -> std::terminate.
    // Best practice: always call join() or detach() exactly once.

    return 0;
}

// g++ -std=c++17 -O2 -Wall -Wextra -pedantic thread_create_join_detach_demo.cpp -o demo
