// Pattern: Thread-safe object pool with reuse of resources.
// Nature: Synchronous; acquire/release take a mutex to guard the pool state.
// Synchronization: A mutex protects the free list; a custom deleter returns objects to the pool.
#include <iostream>
#include <memory>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>

struct Resource {
    int id{};
    void use(const char* who) const { std::cout << who << " uses resource " << id << "\n"; }
};

class ObjectPool {
private:
    std::mutex m_;
    std::vector<std::unique_ptr<Resource>> storage_;
    std::queue<Resource*> free_;
    int next_id_{1};

    void release(Resource* r) {
        std::lock_guard<std::mutex> lock(m_);
        free_.push(r);
    }

public:
    explicit ObjectPool(int initial) {
        for (int i = 0; i < initial; ++i) {
            auto res = std::make_unique<Resource>();
            res->id = next_id_++;
            free_.push(res.get());
            storage_.push_back(std::move(res));
        }
    }

    std::shared_ptr<Resource> acquire() {
        std::lock_guard<std::mutex> lock(m_);
        if (free_.empty()) {
            auto res = std::make_unique<Resource>();
            res->id = next_id_++;
            Resource* raw = res.get();
            storage_.push_back(std::move(res));
            return std::shared_ptr<Resource>(raw, [this](Resource* r) { release(r); });
        }
        Resource* r = free_.front();
        free_.pop();
        return std::shared_ptr<Resource>(r, [this](Resource* rptr) { release(rptr); });
    }
};

int main() {
    // Time Complexity: O(1) for acquire/release (amortized)
    // Space Complexity: O(n) for the pool
    ObjectPool pool(2);

    std::thread t1([&]() {
        auto r = pool.acquire();
        r->use("T1");
    });

    std::thread t2([&]() {
        auto r = pool.acquire();
        r->use("T2");
    });

    t1.join();
    t2.join();

    // Common mistake: allowing pooled objects to outlive the pool itself.
    // Best practice: ensure the pool outlives all acquired objects.

    return 0;
}

// g++ -std=c++17 -O2 -Wall -Wextra -pedantic object_pool_demo.cpp -o demo
