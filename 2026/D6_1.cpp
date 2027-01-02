#include <iostream>
#include <algorithm>
#include <queue>
#include <set>
#include <unordered_map>

#include "StringOperations.h"
#include "InputOutputStream.h"

#define ll long long int
#define endl "\n"

StringOperations stringOp;
InputOutputStream ioStream;

std::pair<int, std::set<int>> splitConnections(std::string connections) {

    std::vector<std::string> connectionSplit = stringOp.splitByDelimiter(connections, "-");
    std::vector<std::string> connectedNodes = stringOp.splitByDelimiter(connectionSplit[1], ",");
    
    // apparently we can use std::transform to convert datatypes within the method instead of using for loop
    std::set<int> transformedNodes;
    std::transform(connectedNodes.begin(), connectedNodes.end(),
                   std::inserter(transformedNodes, transformedNodes.end()),
                   [](const std::string& node) { return std::stoi(node); });

    return {std::stoi(connectionSplit[0]), transformedNodes};
}

std::unordered_map<int, std::set<int>> mapPointNeighbours(std::vector<std::string>& gridConnections) {

    std::unordered_map<int, std::set<int>> gridMap;
    for (std::string connections : gridConnections) {
        auto [mainNode, connectedNodes] = splitConnections(connections);
        gridMap[mainNode].insert(connectedNodes.begin(), connectedNodes.end());

        for (int node : connectedNodes) {
            gridMap[node].insert(mainNode);
        }
    }

    return gridMap;
}

int findGridCentre(std::vector<std::string> gridConnections) {

    std::unordered_map<int, std::set<int>> gridConnectionsMap = mapPointNeighbours(gridConnections);

    std::queue<int> nodeQueue;
    std::set<int> seenNodes;

    for (auto [node, connectedNodes] : gridConnectionsMap) {
        if (connectedNodes.size() == 2) {
            nodeQueue.push(node);
            seenNodes.insert(node);
        }
    }

    while (!nodeQueue.empty()) {

        int topNode = nodeQueue.front();
        nodeQueue.pop();
        if (nodeQueue.empty()) {
            return topNode;
        }
        for (int node : gridConnectionsMap[topNode]) {
            if (!seenNodes.count(node)) {
                nodeQueue.push(node);
                seenNodes.insert(node);
            }
        }
    }

    return 0;
}

int main() {

    ioStream.readFile(ioStream.getCurrentDirectory() + "/../input.txt");
    std::cout << findGridCentre(ioStream.getAllLines()) << endl;
}
