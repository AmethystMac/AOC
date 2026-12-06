#pragma once

#include <string>
#include <vector>
#include <queue>
#include <unordered_map>

class CommonUtils {
private:
public:

    enum class HeapType {
        MIN,
        MAX
    };
    
    std::vector<std::pair<int, int>> recurringItemsFrequency(std::vector<int> list, HeapType type);
    std::string concatenateAllStrings(std::vector<std::string> lines);
};
