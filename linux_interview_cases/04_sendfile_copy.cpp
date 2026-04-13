#include <fcntl.h>
#include <sys/sendfile.h>
#include <sys/stat.h>
#include <unistd.h>

#include <fstream>
#include <iostream>
#include <string>

int main() {
    const char* src = "sendfile_src.txt";
    const char* dst = "sendfile_dst.txt";

    {
        std::ofstream out(src);
        out << "sendfile copies bytes in kernel path\n";
    }

    int in_fd = open(src, O_RDONLY);
    int out_fd = open(dst, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (in_fd == -1 || out_fd == -1) {
        perror("open");
        return 1;
    }

    struct stat st {};
    fstat(in_fd, &st);
    off_t offset = 0;
    ssize_t copied = sendfile(out_fd, in_fd, &offset, static_cast<size_t>(st.st_size));
    std::cout << "copied bytes=" << copied << '\n';

    close(in_fd);
    close(out_fd);

    std::ifstream in(dst);
    std::string line;
    std::getline(in, line);
    std::cout << "dst content: " << line << '\n';

    unlink(src);
    unlink(dst);
}

