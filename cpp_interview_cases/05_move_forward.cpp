#include <iostream>
#include <string>
#include <utility>

struct Packet {
    Packet(std::string body) : body(std::move(body)) {}

    Packet(const Packet& other) : body(other.body) {
        std::cout << "copy ctor\n";
    }

    Packet(Packet&& other) noexcept : body(std::move(other.body)) {
        std::cout << "move ctor\n";
    }

    std::string body;
};

void consume(const Packet&) {
    std::cout << "consume lvalue\n";
}

void consume(Packet&&) {
    std::cout << "consume rvalue\n";
}

template <class T>
void wrapper(T&& value) {
    consume(std::forward<T>(value)); // preserves original value category
}

int main() {
    Packet a("login");
    Packet b = a;            // copy
    Packet c = std::move(a); // move; a remains valid but unspecified

    wrapper(b);
    wrapper(Packet("push"));
    std::cout << "b.body=" << b.body << ", c.body=" << c.body << '\n';
}

