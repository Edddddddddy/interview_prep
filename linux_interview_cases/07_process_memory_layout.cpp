#include <sys/mman.h>
#include <unistd.h>

#include <iostream>
#include <memory>

int global_init = 1;
int global_bss;

void textFunction() {}

int main() {
    static int static_local = 2;
    int stack_local = 3;
    auto heap_value = std::make_unique<int>(4);
    void* mapped = mmap(nullptr, 4096, PROT_READ | PROT_WRITE,
                        MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

    std::cout << "text function : " << reinterpret_cast<void*>(&textFunction) << '\n';
    std::cout << "global init   : " << &global_init << '\n';
    std::cout << "global bss    : " << &global_bss << '\n';
    std::cout << "static local  : " << &static_local << '\n';
    std::cout << "heap          : " << heap_value.get() << '\n';
    std::cout << "mmap          : " << mapped << '\n';
    std::cout << "stack         : " << &stack_local << '\n';

    if (mapped != MAP_FAILED) {
        munmap(mapped, 4096);
    }
}

