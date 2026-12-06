#include <iostream>

#include "InputOutputStream.h"

#define ll long long int
#define endl "\n"

InputOutputStream ioStream;

bool doesPatternMatch(std::string line, int patternLength) {

    int n = line.size();
    std::vector<char> pattern(patternLength, '?');
    for (int i = 0, j = 0; i < n; i++, j++) {
        j = j % patternLength;
        if (line[i] != pattern[j] && line[i] != '?' && pattern[j] != '?') return false;
        if (line[i] != '?') pattern[j] = line[i];
    }

    return true;
}

ll findMinimumPatternLength(std::string line) {

    int patternLength = 1, n = line.size();
    while (patternLength <= n) {
        if (doesPatternMatch(line, patternLength)) return patternLength;
        patternLength++;
    }

    return 0;
}

int main() {

    ioStream.readFile(ioStream.getCurrentDirectory() + "/../input.txt");

    ll ans = 0;
    std::string line;
    while ((line = ioStream.getLine()) != "") {
        ans += findMinimumPatternLength(line);
    }

    std::cout << ans << endl;
}
