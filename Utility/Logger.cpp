#include "Logger.h"

template <typename T>
std::string Logger::formatList(const T& list) {

    std::string output = "[";
    bool first = true;
    for (const auto& item : list) {
        if (!first) output += ", ";
        if constexpr (std::is_same_v<std::decay_t<decltype(item)>, std::string> ||
                      std::is_same_v<std::decay_t<decltype(item)>, char>) {
            output += item;
        } else {
            output += std::to_string(item);
        }
        first = false;
    }
    output += "]";

    return output;
}

void Logger::print(int value) {
    std::cout << value << std::endl;
}

void Logger::print(long long value) {
    std::cout << value << std::endl;
}

void Logger::print(double value) {
    std::cout << value << std::endl;
}

void Logger::print(char value) {
    std::cout << value << std::endl;
}

void Logger::print(bool value) {
    std::cout << (value ? "true" : "false") << std::endl;
}

void Logger::print(std::string value) {
    std::cout << value << std::endl;
}

void Logger::print(std::pair<int, int> value) {
    std::cout << "(" << value.first << ", " << value.second << ")" << std::endl;
}

void Logger::print(std::vector<int> list) {
    std::cout << formatList(list) << std::endl;
}

void Logger::print(std::vector<long long> list) {
    std::cout << formatList(list) << std::endl;
}

void Logger::print(std::vector<char> list) {
    std::cout << formatList(list) << std::endl;
}

void Logger::print(std::vector<std::string> list) {
    std::cout << formatList(list) << std::endl;
}

void Logger::print(std::vector<std::pair<int, int>> list) {

    std::cout << "[";
    for (size_t i = 0; i < list.size(); i++) {
        if (i > 0) std::cout << ", ";
        std::cout << "(" << list[i].first << ", " << list[i].second << ")";
    }
    std::cout << "]" << std::endl;
}

void Logger::print(std::vector<std::vector<int>> grid) {

    for (const auto& row : grid) {
        std::cout << formatList(row) << std::endl;
    }
}

void Logger::print(std::vector<std::vector<char>> grid) {

    for (const auto& row : grid) {
        std::cout << std::string(row.begin(), row.end()) << std::endl;
    }
}

void Logger::print(std::deque<std::string> list) {
    std::cout << formatList(list) << std::endl;
}

void Logger::print(std::unordered_map<int, int> map) {

    std::cout << "{";
    bool first = true;
    for (const auto& [key, value] : map) {
        if (!first) std::cout << ", ";
        std::cout << key << ": " << value;
        first = false;
    }
    std::cout << "}" << std::endl;
}

void Logger::printGrid(std::vector<std::string> grid) {

    for (const auto& row : grid) {
        std::cout << row << std::endl;
    }
}
