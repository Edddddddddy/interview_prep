#include <sys/wait.h>
#include <unistd.h>

#include <cstring>
#include <iostream>

int main() {
    int fds[2];
    if (pipe(fds) == -1) {
        perror("pipe");
        return 1;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        close(fds[1]);
        char buffer[64] = {};
        ssize_t n = read(fds[0], buffer, sizeof(buffer) - 1);
        if (n > 0) {
            std::cout << "child read: " << buffer << std::endl;
        }
        close(fds[0]);
        return 0;
    }

    close(fds[0]);
    const char* msg = "hello from parent";
    write(fds[1], msg, std::strlen(msg));
    close(fds[1]);
    waitpid(pid, nullptr, 0);
}

