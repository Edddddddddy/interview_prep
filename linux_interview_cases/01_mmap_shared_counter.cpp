#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>

#include <cstdlib>
#include <iostream>

struct SharedData {
    int value;
};

int main() {
    void* mem = mmap(nullptr, sizeof(SharedData), PROT_READ | PROT_WRITE,
                     MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    if (mem == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

    auto* shared = static_cast<SharedData*>(mem);
    shared->value = 10;

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        shared->value += 32;
        std::cout << "child sees value=" << shared->value << std::endl;
        munmap(shared, sizeof(SharedData));
        return 0;
    }

    waitpid(pid, nullptr, 0);
    std::cout << "parent sees value=" << shared->value << std::endl;
    munmap(shared, sizeof(SharedData));
}

