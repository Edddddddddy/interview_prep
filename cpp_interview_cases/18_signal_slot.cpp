#include <functional>
#include <iostream>
#include <string>
#include <vector>

class Signal {
public:
    void connect(std::function<void(const std::string&)> slot) {
        slots_.push_back(std::move(slot));
    }

    void emit(const std::string& value) const {
        for (const auto& slot : slots_) {
            slot(value);
        }
    }

private:
    std::vector<std::function<void(const std::string&)>> slots_;
};

int main() {
    Signal message_arrived;
    message_arrived.connect([](const std::string& msg) {
        std::cout << "render: " << msg << '\n';
    });
    message_arrived.connect([](const std::string& msg) {
        std::cout << "log: " << msg << '\n';
    });

    message_arrived.emit("new frame");
}

