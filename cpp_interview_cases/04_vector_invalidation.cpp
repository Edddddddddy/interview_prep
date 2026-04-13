#include <iostream>
#include <string>
#include <vector>

struct Message {
    explicit Message(std::string text) : text(std::move(text)) {
        std::cout << "construct " << this->text << '\n';
    }
    std::string text;
};

int main() {
    std::vector<Message> messages;
    messages.reserve(2);

    messages.emplace_back("hello");
    Message* saved = &messages[0];
    std::cout << "capacity=" << messages.capacity()
              << ", saved=" << saved << '\n';

    messages.emplace_back("world");
    std::cout << "after no reallocation, &messages[0]=" << &messages[0] << '\n';

    messages.emplace_back("grow"); // capacity likely grows, old pointer invalid
    std::cout << "after growth, capacity=" << messages.capacity()
              << ", &messages[0]=" << &messages[0] << '\n';

    if (saved != &messages[0]) {
        std::cout << "saved pointer is invalid after reallocation\n";
    }

    std::cout << "safe access by index: " << messages[0].text << '\n';
}

