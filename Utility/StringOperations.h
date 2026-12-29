#pragma once

#include <iostream>
#include <vector>

#define ll long long int

class StringOperations {
public:
    StringOperations();
    std::pair<std::string, std::string> splitMid(std::string source);
    std::vector<std::string> splitByDelimiter(std::string source, std::string_view delimiter);
    std::vector<int> findSubstringIndices(std::string_view source, std::string_view substring);
    bool contains(std::string_view source, std::string_view substring);
    bool startsWith(std::string_view source, std::string_view substring);
};