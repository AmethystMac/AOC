#include <iostream>
#include <algorithm>
#include <unordered_set>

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

enum class FancyMicrowave {
    PUSH,
    MULTIPLY,
    DIVIDE,
    REPLACE,
    OCTAL,
    BACKSPACE
};

std::string findOctalValue(std::string decimalValue) {

    int n = std::stoll(decimalValue);
    if (n == 0) return "0";
    std::string octal = "";
    
    while (n > 0) {
        octal += std::to_string(n % 8);
        n /= 8;
    }
    std::reverse(octal.begin(), octal.end());
    return octal;
}

std::pair<FancyMicrowave, std::string> interpretInput(std::string input) {

    if (intOp.isInteger(input[1]) && input[2] != '-') return {FancyMicrowave::PUSH, std::string (1, input[1])};
    if (intOp.isInteger(input[1])) return {FancyMicrowave::REPLACE, std::string (1, input[1]).append(std::string (1, input[4]))};
    if (input[1] == '*') return {FancyMicrowave::MULTIPLY, std::string (1, input[2])};
    if (input[1] == '/') return {FancyMicrowave::DIVIDE, std::string (1, input[2])};
    if (input[1] == 'o') return {FancyMicrowave::OCTAL, ""};
    if (input[1] == 'b') return {FancyMicrowave::BACKSPACE, ""};

    return {FancyMicrowave::PUSH, ""};
}

std::string inputOperation(std::string digits, FancyMicrowave& inputType, std::string& input) {

    if (inputType == FancyMicrowave::PUSH) digits.append(input);
    else if (inputType == FancyMicrowave::MULTIPLY) digits = std::to_string(std::stoll(digits) * std::stoll(input));
    else if (inputType == FancyMicrowave::DIVIDE) digits = std::to_string(std::stoll(digits) / std::stoll(input));
    else if (inputType == FancyMicrowave::REPLACE) std::replace(digits.begin(), digits.end(), input[0], input[1]);
    else if (inputType == FancyMicrowave::OCTAL) digits = findOctalValue(digits);
    else if (inputType == FancyMicrowave::BACKSPACE) digits.pop_back();

    if (digits.empty()) digits.append("0");
    return digits;
}

void recursiveCallUntilFourDigits(std::vector<std::pair<FancyMicrowave, std::string>>& inputs, ll inputIndex, std::string digits, std::unordered_set<ll>& seenDigits, ll& sum) {

    auto [inputType, input] = inputs[inputIndex];
    std::string operatedDigits = inputOperation(digits, inputType, input);

    ll convertedDigits = std::stoll(operatedDigits);
    if (seenDigits.count(convertedDigits) || operatedDigits.size() > 4) return;
    sum += convertedDigits;
    seenDigits.insert(convertedDigits);

    int n = inputs.size();
    for (int i = 0; i < n; i++) {
        recursiveCallUntilFourDigits(inputs, i, operatedDigits, seenDigits, sum);
    }
}

ll fancyMicrowave(std::string line) {

    std::vector<std::string> inputs = stringOp.splitByDelimiter(line, " ");
    std::vector<std::pair<FancyMicrowave, std::string>> convertedInputs;
    for (auto input : inputs) convertedInputs.push_back(interpretInput(input));

    std::unordered_set<ll> seenDigits;
    ll sum = 0;

    recursiveCallUntilFourDigits(convertedInputs, 0, "0", seenDigits, sum);

    return sum;
}

int main() {

    ioStream.readFile(ioStream.getCurrentDirectory() + "/../input.txt");
    std::cout << fancyMicrowave(utils.concatenateAllStrings(ioStream.getAllLines())) << endl;
}
