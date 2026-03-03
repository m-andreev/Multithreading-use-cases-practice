// Pattern: Thread-safe singleton (Meyers singleton).
// Nature: Synchronous; initialization and state access are protected.
// Synchronization: C++11 guarantees thread-safe static initialization, and a mutex guards mutable state.
#include <iostream>
#include <mutex>
#include <thread>

class Singleton {
private:
    Singleton() = default;
    int counter_{0};
    mutable std::mutex m_;

public:
    static Singleton& instance() {
        static Singleton s; // thread-safe initialization
        return s;
    }

    void add() {
        std::lock_guard<std::mutex> lock(m_);
        ++counter_;
    }

    int value() const {
        std::lock_guard<std::mutex> lock(m_);
        return counter_;
    }
};

int main() {
    std::thread t1([]() { Singleton::instance().add(); });
    std::thread t2([]() { Singleton::instance().add(); });

    t1.join();
    t2.join();

    std::cout << "Singleton value=" << Singleton::instance().value() << "\n";

    // Common mistake: double-checked locking without proper memory barriers.
    // Best practice: use a Meyers singleton (function-local static).

    return 0;
}

// g++ -std=c++17 -O2 -Wall -Wextra -pedantic thread_safe_singleton_demo.cpp -o demo
