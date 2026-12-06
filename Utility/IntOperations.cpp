#include "IntOperations.h"

bool IntOperations::isInteger(char source) {
    return source - '0' >= 0 && source - '0' <= 9;
}

bool IntOperations::isInteger(std::string source) {
    return !source.empty() && source.find_first_not_of("0123456789") == std::string::npos;
}