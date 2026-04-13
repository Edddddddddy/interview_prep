#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>

constexpr int kLoops = 5'000'000;

struct PackedCounters {
    std::atomic<long long> a{0};
    std::atomic<long long> b{0};
};

struct PaddedCounter {
    alignas(64) std::atomic<long long> value{0};
};

struct PaddedCounters {
    PaddedCounter a;
    PaddedCounter b;
};

long long run(PackedCounters& counters) {
    auto start = std::chrono::steady_clock::now();
    std::thread t1([&] {
        for (int i = 0; i < kLoops; ++i) {
            ++counters.a;
        }
    });
    std::thread t2([&] {
        for (int i = 0; i < kLoops; ++i) {
            ++counters.b;
        }
    });
    t1.join();
    t2.join();
    auto end = std::chrono::steady_clock::now();
    return std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
}

long long run(PaddedCounters& counters) {
    auto start = std::chrono::steady_clock::now();
    std::thread t1([&] {
        for (int i = 0; i < kLoops; ++i) {
            ++counters.a.value;
        }
    });
    std::thread t2([&] {
        for (int i = 0; i < kLoops; ++i) {
            ++counters.b.value;
        }
    });
    t1.join();
    t2.join();
    auto end = std::chrono::steady_clock::now();
    return std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
}

int main() {
    PackedCounters packed;
    PaddedCounters padded;

    auto packed_ms = run(packed);
    auto padded_ms = run(padded);

    std::cout << "packed counters cost " << packed_ms << " ms\n";
    std::cout << "padded counters cost " << padded_ms << " ms\n";
    std::cout << "timing varies, but padding often reduces false sharing\n";
}

