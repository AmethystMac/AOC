#include <iostream>
#include <algorithm>
#include <stack>
#include <set>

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

struct PathPoint {
    int x;
    int y;
    int distanceFromStart;
};

std::vector<std::vector<std::pair<int, int>>> findRobots(std::vector<std::string>& labyrinth) {

    std::vector<std::vector<std::pair<int, int>>> robotLocations;
    for (int i = 0; i < labyrinth.size(); i++) {
        std::vector<int> robotLocationsInLine = stringOp.findSubstringIndices(labyrinth[i], "@");
        if (!robotLocationsInLine.empty()) {
            std::vector<std::pair<int, int>> formattedRobotLocationsInLine;
            for (const auto& robotLocation : robotLocationsInLine) {
                formattedRobotLocationsInLine.push_back({i, robotLocation});
            }
            robotLocations.push_back(formattedRobotLocationsInLine);
        }
    }

    return robotLocations;
}

void insertNextPaths(std::vector<std::string> &labyrinth, std::set<std::pair<int, int>> &visited, std::stack<PathPoint>& points, PathPoint &currentPoint) {

    auto [x, y, distanceFromStart] = currentPoint;
    int n = labyrinth.size(), m = labyrinth[x].size();
    if (x > 0 && labyrinth[x - 1][y] != '#' && visited.count({x - 1, y}) == 0) {
        points.push({x - 1, y, distanceFromStart + 1});
        visited.insert({x - 1, y});
    }
    if (y > 0 && labyrinth[x][y - 1] != '#' && visited.count({x, y - 1}) == 0) {
        points.push({x, y - 1, distanceFromStart + 1});
        visited.insert({x, y - 1});
    }
    if (x < n && labyrinth[x + 1][y] != '#' && visited.count({x + 1, y}) == 0) {
        points.push({x + 1, y, distanceFromStart + 1});
        visited.insert({x + 1, y});
    }
    if (y < m && labyrinth[x][y + 1] != '#' && visited.count({x, y + 1}) == 0) {
        points.push({x, y + 1, distanceFromStart + 1});
        visited.insert({x, y + 1});
    }
}

int dfsToShelter(std::vector<std::string> &labyrinth, std::pair<int, int> &location) {

    std::stack<PathPoint> points;
    std::set<std::pair<int, int>> visited;

    points.push({location.first, location.second, 0});
    visited.insert(location);
    int shortestPath = INT32_MAX;
    while (!points.empty()) {

        PathPoint currentPoint = points.top();
        points.pop();
        if (labyrinth[currentPoint.x][currentPoint.y] == 'S') {
            shortestPath = std::min(shortestPath, currentPoint.distanceFromStart);
        }
        insertNextPaths(labyrinth, visited, points, currentPoint);
    }

    return shortestPath;
}

ll findLeastNoOfInstructions(std::vector<std::string> labyrinth) {

    auto robotLocationsForMaze = findRobots(labyrinth);
    ll totalPaths = 1;
    for (auto robotLocationsInsideMaze : robotLocationsForMaze) {
        int shortestPaths = 0;
        for (auto robotLocation : robotLocationsInsideMaze) {
            shortestPaths += dfsToShelter(labyrinth, robotLocation);
        }
        std::cout << shortestPaths << endl;
        totalPaths *= shortestPaths;
    }

    return totalPaths;
}

int main() {

    ioStream.readFile(ioStream.getCurrentDirectory() + "/../input.txt");
    std::cout << findLeastNoOfInstructions(ioStream.getAllLines()) << endl;
}
