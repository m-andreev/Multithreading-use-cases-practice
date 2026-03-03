// Pattern: Oversubscription demo (more threads than CPU cores).
// Nature: Synchronous; threads are created and then joined before timing is reported.
// Synchronization: The main thread waits with join() to ensure all worker threads finish.
#include <chrono>
#include <cstdint>
#include <iostream>
#include <thread>
#include <vector>

static void busy_work(std::uint64_t iterations) {
    volatile std::uint64_t x = 0; // volatile prevents optimization; it is not a synchronization tool
    for (std::uint64_t i = 0; i < iterations; ++i) {
        x += i;
    }
}

static long long run_with_threads(unsigned threads) {
    // Time Complexity: O(threads * work)
    // Space Complexity: O(threads)
    const std::uint64_t work = 20'000'000;
    std::vector<std::thread> ts;
    ts.reserve(threads);

    auto start = std::chrono::steady_clock::now();
    for (unsigned i = 0; i < threads; ++i) {
        ts.emplace_back(busy_work, work);
    }
    for (auto& t : ts) {
        t.join();
    }
    auto end = std::chrono::steady_clock::now();

    return std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
}

int main() {
    unsigned hc = std::thread::hardware_concurrency();
    if (hc == 0) hc = 4;

    long long t1 = run_with_threads(hc);
    long long t2 = run_with_threads(hc * 2);

    std::cout << "Threads=" << hc << " time=" << t1 << "ms\n";
    std::cout << "Threads=" << (hc * 2) << " time=" << t2 << "ms\n";

    // Common mistake: creating far more threads than cores for CPU-bound work.
    // Best practice: use a thread pool sized close to hardware concurrency.

    return 0;
}

// g++ -std=c++17 -O2 -Wall -Wextra -pedantic oversubscription_demo.cpp -o demo
