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

struct PathPoint {
    int x;
    int y;
    int distanceFromStart;
};

// hash function to store pairs in unordered_map
auto pairHash = [](const std::pair<int, int>& p) {
    auto h1 = std::hash<int>{}(p.first);
    auto h2 = std::hash<int>{}(p.second);
    return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
};

// sort function for priority queue
auto pathPointSort = [](const PathPoint& pp1, const PathPoint& pp2) {
    return pp1.distanceFromStart > pp2.distanceFromStart;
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


// solving the mundane rooms
void insertNextPaths(const std::vector<std::string>& grid, std::queue<PathPoint>& points, std::vector<std::vector<bool>>& visited, PathPoint& currentPoint) {

    auto& [x, y, distanceFromStart] = currentPoint;
    int n = grid.size(), m = grid[x].size();
    if (x > 0 && grid[x - 1][y] != '#' && visited[x - 1][y] == 0) {
        points.push({x - 1, y, distanceFromStart + 1});
        visited[x - 1][y] = true;
    }
    if (y > 0 && grid[x][y - 1] != '#' && visited[x][y - 1] == 0) {
        points.push({x, y - 1, distanceFromStart + 1});
        visited[x][y - 1] = true;
    }
    if (x < n - 1 && grid[x + 1][y] != '#' && visited[x + 1][y] == 0) {
        points.push({x + 1, y, distanceFromStart + 1});
        visited[x + 1][y] = true;
    }
    if (y < m - 1 && grid[x][y + 1] != '#' && visited[x][y + 1] == 0) {
        points.push({x, y + 1, distanceFromStart + 1});
        visited[x][y + 1] = true;
    }
}

std::vector<PathPoint> bfsToFindOtherEdges(std::pair<int, int>& point, const std::vector<std::string>& grid) {

    const std::size_t n = grid.size();
    std::queue<PathPoint> points;
    std::vector<std::vector<bool>> visited(n, std::vector<bool>(n, 0));

    points.push({point.first, point.second, 0});
    visited[point.first][point.second] = true;

    std::vector<PathPoint> edgePoints;
    while (!points.empty()) {

        PathPoint currentPoint = points.front();
        points.pop();
        if (point != std::pair{currentPoint.x, currentPoint.y} &&
           (currentPoint.x == 0 || currentPoint.y == 0 || currentPoint.x == n - 1 || currentPoint.y == n - 1)) {
            edgePoints.push_back(currentPoint);
        }
        insertNextPaths(grid, points, visited, currentPoint);
    }

    return edgePoints;
}

std::vector<std::pair<int, int>> getAllEdgePoints(const std::vector<std::string>& grid) {

    std::vector<std::pair<int, int>> edgePoints;
    for (int i = 0, n = grid.size(); i < n; i++) {
        if (grid[i][0] == '.') edgePoints.push_back({i, 0});
        if (i != 0 && grid[0][i] == '.') edgePoints.push_back({0, i});
        if (grid[i][n - 1] == '.') edgePoints.push_back({i, n - 1});
        if (i != n - 1 && grid[n - 1][i] == '.') edgePoints.push_back({n - 1, i});
    }

    return edgePoints;
}

auto solveAllMundaneRooms(const std::unordered_map<char, std::pair<std::vector<std::string>, std::vector<std::string>>>& roomMap) {
         
    // this is hella unoptimized but if we reduce the space complexity, we have to sacrifice time complexity
    std::unordered_map<char, std::unordered_map<std::pair<int, int>, std::vector<PathPoint>, decltype(pairHash)>> roomPathMap;
    for (auto& [roomId, recursiveMundaneRoomsPair] : roomMap) {
        std::vector<std::pair<int, int>> allEdgePoints = getAllEdgePoints(recursiveMundaneRoomsPair.second);

        for (auto edgePoint : allEdgePoints) roomPathMap[roomId][edgePoint] = bfsToFindOtherEdges(edgePoint, recursiveMundaneRoomsPair.second);
    }

    return roomPathMap;
}


// solving the recursive rooms
std::vector<PathPoint> findNextPaths(PathPoint& previousEndpoint, const std::unordered_map<std::pair<int, int>, std::vector<PathPoint>, decltype(pairHash)>& map) {

    for (auto [startPoint, endPoints] : map) {
        if (startPoint.first == previousEndpoint.x || startPoint.second == previousEndpoint.y) {
            if (!endPoints.size()) continue;
            return endPoints;
        }
    }
}

void insertNextPaths(int& i, int& j, PathPoint& currentEndPoint, std::priority_queue<PathPoint, std::vector<PathPoint>, decltype(pathPointSort)>& paths, std::vector<std::vector<bool>>& visited,
                     const std::vector<std::string>& grid, const std::unordered_map<char, std::unordered_map<std::pair<int, int>, std::vector<PathPoint>, decltype(pairHash)>>& roomPathMap) {

    const std::size_t n = grid.size();
    std::vector<PathPoint> nextEndPoints;
    if (currentEndPoint.x == 0 && i > 0) nextEndPoints = findNextPaths(currentEndPoint, roomPathMap.at(grid[i - 1][j]));
    else if (currentEndPoint.y == 0 && j > 0) nextEndPoints = findNextPaths(currentEndPoint, roomPathMap.at(grid[i][j - 1]));
    else if (currentEndPoint.x == n - 1 && i < n - 1) nextEndPoints = findNextPaths(currentEndPoint, roomPathMap.at(grid[i + 1][j]));
    else if (currentEndPoint.y == n - 1 && j < n - 1) nextEndPoints = findNextPaths(currentEndPoint, roomPathMap.at(grid[i][j + 1]));

    // add the next endpoints by adding the shortest distance of the current endpoint
    for (PathPoint& endPoint : nextEndPoints) {
        endPoint.distanceFromStart += currentEndPoint.distanceFromStart;
        paths.push(endPoint);
    }
}

void dijkstraToFindOtherEdges(int i, int j, const std::vector<PathPoint>& endPoints, const std::vector<std::string>& grid,
                              const std::unordered_map<char, std::unordered_map<std::pair<int, int>, std::vector<PathPoint>, decltype(pairHash)>>& roomPathMap) {
  
    const std::size_t n = grid.size();
    std::priority_queue<PathPoint, std::vector<PathPoint>, decltype(pathPointSort)> pathPriority(pathPointSort);
    std::vector<std::vector<bool>> visited(n, std::vector<bool>(n, 0));

    const int startI = i, startJ = j;
    for (const PathPoint& endPoint : endPoints) pathPriority.push(endPoint);
    while (!pathPriority.empty()) {
        PathPoint topPathPoint = pathPriority.top();
        // end condition to be decided
        if ((i != startI || j != startJ) && (i == 0 || j == 0 || i == n - 1 || j == n - 1)) {
            
        }
        insertNextPaths(i, j, topPathPoint, pathPriority, visited, grid, roomPathMap);
    }
}

std::vector<std::pair<int, int>> solveRoom(const std::vector<std::string>& grid,
                                           const std::unordered_map<char, std::unordered_map<std::pair<int, int>, std::vector<PathPoint>, decltype(pairHash)>>& roomPathMap) {

    std::vector<std::pair<int, int>> edgePoints;
    const std::size_t n = grid.size();

    // will run it for all edges but for testing ive manually entered the i and j values
    int i = 1, j = 0;
    for (auto& [startPoint, endPoints] : roomPathMap.at(grid[i][0])) {
        if (!endPoints.size()) continue;
        if (i == 0 && startPoint.first == 0) dijkstraToFindOtherEdges(i, j, endPoints, grid, roomPathMap);
        if (j == 0 && startPoint.second == 0) dijkstraToFindOtherEdges(i, j, endPoints, grid, roomPathMap);
        if (i == n - 1 && startPoint.first == n - 1) dijkstraToFindOtherEdges(i, j, endPoints, grid, roomPathMap);
        if (j == n - 1 && startPoint.second == n - 1) dijkstraToFindOtherEdges(i, j, endPoints, grid, roomPathMap);
    }

    return edgePoints;
}

auto solveAllRecursiveRooms(const std::unordered_map<char, std::pair<std::vector<std::string>, std::vector<std::string>>>& roomMap,
                            const std::unordered_map<char, std::unordered_map<std::pair<int, int>, std::vector<PathPoint>, decltype(pairHash)>>& roomPathMap) {

    // this is hella unoptimized but if we wanna reduce the space complexity, we have to sacrifice time complexity
    std::unordered_map<char, std::unordered_map<std::pair<int, int>, std::vector<PathPoint>, decltype(pairHash)>> newRoomPathMap;
    for (auto& [roomId, recursiveMundaneRoomsPair] : roomMap) {
        // newRoomPathMap[roomId] = solveRoom(recursiveMundaneRoomsPair.first, roomPathMap);
    }

    return newRoomPathMap;
}

ll findShortestDistanceInDeployedRooms(std::vector<std::string> roomSchematics) {

    const auto roomMap = interpretInput(roomSchematics);
    const auto mundaneRoomPathMap = solveAllMundaneRooms(roomMap);
    const auto recursiveRoomPathMap = solveAllRecursiveRooms(roomMap, mundaneRoomPathMap);

    return 0;
}

int main() {
    // too dumb to solve this
    ioStream.readFile(ioStream.getCurrentDirectory() + "/../input.txt");
    std::cout << findShortestDistanceInDeployedRooms(ioStream.getAllLines()) << endl;
}
