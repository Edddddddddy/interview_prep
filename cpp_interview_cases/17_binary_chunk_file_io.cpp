#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main() {
    const char* path = "cpp_interview_chunk_demo.bin";
    {
        std::ofstream out(path, std::ios::binary);
        out << "abcdefghijklmnopqrstuvwxyz";
    }

    std::ifstream in(path, std::ios::binary);
    std::vector<char> buffer(8);
    int chunk_id = 0;

    while (in) {
        in.read(buffer.data(), static_cast<std::streamsize>(buffer.size()));
        std::streamsize n = in.gcount();
        if (n <= 0) break;

        std::string chunk(buffer.data(), static_cast<std::size_t>(n));
        std::cout << "chunk " << chunk_id++ << ": " << chunk << '\n';
    }

    std::remove(path);
}
