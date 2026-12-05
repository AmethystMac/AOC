#include <iostream>
#include <set>

#include "CommonUtils.h"
#include "IntOperations.h"
#include "StringOperations.h"
#include "InputOutputStream.h"

#define ll long long int
#define endl "\n"

CommonUtils utils;
IntOperations intOp;
StringOperations stringOp;
InputOutputStream ioStream;

using P = std::pair<int, int>;
std::set<std::vector<P>> seenSquares;

std::vector<P> sortPoints(P& p1, P& p2, P& p3, P& p4) {
    
    std::set<P> sortedPoints = {p1, p2, p3, p4};
    return std::vector<P>(sortedPoints.begin(), sortedPoints.end());
}

bool isSquareAdded(P& p1, P& p2, P& p3, P& p4) {

    if (seenSquares.count(sortPoints(p1, p2, p3, p4))) return true;
    return false;
}

bool doesSquareExist(std::vector<std::string>& lines, P& p1, P p2) {

    int xDistance = p1.first - p2.first;
    int yDistance = p1.second - p2.second;
    int n = lines.size(), m = lines[0].size();

    P p3 = {p1.first + yDistance, p1.second - xDistance};
    P p4 = {p2.first + yDistance, p2.second - xDistance};

    if (p3.first < 0 || p3.second < 0 || p4.first < 0 || p4.second < 0 ||
        p3.first >= n || p3.second >= m || p4.first >= n || p4.second >= m) return false;
    
    if (lines[p3.first][p3.second] == '#' && lines[p4.first][p4.second] == '#' &&
        !isSquareAdded(p1, p2, p3, p4)) {

        seenSquares.insert(sortPoints(p1, p2, p3, p4));
        return true;
    }

    return false;
}

ll totalSquares(std::vector<std::string> lines) {

    ll squares = 0;
    int n = lines.size();
    int m = lines[0].size();

    std::vector<P> prevSquares;
    for (int i = 0; i < n; i++) {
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

    ll ans;
    std::string line;
    ans = totalSquares(ioStream.getAllLines());

    std::cout << ans << endl;
}
