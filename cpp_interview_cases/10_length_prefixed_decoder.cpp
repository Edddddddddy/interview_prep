#include <cstdint>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

class LengthPrefixedDecoder {
public:
    void feed(const std::string& bytes) {
        buffer_ += bytes;
        parse();
    }

private:
    void parse() {
        while (buffer_.size() >= sizeof(std::uint32_t)) {
            std::uint32_t len = 0;
            std::memcpy(&len, buffer_.data(), sizeof(len));

            if (buffer_.size() < sizeof(len) + len) {
                return; // split packet: wait for more bytes
            }

            std::string body = buffer_.substr(sizeof(len), len);
            std::cout << "message: " << body << '\n';
            buffer_.erase(0, sizeof(len) + len);
        }
    }

    std::string buffer_;
};

std::string encode(const std::string& body) {
    std::uint32_t len = static_cast<std::uint32_t>(body.size());
    std::string out(sizeof(len), '\0');
    std::memcpy(out.data(), &len, sizeof(len));
    out += body;
    return out;
}

int main() {
    LengthPrefixedDecoder decoder;

    std::string sticky = encode("login") + encode("ping");
    decoder.feed(sticky); // sticky packets: two messages in one read

    std::string split = encode("hello");
    decoder.feed(split.substr(0, 3)); // split packet: partial header/body
    decoder.feed(split.substr(3));
}

