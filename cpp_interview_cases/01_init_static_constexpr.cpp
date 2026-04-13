#include <iostream>
#include <string>

struct Member {
    explicit Member(std::string name) : name(std::move(name)) {
        std::cout << "construct member: " << this->name << '\n';
    }
    std::string name;
};

struct Config {
    static int live_objects;
    static constexpr int kTimeoutMs = 3000; // compile-time constant

    Member first;
    Member second;
    const int retry_count;

    Config()
        : first("first"), second("second"), retry_count(3) {
        ++live_objects;
        std::cout << "Config body, retry_count=" << retry_count << '\n';
    }
};

int Config::live_objects = 0;

void local_static_counter() {
    static int calls = 0; // initialized once, lifetime is whole program
    std::cout << "local static calls=" << ++calls << '\n';
}

int main() {
    const int runtime_const = Config::kTimeoutMs + 1;
    constexpr int compile_time_value = Config::kTimeoutMs / 1000;

    Config cfg;
    local_static_counter();
    local_static_counter();

    std::cout << "live_objects=" << Config::live_objects << '\n';
    std::cout << "runtime_const=" << runtime_const
              << ", compile_time_value=" << compile_time_value << '\n';
    (void)cfg;
}

