// Pattern: Comparison of mutex (exclusive access) vs counting semaphore (limited concurrency).
// Nature: Synchronous; threads block when permits or the mutex are unavailable.
// Synchronization: The mutex admits one thread at a time, while the semaphore allows up to N concurrent entrants.
#include <chrono>
#include <condition_variable>
#include <iostream>
#include <mutex>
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

static void mutex_section(std::mutex& m, const char* name) {
    std::lock_guard<std::mutex> lock(m);
    std::cout << name << " entered mutex section\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(150));
    std::cout << name << " leaving mutex section\n";
}

static void semaphore_section(CountingSemaphore& s, const char* name) {
    s.acquire();
    std::cout << name << " entered semaphore section\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(150));
    std::cout << name << " leaving semaphore section\n";
    s.release();
}

int main() {
    std::mutex m;
    std::cout << "=== Mutex (serialized) ===\n";
    std::thread t1(mutex_section, std::ref(m), "T1");
    std::thread t2(mutex_section, std::ref(m), "T2");
    t1.join();
    t2.join();

    std::cout << "\n=== Semaphore (2 permits) ===\n";
    CountingSemaphore sem(2); // Allow up to 2 threads concurrently
    std::thread t3(semaphore_section, std::ref(sem), "T1");
    std::thread t4(semaphore_section, std::ref(sem), "T2");
    t3.join();
    t4.join();

    // Common mistake: using a semaphore where exclusive access is required.
    // Best practice: use a mutex for exclusivity and a semaphore to limit concurrency.

    return 0;
}

// g++ -std=c++17 -O2 -Wall -Wextra -pedantic mutex_vs_semaphore_demo.cpp -o demo
