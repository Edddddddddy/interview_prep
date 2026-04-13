#include <cstdint>
#include <cstring>
#include <iostream>
#include <string>

struct Animal {
    virtual ~Animal() = default;
};

struct Dog : Animal {
    void bark() const {
        std::cout << "wang\n";
    }
};

void legacy_api(char* s) {
    s[0] = 'H';
}

int main() {
    double score = 98.6;
    int rounded_down = static_cast<int>(score);
    std::cout << "static_cast double->int: " << rounded_down << '\n';

    Animal* animal = new Dog();
    if (auto* dog = dynamic_cast<Dog*>(animal)) {
        dog->bark();
    }
    delete animal;

    std::string text = "hello";
    legacy_api(const_cast<char*>(text.c_str())); // OK: text itself is non-const
    std::cout << "after const_cast adapter: " << text << '\n';

    unsigned char bytes[4] = {0x78, 0x56, 0x34, 0x12};
    unsigned int value = 0;
    std::memcpy(&value, bytes, sizeof(value)); // safer than dereferencing cast pointer
    std::cout << "bytes parsed by memcpy: 0x" << std::hex << value << std::dec << '\n';

    auto address = reinterpret_cast<std::uintptr_t>(&value);
    std::cout << "reinterpret_cast pointer to integer address: " << address << '\n';
}
