#pragma once

#include <iostream>
#include <string>
#include <type_traits>
#include <vector>
#include <deque>
#include <unordered_map>

class Logger {
private:
    template <typename T>
    std::string formatList(const T& list);

public:
    void print(int value);
    void print(long long value);
    void print(double value);
    void print(char value);
    void print(bool value);
    void print(std::string value);
    void print(std::pair<int, int> value);
    void print(std::vector<int> list);
    void print(std::vector<long long> list);
    void print(std::vector<char> list);
    void print(std::vector<std::string> list);
    void print(std::vector<std::pair<int, int>> list);
    void print(std::vector<std::vector<int>> grid);
    void print(std::vector<std::vector<char>> grid);
    void print(std::deque<std::string> list);
    void print(std::unordered_map<int, int> map);
    void printGrid(std::vector<std::string> grid);
};
