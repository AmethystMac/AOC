#include <iostream>

#include "InputOutputStream.h"

#define ll long long int
#define endl "\n"

InputOutputStream ioStream;

bool doesSquareExist(std::vector<std::string>& lines, std::pair<int, int>& p1, std::pair<int, int> p2) {

    int distance = p2.second - p1.second;
    if (p1.first - distance < 0) return false;

    std::pair<int, int> p3 = {p1.first - distance, p1.second}, p4 = {p2.first - distance, p2.second};
    if (lines[p3.first][p3.second] == '#' && lines[p4.first][p4.second] == '#') return true;

    return false;
}

ll totalSquares(std::vector<std::string> lines) {

    ll squares = 0;
    int n = lines.size();
    int m = lines[0].size();

    for (int i = 0; i < n; i++) {
        std::vector<std::pair<int, int>> prevSquares;
        for (int j = 0; j < m; j++) {
            if (lines[i][j] == '#') {
                if (!prevSquares.empty()){
                    for (auto& prevSquare : prevSquares)
                        squares += doesSquareExist(lines, prevSquare, {i, j});
                }
                prevSquares.push_back({i, j});
            }
        }
    }

    return squares;
}

int main() {

    ioStream.readFile(ioStream.getCurrentDirectory() + "/../input.txt");

    ll ans = totalSquares(ioStream.getAllLines());

    std::cout << ans << endl;
}
