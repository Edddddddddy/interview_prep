#include <iostream>
#include <memory>
#include <string>

struct User {
    explicit User(std::string name) : name(std::move(name)) {
        std::cout << "User ctor " << this->name << '\n';
    }
    ~User() {
        std::cout << "User dtor " << name << '\n';
    }

    std::string name;
    std::shared_ptr<User> strong_friend;
    std::weak_ptr<User> weak_friend;
};

void cycle_leak_demo() {
    auto a = std::make_shared<User>("A");
    auto b = std::make_shared<User>("B");
    a->strong_friend = b;
    b->strong_friend = a;
    std::cout << "cycle use_count: A=" << a.use_count()
              << ", B=" << b.use_count() << '\n';
}

void weak_ptr_demo() {
    auto a = std::make_shared<User>("C");
    auto b = std::make_shared<User>("D");
    a->strong_friend = b;
    b->weak_friend = a;
    std::cout << "weak avoids ownership cycle\n";
}

int main() {
    std::cout << "shared_ptr cycle demo:\n";
    cycle_leak_demo(); // no destructors for A/B, because cycle keeps count > 0

    std::cout << "\nweak_ptr demo:\n";
    weak_ptr_demo();
}

