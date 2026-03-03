// Pattern: Thread-safe initialization of function-local static (Meyers-style).
// Nature: Synchronous; threads block while the static is being initialized.
// Synchronization: The C++ runtime guards first-time initialization so it happens exactly once.
#include <iostream>
#include <mutex>
#include <thread>

static std::mutex cout_mutex;

static int get_id() {
    static int value = []() {
        std::lock_guard<std::mutex> lock(cout_mutex);
        std::cout << "Initializing static value\n";
        return 42;
    }();
    return value;
}

static void worker(const char* name) {
    int id = get_id();
    std::lock_guard<std::mutex> lock(cout_mutex);
    std::cout << name << " got id=" << id << "\n";
}

int main() {
    std::thread t1(worker, "T1");
    std::thread t2(worker, "T2");

    t1.join();
    t2.join();

    // Common mistake: manual singleton init without synchronization.
    // Best practice: rely on thread-safe static initialization.

    return 0;
}

// g++ -std=c++17 -O2 -Wall -Wextra -pedantic static_variable_thread_safety_demo.cpp -o demo
