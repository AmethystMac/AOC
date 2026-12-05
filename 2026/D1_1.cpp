#include <iostream>

#include "CommonUtils.h"
#include "IntOperations.h"
#include "InputOutputStream.h"

#define ll long long int
#define endl "\n"

CommonUtils utils;
IntOperations intOp;
InputOutputStream ioStream;

std::vector<int> findTopThreeIds(std::vector<std::string> lines) {
    
    std::vector<int> intLines;
    for (auto& line : lines) {
        if (intOp.isInteger(line)) {
            intLines.push_back(std::stoi(line));
        }
    }
    std::vector<std::pair<int, int>> frequency = utils.recurringItemsFrequency(intLines, CommonUtils::HeapType::MAX);
    int first = frequency.back().second; frequency.pop_back();
    int second = frequency.back().second; frequency.pop_back();
    int third = frequency.back().second;

    return {first, second, third};
}

int main() {

    ioStream.readFile(ioStream.getCurrentDirectory() + "/../input.txt");

    std::vector<int> threeIds;
    threeIds = findTopThreeIds(ioStream.getAllLines());
    
    std::cout << threeIds[0] * threeIds[1] * threeIds[2] << endl;
}
