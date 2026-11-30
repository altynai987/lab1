#include "Utils.h"
#include <cctype>

std::string getString() {
    std::string s;
    while (true) {
        INPUT_LINE_IN(std::cin, s);
        if (s.empty() || s.find_first_not_of(" \t\r\n") == std::string::npos) {
            std::cerr << "Ошибка: строка не может быть пустой. Повторите: ";
        }
        else {
            return s;
        }
    }
}

std::string toLower(const std::string& str) {
    std::string result = str;
    for (size_t i = 0; i < result.length(); ++i) {
        result[i] = (char)(std::tolower(result[i]));
    }
    return result;
}