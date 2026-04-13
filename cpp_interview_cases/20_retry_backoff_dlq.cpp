#include <chrono>
#include <iostream>
#include <string>
#include <thread>

bool pushMessage(const std::string& msg, int attempt) {
    std::cout << "push " << msg << ", attempt " << attempt << '\n';
    return attempt >= 3; // simulate success on third try
}

int main() {
    std::string msg = "msg-1001";
    int delay_ms = 10;
    bool ok = false;

    for (int attempt = 1; attempt <= 3; ++attempt) {
        if (pushMessage(msg, attempt)) {
            ok = true;
            break;
        }

        std::cout << "backoff " << delay_ms << " ms\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(delay_ms));
        delay_ms *= 2;
    }

    if (!ok) {
        std::cout << "write to DLQ: " << msg << '\n';
    } else {
        std::cout << "push success\n";
    }
}

