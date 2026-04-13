#include <sys/epoll.h>
#include <sys/timerfd.h>
#include <unistd.h>

#include <cstdint>
#include <iostream>

int main() {
    int timer_fd = timerfd_create(CLOCK_MONOTONIC, 0);
    if (timer_fd == -1) {
        perror("timerfd_create");
        return 1;
    }

    itimerspec spec{};
    spec.it_value.tv_sec = 0;
    spec.it_value.tv_nsec = 100 * 1000 * 1000;
    spec.it_interval = spec.it_value;
    timerfd_settime(timer_fd, 0, &spec, nullptr);

    int epoll_fd = epoll_create1(0);
    if (epoll_fd == -1) {
        perror("epoll_create1");
        return 1;
    }

    epoll_event ev{};
    ev.events = EPOLLIN;
    ev.data.fd = timer_fd;
    epoll_ctl(epoll_fd, EPOLL_CTL_ADD, timer_fd, &ev);

    for (int i = 0; i < 3; ++i) {
        epoll_event out{};
        int n = epoll_wait(epoll_fd, &out, 1, 1000);
        if (n <= 0) {
            std::cout << "epoll_wait timeout or error\n";
            break;
        }

        std::uint64_t expirations = 0;
        read(timer_fd, &expirations, sizeof(expirations));
        std::cout << "timer event, expirations=" << expirations << '\n';
    }

    close(epoll_fd);
    close(timer_fd);
}

