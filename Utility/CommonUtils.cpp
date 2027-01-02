#include "CommonUtils.h"

std::vector<std::pair<int, int>> CommonUtils::recurringItemsFrequency(std::vector<int> list, HeapType type) {

    std::unordered_map<int, int> frequencyMap;

    auto cmp = [type](const std::pair<int, int>& a, const std::pair<int, int>& b) {
        return type == HeapType::MIN ? a < b : a > b;
    };

    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, decltype(cmp)> heap(cmp);

    for (auto item : list) frequencyMap[item]++;
    for (auto& [key, freq] : frequencyMap) {
        heap.push({freq, key});
    }

    std::vector<std::pair<int, int>> frequencyVector;

    while (!heap.empty()) {
        frequencyVector.push_back(heap.top());
        heap.pop();
    }

    return frequencyVector;
}

std::string CommonUtils::concatenateAllStrings(std::vector<std::string> lines) {

    std::string finalString = "";
    for (std::string line : lines) {
        finalString += line;
    }

    return finalString;
}
