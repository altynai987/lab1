#pragma once
#include <iostream>
#include <string>
#include <limits>

#define INPUT_LINE_IN(in, str) std::getline(in, str); \
                               in.clear(); \
                               std::cerr << std::endl;

class redirect_output_wrapper {
    std::ostream& stream;
    std::streambuf* const old_buf;
public:
    redirect_output_wrapper(std::ostream& src)
        : old_buf(src.rdbuf()), stream(src) {
    }

    ~redirect_output_wrapper() {
        stream.rdbuf(old_buf);
    }

    void redirect(std::ostream& dest) {
        stream.rdbuf(dest.rdbuf());
    }
};

template <typename T>
T GetCorrectNumber(T min, T max) {
    T x;
    while ((std::cin >> x).fail() || x < min || x > max) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "ќшибка! ¬ведите число от " << min << " до " << max << ": ";
    }
    std::cin.ignore(10000, '\n');
    return x;
}

std::string getString();
std::string toLower(const std::string& str);