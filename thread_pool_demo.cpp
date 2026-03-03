// Pattern: Thread pool with task queue and worker threads.
// Nature: Asynchronous; tasks are enqueued and executed by workers in the background.
// Synchronization: A mutex protects the queue and a condition_variable wakes workers; futures synchronize task completion.
#include <condition_variable>
#include <functional>
#include <future>
#include <iostream>
#include <mutex>
#include <queue>
#include <thread>
#include <utility>
#include <vector>

class ThreadPool {
private:
    std::vector<std::thread> workers_;
    std::queue<std::function<void()>> tasks_;
    std::mutex m_;
    std::condition_variable cv_;
    bool stop_{false};

public:
    explicit ThreadPool(std::size_t count) {
        for (std::size_t i = 0; i < count; ++i) {
            workers_.emplace_back([this]() {
                for (;;) {
                    std::function<void()> task;
                    {
                        std::unique_lock<std::mutex> lock(m_);
                        cv_.wait(lock, [this]() { return stop_ || !tasks_.empty(); });
                        if (stop_ && tasks_.empty()) {
                            return;
                        }
                        task = std::move(tasks_.front());
                        tasks_.pop();
                    }
                    task();
                }
            });
        }
    }

    ~ThreadPool() {
        {
            std::lock_guard<std::mutex> lock(m_);
            stop_ = true;
        }
        cv_.notify_all();
        for (auto& t : workers_) {
            t.join();
        }
    }

    template <class F>
    auto enqueue(F&& f) -> std::future<decltype(f())> {
        using R = decltype(f());
        auto task = std::make_shared<std::packaged_task<R()>>(std::forward<F>(f));
        std::future<R> res = task->get_future();
        {
            std::lock_guard<std::mutex> lock(m_);
            tasks_.emplace([task]() { (*task)(); });
        }
        cv_.notify_one();
        return res;
    }
};

int main() {
    // Time Complexity: O(1) enqueue, O(1) dequeue
    // Space Complexity: O(n) for queued tasks
    ThreadPool pool(2);

    auto f1 = pool.enqueue([]() { return 1 + 1; });
    auto f2 = pool.enqueue([]() { return 2 + 3; });

    std::cout << "Result1=" << f1.get() << "\n";
    std::cout << "Result2=" << f2.get() << "\n";

    // Common mistake: destroying the pool while tasks are still pending.
    // Best practice: keep futures and wait for task completion before shutdown.

    return 0;
}

// g++ -std=c++17 -O2 -Wall -Wextra -pedantic thread_pool_demo.cpp -o demo
