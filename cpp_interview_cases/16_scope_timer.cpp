#include <chrono>
#include <iostream>
#include <string>
#include <thread>

class ScopeTimer {
public:
    explicit ScopeTimer(std::string name)
        : name_(std::move(name)), start_(std::chrono::steady_clock::now()) {}

    ~ScopeTimer() {
        auto end = std::chrono::steady_clock::now();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start_);
        std::cout << name_ << " cost " << ms.count() << " ms\n";
    }

private:
    std::string name_;
    std::chrono::steady_clock::time_point start_;
};

int main() {
    {
        ScopeTimer timer("chunk process");
        std::this_thread::sleep_for(std::chrono::milliseconds(30));
    }
    std::cout << "steady_clock is good for measuring intervals\n";
}

