// Pattern: Producer-consumer with mutex + condition variable.
// Nature: Synchronous; the consumer blocks while waiting for items.
// Synchronization: A mutex guards the queue and a condition_variable signals when items are available or production is done.
#include <chrono>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <queue>
#include <thread>

int main() {
    std::mutex m;
    std::condition_variable cv;
    std::queue<int> q;
    bool done = false;
    const int items = 5;

    // Producer: generates items
    std::thread producer([&]() {
        // Time Complexity: O(n) for n items
        // Space Complexity: O(n) for the queue
        for (int i = 1; i <= items; ++i) {
            {
                std::lock_guard<std::mutex> lock(m);
                q.push(i);
                std::cout << "Produced " << i << "\n";
            }
            cv.notify_one();
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        {
            std::lock_guard<std::mutex> lock(m);
            done = true;
        }
        cv.notify_one();
    });

    // Consumer: processes items
    std::thread consumer([&]() {
        while (true) {
            std::unique_lock<std::mutex> lock(m);
            cv.wait(lock, [&]() { return done || !q.empty(); });

            while (!q.empty()) {
                int value = q.front();
                q.pop();
                lock.unlock();
                std::cout << "Consumed " << value << "\n";
                lock.lock();
            }

            if (done) {
                break;
            }
        }
    });

    producer.join();
    consumer.join();

    // Common mistake: using if instead of a while predicate, which can miss spurious wakeups.
    // Best practice: always wait on a predicate like (done || !q.empty()).

    return 0;
}
