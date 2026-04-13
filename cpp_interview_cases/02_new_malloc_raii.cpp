#include <cstdlib>
#include <iostream>
#include <memory>
#include <new>

struct Widget {
    explicit Widget(int id) : id(id) {
        std::cout << "Widget ctor id=" << id << '\n';
    }
    ~Widget() {
        std::cout << "Widget dtor id=" << id << '\n';
    }
    int id;
};

int main() {
    std::cout << "malloc only allocates raw bytes:\n";
    void* raw = std::malloc(sizeof(Widget));
    if (!raw) return 1;
    std::cout << "raw memory address=" << raw << '\n';
    std::free(raw); // no ctor/dtor happens

    std::cout << "\nnew constructs object, delete destructs it:\n";
    Widget* p = new Widget(1);
    delete p;

    std::cout << "\nplacement new constructs object in existing memory:\n";
    void* buffer = std::malloc(sizeof(Widget));
    Widget* in_place = new (buffer) Widget(2);
    in_place->~Widget();
    std::free(buffer);

    std::cout << "\nRAII avoids manual delete:\n";
    auto owned = std::make_unique<Widget>(3);
    std::cout << "leaving main will release unique_ptr automatically\n";
}

