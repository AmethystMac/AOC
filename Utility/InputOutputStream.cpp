#include "InputOutputStream.h"

void InputOutputStream::readFile(std::string path) {

    std::ifstream in(path);
    std::string line;

    while (std::getline(in, line)) {
        lines.push_back(line);
    }
}

std::string InputOutputStream::getCurrentDirectory() {
    
    std::filesystem::path currentDir = std::filesystem::current_path();
    return currentDir.string();
}

std::string InputOutputStream::getLine() {
    
    if (lines.empty()) return "";

    std::string line = lines.front();
    lines.pop_front();

    return line;
}

std::vector<std::string> InputOutputStream::getAllLines() {
    
    std::vector<std::string> newLines;
    while (!lines.empty()) {
        newLines.push_back(lines.front());
        lines.pop_front();
    }

    return newLines;
}
