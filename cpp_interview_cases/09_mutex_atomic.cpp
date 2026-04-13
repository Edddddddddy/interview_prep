#include <atomic>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

int main() {
    constexpr int kThreads = 4;
    constexpr int kLoops = 10000;

    int protected_count = 0;
    std::mutex m;

    std::atomic<int> atomic_count{0};
    std::vector<std::thread> threads;

    for (int i = 0; i < kThreads; ++i) {
        threads.emplace_back([&] {
            for (int j = 0; j < kLoops; ++j) {
                {
                    std::lock_guard<std::mutex> lock(m);
                    ++protected_count;
                }
                ++atomic_count;
            }
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "mutex protected count=" << protected_count << '\n';
    std::cout << "atomic count=" << atomic_count << '\n';
}

