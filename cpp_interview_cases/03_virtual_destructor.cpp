#include <iostream>
#include <memory>

struct Base {
    virtual ~Base() {
        std::cout << "~Base\n";
    }
    virtual void handle() const {
        std::cout << "Base::handle\n";
    }
};

struct Derived : Base {
    ~Derived() override {
        std::cout << "~Derived\n";
    }
    void handle() const override {
        std::cout << "Derived::handle\n";
    }
};

int main() {
    std::unique_ptr<Base> p = std::make_unique<Derived>();
    p->handle(); // runtime dispatch through vptr/vtable

    std::cout << "sizeof(Base)=" << sizeof(Base)
              << ", sizeof(Derived)=" << sizeof(Derived) << '\n';

    std::cout << "destruct order when deleting through Base*:\n";
}

