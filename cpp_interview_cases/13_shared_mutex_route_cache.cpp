#include <iostream>
#include <mutex>
#include <shared_mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

class RouteCache {
public:
    void set(int user_id, std::string comet) {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        routes_[user_id] = std::move(comet);
    }

    std::string get(int user_id) const {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        auto it = routes_.find(user_id);
        return it == routes_.end() ? "" : it->second;
    }

private:
    mutable std::shared_mutex mutex_;
    std::unordered_map<int, std::string> routes_;
};

int main() {
    RouteCache cache;
    cache.set(1001, "comet-1");
    std::mutex cout_mutex;

    std::vector<std::thread> readers;
    for (int i = 0; i < 3; ++i) {
        readers.emplace_back([&, i] {
            auto route = cache.get(1001);
            std::lock_guard<std::mutex> lock(cout_mutex);
            std::cout << "reader " << i << " route=" << route << '\n';
        });
    }

    for (auto& t : readers) {
        t.join();
    }

    cache.set(1001, "comet-2");
    std::cout << "after update route=" << cache.get(1001) << '\n';
}
