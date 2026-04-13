#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct User {
    std::string name;
    int score;
};

int main() {
    std::vector<User> users = {
        {"alice", 90},
        {"bob", 90},
        {"cindy", 95},
        {"david", 80},
    };

    std::sort(users.begin(), users.end(), [](const User& a, const User& b) {
        if (a.score != b.score) {
            return a.score > b.score; // higher score first
        }
        return a.name < b.name; // tie breaker; equal elements return false
    });

    for (const auto& user : users) {
        std::cout << user.name << ' ' << user.score << '\n';
    }
}

