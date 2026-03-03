// Pattern: Asynchronous task execution with std::async and std::future.
// Nature: Asynchronous; work runs on a separate thread and the caller can do other work.
// Synchronization: The main thread blocks on future::get() to retrieve the result once ready.
#include <chrono>
#include <future>
#include <iostream>
#include <thread>

static int heavy_work() {
    // Time Complexity: O(n)
    // Space Complexity: O(1)
    int sum = 0;
    for (int i = 0; i < 1000000; ++i) {
        sum += i;
    }
    return sum;
}

int main() {
    std::future<int> f = std::async(std::launch::async, heavy_work);

    // Simulate doing other work while the async task runs.
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    std::cout << "Doing other work...\n";

    int result = f.get();
    std::cout << "Result=" << result << "\n";

    // Common mistake: omitting std::launch::async, which can make the call deferred.
    // Best practice: always specify a launch policy to avoid accidental deferred execution.

    return 0;
}

// g++ -std=c++17 -O2 -Wall -Wextra -pedantic async_demo.cpp -o demo
