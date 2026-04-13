#include <condition_variable>
#include <iostream>
#include <mutex>
#include <queue>
#include <string>
#include <thread>

class AsyncLogger {
public:
    AsyncLogger() : worker_([this] { run(); }) {}

    ~AsyncLogger() {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            stopping_ = true;
        }
        cv_.notify_one();
        worker_.join();
    }

    void log(std::string line) {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            queue_.push(std::move(line));
        }
        cv_.notify_one();
    }

private:
    void run() {
        std::unique_lock<std::mutex> lock(mutex_);
        while (!stopping_ || !queue_.empty()) {
            cv_.wait(lock, [&] { return stopping_ || !queue_.empty(); });
            while (!queue_.empty()) {
                std::string line = std::move(queue_.front());
                queue_.pop();
                lock.unlock();
                std::cout << "[log] " << line << '\n';
                lock.lock();
            }
        }
    }

    std::mutex mutex_;
    std::condition_variable cv_;
    std::queue<std::string> queue_;
    bool stopping_ = false;
    std::thread worker_;
};

int main() {
    AsyncLogger logger;
    logger.log("accept websocket");
    logger.log("route message");
    logger.log("write kafka");
}

