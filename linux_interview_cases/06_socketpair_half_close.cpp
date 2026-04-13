#include <sys/socket.h>
#include <unistd.h>

#include <cstring>
#include <iostream>

int main() {
    int sv[2];
    if (socketpair(AF_UNIX, SOCK_STREAM, 0, sv) == -1) {
        perror("socketpair");
        return 1;
    }

    const char* msg = "hello";
    write(sv[0], msg, std::strlen(msg));
    shutdown(sv[0], SHUT_WR);

    char buf[16] = {};
    ssize_t n = read(sv[1], buf, sizeof(buf) - 1);
    std::cout << "peer read bytes=" << n << ", data=" << buf << '\n';

    n = read(sv[1], buf, sizeof(buf) - 1);
    std::cout << "next read returns " << n << " (0 means EOF)\n";

    close(sv[0]);
    close(sv[1]);
}

