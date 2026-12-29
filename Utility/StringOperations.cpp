#include "StringOperations.h"

StringOperations::StringOperations() {}

std::pair<std::string, std::string> StringOperations::splitMid(std::string source) {

    ll mid = source.size() / 2;
    return {source.substr(0, mid), source.substr(mid)};
}

std::vector<std::string> StringOperations::splitByDelimiter(std::string source, std::string_view delimiter) {

    std::vector<std::string> items;
    size_t prev_delim_index = 0, next_delim_index = 0;
    while((next_delim_index = source.find(delimiter, prev_delim_index)) != std::string::npos) {
        std::string new_string = source.substr(prev_delim_index, next_delim_index - prev_delim_index);
        items.push_back(new_string);

        prev_delim_index = next_delim_index + delimiter.size();
    }
    std::string new_string = source.substr(prev_delim_index);
    items.push_back(new_string);

    return items;
}

std::vector<int> StringOperations::findSubstringIndices(std::string_view source, std::string_view substring) {

    std::vector<int> items;
    size_t search_index = 0;
    while((search_index = source.find(substring, search_index)) != std::string::npos) {

        items.push_back(search_index);
        search_index += substring.size();
    }

    return items;
}

bool StringOperations::contains(std::string_view source, std::string_view substring) {
    return source.find(substring) != std::string::npos;
}

bool StringOperations::startsWith(std::string_view source, std::string_view substring) {
    return source.compare(0, substring.size(), substring) == 0;
}
