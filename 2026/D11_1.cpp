#include <iostream>

#include "StringOperations.h"
#include "InputOutputStream.h"

#define ll long long int
#define endl "\n"

StringOperations stringOp;
InputOutputStream ioStream;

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

ll findFinalAccumulatorValue(std::vector<std::string> instructionList) {

    ll accumulatorValue = 2026;
    for (std::string &instruction : instructionList) {
        accumulatorValue = findCurrentAccumulatorValue(instruction, accumulatorValue);
    }

    return accumulatorValue;
}

int main() {

    ioStream.readFile(ioStream.getCurrentDirectory() + "/../input.txt");
    std::cout << findFinalAccumulatorValue(ioStream.getAllLines()) << endl;
}
