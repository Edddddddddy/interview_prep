#include <errno.h>
#include <fcntl.h>
#include <sys/epoll.h>
#include <unistd.h>

#include <cstring>
#include <iostream>

int setNonBlocking(int fd) {
    int flags = fcntl(fd, F_GETFL, 0);
    return fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

int main() {
    int pipefd[2];
    if (pipe(pipefd) == -1) {
        perror("pipe");
        return 1;
    }
    setNonBlocking(pipefd[0]);

    int epoll_fd = epoll_create1(0);
    epoll_event ev{};
    ev.events = EPOLLIN | EPOLLET;
    ev.data.fd = pipefd[0];
    epoll_ctl(epoll_fd, EPOLL_CTL_ADD, pipefd[0], &ev);

    const char* msg = "abcdefghijklmnop";
    write(pipefd[1], msg, std::strlen(msg));

    epoll_event out{};
    int n = epoll_wait(epoll_fd, &out, 1, 1000);
    std::cout << "epoll events=" << n << '\n';

    char buf[6] = {};
    while (true) {
        ssize_t r = read(pipefd[0], buf, 5);
        if (r > 0) {
            buf[r] = '\0';
            std::cout << "read chunk: " << buf << '\n';
            continue;
        }
        if (r == -1 && errno == EAGAIN) {
            std::cout << "drained until EAGAIN\n";
            break;
        }
        break;
    }

    close(pipefd[0]);
    close(pipefd[1]);
    close(epoll_fd);
}

