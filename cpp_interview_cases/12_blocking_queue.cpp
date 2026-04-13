#include <condition_variable>
#include <iostream>
#include <mutex>
#include <queue>
#include <string>
#include <thread>

class BlockingQueue {
public:
    void push(std::string value) {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            queue_.push(std::move(value));
        }
        cv_.notify_one();
    }

    std::string pop() {
        std::unique_lock<std::mutex> lock(mutex_);
        cv_.wait(lock, [&] { return !queue_.empty(); });
        std::string value = std::move(queue_.front());
        queue_.pop();
        return value;
    }

private:
    std::mutex mutex_;
    std::condition_variable cv_;
    std::queue<std::string> queue_;
};

int main() {
    BlockingQueue q;

    std::thread consumer([&] {
        for (int i = 0; i < 3; ++i) {
            std::cout << "consume " << q.pop() << '\n';
        }
    });

    q.push("login");
    q.push("send_msg");
    q.push("logout");

    consumer.join();
}

