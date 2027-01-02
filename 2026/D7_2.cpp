// #include <iostream>
// #include <optional>
// #include <algorithm>
// #include <unordered_set>

// #include "CommonUtils.h"
// #include "IntOperations.h"
// #include "StringOperations.h"
// #include "InputOutputStream.h"
// #include "Logger.h"

// #define ll long long int
// #define endl "\n"

// CommonUtils utils;
// IntOperations intOp;
// StringOperations stringOp;
// InputOutputStream ioStream;
// Logger logger;

// enum class Instruction {
//     AT,
//     FROM,
//     BETWEEN,
//     AWAY
// };

// struct Coordinates {
//     Instruction instruction;
//     std::pair<std::string, std::string> names;
//     ll x, y;
// };

// void interpretInput(std::string& coordinatesInput, std::unordered_map<std::string, std::vector<Coordinates>>& coordinatesMap) {

//     int n = coordinatesInput.size();
//     std::string sourceName = coordinatesInput.substr(0, coordinatesInput.find("is") - 1);
//     if (stringOp.contains(coordinatesInput, "at")) {
//         std::string coordinateString = coordinatesInput.substr(coordinatesInput.find("at") + 3, n);
//         std::vector<std::string> coordinateList = stringOp.splitByDelimiter(coordinateString, ",");

//         coordinatesMap[sourceName].push_back({
//                                                 Instruction::AT,
//                                                 {"", ""},
//                                                 std::stoi(coordinateList[0]), stoi(coordinateList[1])
//                                             });

//     } else if (stringOp.contains(coordinatesInput, "from")) {
//         std::string coordinateString = coordinatesInput.substr(coordinatesInput.find("is") + 3, coordinatesInput.find("from") - (coordinatesInput.find("is") + 3));
//         std::vector<std::string> coordinateList = stringOp.splitByDelimiter(coordinateString, ",");
//         std::string targetName = coordinatesInput.substr(coordinatesInput.find("from") + 5, n);

//         coordinatesMap[sourceName].push_back({
//                                                 Instruction::FROM,
//                                                 {targetName, ""},
//                                                 std::stoi(coordinateList[0]), stoi(coordinateList[1])
//                                             });

//         coordinatesMap[targetName].push_back({
//                                                 Instruction::FROM,
//                                                 {sourceName, ""},
//                                                 -std::stoi(coordinateList[0]), -stoi(coordinateList[1])
//                                             });

//     } else {
//         std::string firstname = coordinatesInput.substr(coordinatesInput.find("between") + 8, (coordinatesInput.find("and") - 1) - (coordinatesInput.find("between") + 8));
//         std::string secondname = coordinatesInput.substr(coordinatesInput.find("and") + 4, n);

//         coordinatesMap[sourceName].push_back({
//                                                 Instruction::BETWEEN,
//                                                 {firstname, secondname},
//                                                 0, 0
//                                             });

//         coordinatesMap[firstname].push_back({
//                                                 Instruction::AWAY,
//                                                 {sourceName, secondname},
//                                                 0, 0
//                                             });

//         coordinatesMap[secondname].push_back({
//                                                 Instruction::AWAY,
//                                                 {sourceName, firstname},
//                                                 0, 0
//                                             });
//     }
// }

// Coordinates* findAtInstruction(std::vector<Coordinates>& coordinatesList) {

//     for (Coordinates coordinates : coordinatesList)
//         if (coordinates.instruction == Instruction::AT) return &coordinates;

//     return nullptr;
// }

// void findCoordinates(std::string sourceName, std::unordered_map<std::string, std::vector<Coordinates>>& coordinatesMap) {

//     Coordinates* coordinates = findAtInstruction(coordinatesMap[sourceName]);
//     if (!coordinates) return;

//     // Sometimes BETWEEN formulas are mapped differently, so we use AWAY to find the position
//     if (coordinates->instruction == Instruction::AWAY) {
//         findCoordinates(coordinates->names.second, coordinatesMap);
//         ll x = coordinatesMap.count(coordinates->names.first
//         *coordinates =   {
//                             Instruction::AT,
//                             {"", ""},
//                             0,0
//                             (coordinatesMap[coordinates->names.first].x * 2) - coordinatesMap[coordinates->names.second].x,
//                             (coordinatesMap[coordinates->names.first].y * 2) - coordinatesMap[coordinates->names.second].y
//                         };
//     }

//     if (coordinates->instruction == Instruction::AT) return;

//     findCoordinates(coordinates->names.first, coordinatesMap);

//     if (coordinates->instruction == Instruction::FROM) {
//         coordinates->x = coordinatesMap[coordinates->names.first].x + coordinates->x;
//         coordinates->y = coordinatesMap[coordinates->names.first].y + coordinates->y;

//     } else {
//         findCoordinates(coordinates->names.second, coordinatesMap);
//         coordinates->x = (coordinatesMap[coordinates->names.first].x + coordinatesMap[coordinates->names.second].x) / 2;
//         coordinates->y = (coordinatesMap[coordinates->names.first].y + coordinatesMap[coordinates->names.second].y) / 2;
//     }
//     coordinates->instruction = Instruction::AT;
// }

// std::pair<ll, ll> findShovelCoordinates(std::vector<std::string> coordinatesLines) {

//     std::unordered_map<std::string, std::vector<Coordinates>> coordinatesMap;
//     for (auto coordinates : coordinatesLines) interpretInput(coordinates, coordinatesMap);

//     findCoordinates("X", coordinatesMap);

//     return {coordinatesMap["X"].x, coordinatesMap["X"].y};
// }

// int main() {

//     ioStream.readFile(ioStream.getCurrentDirectory() + "/../input.txt");
//     auto [a, b] = findShovelCoordinates(ioStream.getAllLines());
//     std::cout << a << ":" << b << endl;
// }
