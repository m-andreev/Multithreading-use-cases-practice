// Pattern: Promise/future for one-time result transfer between threads.
// Nature: Asynchronous; a worker produces the value while the consumer waits on the future.
// Synchronization: future::get() blocks until the promise sets the value.
#include <future>
#include <iostream>
#include <thread>
#include <utility>

static void compute(std::promise<int> result) {
    // Time Complexity: O(1)
    // Space Complexity: O(1)
    int value = 21 * 2;
    result.set_value(value);
}

int main() {
    std::promise<int> p;
    std::future<int> f = p.get_future();

    std::thread worker(compute, std::move(p));

    // get() blocks until the value is ready.
    int value = f.get();
    std::cout << "Result=" << value << "\n";

    worker.join();

    // Common mistake: calling set_value() on a moved-from promise.
    // Best practice: move the promise into the worker thread.

    return 0;
}

// g++ -std=c++17 -O2 -Wall -Wextra -pedantic promise_future_demo.cpp -o demo
