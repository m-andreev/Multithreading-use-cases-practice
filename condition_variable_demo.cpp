// Pattern: Condition variable for thread coordination.
// Nature: Synchronous; waiting threads block until notified.
// Synchronization: A mutex protects shared state while wait() releases and re-acquires it around the predicate check.
#include <chrono>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <thread>

int main() {
    std::mutex m;
    std::condition_variable cv;
    bool ready = false;
    int value = 0;

    // Thread 1: waits until the condition becomes true (ready == true)
    std::thread waiter([&]() {
        // Time Complexity: O(1) to begin waiting; actual wait time is unbounded
        // Space Complexity: O(1)
        std::unique_lock<std::mutex> lock(m);
        // Always use a predicate to guard against spurious wakeups.
        cv.wait(lock, [&]() { return ready; });
        std::cout << "Waiter got value=" << value << "\n";
    });

    // Thread 2: updates the state and notifies the waiter
    std::thread notifier([&]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        {
            std::lock_guard<std::mutex> lock(m);
            value = 42;
            ready = true;
        }
        cv.notify_one();
    });

    waiter.join();
    notifier.join();

    // Common mistake: notifying without holding the mutex can race with state updates.
    // Best practice: protect shared state with the mutex, then notify.

    return 0;
}
