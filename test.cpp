#include <iostream>
#include <future>

#include "CommonUtils.h"
#include "IntOperations.h"
#include "StringOperations.h"
#include "InputOutputStream.h"
#include "Logger.h"

#define ll long long int
#define endl "\n"

CommonUtils utils;
IntOperations intOp;
StringOperations stringOp;
InputOutputStream ioStream;
Logger logger;

ll findCurrentAccumulatorValue(std::string &instruction, ll accumulatorValue) {

    std::vector<std::string> instructionSplit = stringOp.splitByDelimiter(instruction, " ");
    ll firstOperand = instructionSplit[2] == "acc" ? accumulatorValue : std::stoll(instructionSplit[2]);
    ll secondOperand = instructionSplit[4] == "acc" ? accumulatorValue : std::stoll(instructionSplit[4]);
    int sign = instructionSplit[3] == "+" ? 1 : -1;

    if (instructionSplit.size() > 5) {
        ll comparingOperand = std::stoll(instructionSplit[8]);
        std::string comparator = instructionSplit[7];
        if (comparator == ">" && accumulatorValue <= comparingOperand) return accumulatorValue;
        if (comparator == "<" && accumulatorValue >= comparingOperand) return accumulatorValue;
    }

    return firstOperand + (sign * secondOperand);

}

ll findFinalAccumulatorValue(std::vector<std::string> &instructionList, int accumulatorValue) {

    for (std::string &instruction : instructionList) {
        accumulatorValue = findCurrentAccumulatorValue(instruction, accumulatorValue);
    }

    return accumulatorValue;
}

ll fetchAllLocationIds(std::vector<std::string> instructionList) {

    std::vector<std::future<ll>> asyncMethodCalls;
    for (int i = 0; i < INT32_MAX; i++) {
        asyncMethodCalls.push_back(std::async(std::launch::async, findFinalAccumulatorValue, std::ref(instructionList), i));
    }

    int totalLocationIds = 0;
    for (auto& methodCall : asyncMethodCalls) {
        if (methodCall.get() == 2026) totalLocationIds++;
    }

    return totalLocationIds;
}

int main() {

    ioStream.readFile(ioStream.getCurrentDirectory() + "/../input.txt");
    std::cout << fetchAllLocationIds(ioStream.getAllLines()) << endl;
}
