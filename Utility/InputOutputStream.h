#pragma once

#include <iostream>
#include <vector>
#include <deque>
#include <fstream>
#include <filesystem>

class InputOutputStream {
private:
    std::deque<std::string> lines;

public:
    void readFile(std::string path);
    std::string getCurrentDirectory();
    std::string getLine();
    std::vector<std::string> getAllLines();
};
