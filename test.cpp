#include <iostream>
#include <algorithm>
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

enum class ExpansionType {
    Recursive,
    Mundane
};

struct PathPoint {
    int x;
    int y;
    int distanceFromStart;
};

auto interpretInput(std::vector<std::string> &roomSchematics) {

    std::unordered_map<char, std::pair<std::vector<std::string>, std::vector<std::string>>> roomMap;
    char currentRoom = ' ';
    for (std::string line : roomSchematics) {
        if (line.size() == 0) continue;

        if (stringOp.startsWith(line, "Room")) {
            currentRoom = line[6];
        } else if (line[0] == '#' || line[0] == '.') {
            roomMap[currentRoom].second.push_back(line);
        } else {
            roomMap[currentRoom].first.push_back(line);
        }
    }

    return roomMap;
}

std::vector<std::string> performExpansion(ExpansionType expansionType, std::vector<std::string>& rooms, const std::unordered_map<char, std::pair<std::vector<std::string>, std::vector<std::string>>>& roomMap) {

    std::vector<std::string> expandedRooms(rooms.size() * roomMap.at(rooms[0][0]).first.size());
    for (int i = 0; i < rooms.size(); i++) {
        for (int j = 0; j < rooms[0].size(); j++) {

            std::vector<std::string> roomExpansionReference;
            if (expansionType == ExpansionType::Recursive) roomExpansionReference = roomMap.at(rooms[i][j]).first;
            else if (expansionType == ExpansionType::Mundane) roomExpansionReference = roomMap.at(rooms[i][j]).second;

            int roomSize = roomExpansionReference.size();
            for (int k = 0; k < roomSize; k++) {
                if (expandedRooms.size() < ((i * roomSize) + k)) expandedRooms.push_back("");
                expandedRooms[(i * roomSize) + k].append(roomExpansionReference[k]);
            }
        }
    }

    return expandedRooms;
}

std::vector<int> getAllStartingPoints(std::vector<std::string>& grid) {

    std::vector<int> startingPoints;
    for (int i = 0; i < grid.size(); i++) {
        if (grid[i][0] == '.') startingPoints.push_back(i);
    }

    return startingPoints;
}

void insertNextPaths(std::vector<std::string>& grid, std::set<std::pair<int, int>> &visited, std::queue<PathPoint>& points, PathPoint &currentPoint) {

    auto& [x, y, distanceFromStart] = currentPoint;
    int n = grid.size(), m = grid[x].size();
    if (x > 0 && grid[x - 1][y] != '#' && visited.count({x - 1, y}) == 0) {
        points.push({x - 1, y, distanceFromStart + 1});
        visited.insert({x - 1, y});
    }
    if (y > 0 && grid[x][y - 1] != '#' && visited.count({x, y - 1}) == 0) {
        points.push({x, y - 1, distanceFromStart + 1});
        visited.insert({x, y - 1});
    }
    if (x < n - 1 && grid[x + 1][y] != '#' && visited.count({x + 1, y}) == 0) {
        points.push({x + 1, y, distanceFromStart + 1});
        visited.insert({x + 1, y});
    }
    if (y < m - 1 && grid[x][y + 1] != '#' && visited.count({x, y + 1}) == 0) {
        points.push({x, y + 1, distanceFromStart + 1});
        visited.insert({x, y + 1});
    }
}

int multiBfsFromLeftToRight(char currentPoint, std::vector<std::string>& grid, int level) {

    std::queue<PathPoint> points;
    std::set<std::pair<int, int>> visited;

    for (int point : startingPoints) {
        points.push({point, 0, 0});
        visited.insert({point, 0});
    }

    while (!points.empty()) {

        PathPoint currentPoint = points.front();
        points.pop();
        if (currentPoint.y == grid.size() - 1) {
            return currentPoint.distanceFromStart;
        }
        insertNextPaths(grid, visited, points, currentPoint);
    }

    return -1;
}

ll findShortestDistanceFromLeftColumnToRight(std::vector<std::string> roomSchematics) {

    const auto roomMap = interpretInput(roomSchematics);
    std::vector<std::string> rooms = roomMap.at('T').first;

    // for (int i = 0; i < 8; i++) {
    //     rooms = performExpansion(ExpansionType::Recursive, rooms, roomMap);
    // }
    // rooms = performExpansion(ExpansionType::Mundane, rooms, roomMap);


    int shortestPath = INT32_MAX;
    for (int i = 0; i < rooms.size(); i++) {
        shortestPath = std::min(shortestPath, multiBfsFromLeftToRight(rooms[i][0], rooms, 1));
    }



    return shortestPath;
}

int main() {

    ioStream.readFile(ioStream.getCurrentDirectory() + "/../../../input.txt");
    std::cout << findShortestDistanceFromLeftColumnToRight(ioStream.getAllLines()) << endl;
}
