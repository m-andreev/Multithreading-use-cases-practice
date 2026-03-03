// Pattern: Producer-consumer with counting semaphores.
// Nature: Synchronous; threads block on semaphore acquire.
// Synchronization: Semaphores track free slots and available items, while a mutex protects the queue itself.
#include <chrono>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <queue>
#include <thread>

class CountingSemaphore {
private:
    std::mutex m_;
    std::condition_variable cv_;
    int count_;

public:
    explicit CountingSemaphore(int initial) : count_(initial) {}

    void acquire() {
        std::unique_lock<std::mutex> lock(m_);
        cv_.wait(lock, [&]() { return count_ > 0; });
        --count_;
    }

    void release() {
        std::lock_guard<std::mutex> lock(m_);
        ++count_;
        cv_.notify_one();
    }
};

int main() {
    const int capacity = 3;
    const int items = 5;

    std::queue<int> q;
    std::mutex m;

    CountingSemaphore slots(capacity); // available free slots
    CountingSemaphore data(0);         // available produced items

    std::thread producer([&]() {
        // Time Complexity: O(n)
        // Space Complexity: O(capacity)
        for (int i = 1; i <= items; ++i) {
            slots.acquire();
            {
                std::lock_guard<std::mutex> lock(m);
                q.push(i);
                std::cout << "Produced " << i << "\n";
            }
            data.release();
            std::this_thread::sleep_for(std::chrono::milliseconds(80));
        }
    });

    std::thread consumer([&]() {
        for (int i = 1; i <= items; ++i) {
            data.acquire();
            int value = 0;
            {
                std::lock_guard<std::mutex> lock(m);
                value = q.front();
                q.pop();
            }
            slots.release();
            std::cout << "Consumed " << value << "\n";
        }
    });

    producer.join();
    consumer.join();

    // Common mistake: relying only on a mutex without semaphores for capacity/availability.
    // Best practice: use semaphores for counts plus a mutex for queue integrity.

    return 0;
}

// g++ -std=c++17 -O2 -Wall -Wextra -pedantic producer_consumer_semaphore_demo.cpp -o demo
