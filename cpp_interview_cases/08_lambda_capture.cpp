#include <functional>
#include <iostream>
#include <string>

std::function<void()> make_bad_callback() {
    std::string local = "dead soon";
    return [&] {
        // Do not call this callback after local is destroyed.
        std::cout << local << '\n';
    };
}

std::function<void()> make_good_callback() {
    std::string local = "copied value";
    return [local] {
        std::cout << local << '\n';
    };
}

int main() {
    int counter = 0;
    auto by_ref = [&] { ++counter; };
    auto by_value = [counter] { std::cout << "captured copy=" << counter << '\n'; };

    by_ref();
    std::cout << "counter after ref capture=" << counter << '\n';
    by_value();

    auto good = make_good_callback();
    good();

    auto bad = make_bad_callback();
    (void)bad; // calling it would use a dangling reference
    std::cout << "bad callback created but not called: reference would dangle\n";
}

