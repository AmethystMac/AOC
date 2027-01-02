#include <iostream>

#include "StringOperations.h"
#include "InputOutputStream.h"
#include "Logger.h"

#define ll long long int
#define endl "\n"

StringOperations stringOp;
InputOutputStream ioStream;

enum class Instruction {
    AT,
    FROM,
    BETWEEN
};

struct Coordinates {
    Instruction instruction;
    std::pair<std::string, std::string> names;
    ll x, y;
};

std::pair<std::string, Coordinates> interpretInput(std::string& coordinatesInput) {

    int n = coordinatesInput.size();
    std::string sourceName = coordinatesInput.substr(0, coordinatesInput.find("is") - 1);
    if (stringOp.contains(coordinatesInput, "at")) {
        std::string coordinateString = coordinatesInput.substr(coordinatesInput.find("at") + 3, n);
        std::vector<std::string> coordinateList = stringOp.splitByDelimiter(coordinateString, ",");

        return
        {
            sourceName,
            {
                Instruction::AT,
                {"", ""},
                std::stoi(coordinateList[0]), stoi(coordinateList[1])
            }
        };

    } else if (stringOp.contains(coordinatesInput, "from")) {
        std::string coordinateString = coordinatesInput.substr(coordinatesInput.find("is") + 3, coordinatesInput.find("from") - (coordinatesInput.find("is") + 3));
        std::vector<std::string> coordinateList = stringOp.splitByDelimiter(coordinateString, ",");
        std::string name = coordinatesInput.substr(coordinatesInput.find("from") + 5, n);

        return 
        {
            sourceName,
            {
                Instruction::FROM,
                {name, ""},
                std::stoi(coordinateList[0]), stoi(coordinateList[1])
            }
        };

    } else {
        std::string firstname = coordinatesInput.substr(coordinatesInput.find("between") + 8, (coordinatesInput.find("and") - 1) - (coordinatesInput.find("between") + 8));
        std::string secondname = coordinatesInput.substr(coordinatesInput.find("and") + 4, n);

        return
        {
            sourceName,
            {
                Instruction::BETWEEN,
                {firstname, secondname},
                0, 0
            }
        };
    }
}

void findCoordinates(Coordinates& coordinates, std::unordered_map<std::string, Coordinates>& coordiantesMap) {

    if (coordinates.instruction == Instruction::AT) return;

    findCoordinates(coordiantesMap[coordinates.names.first], coordiantesMap);

    if (coordinates.instruction == Instruction::FROM) {
        coordinates.x = coordiantesMap[coordinates.names.first].x + coordinates.x;
        coordinates.y = coordiantesMap[coordinates.names.first].y + coordinates.y;

    } else {
        findCoordinates(coordiantesMap[coordinates.names.second], coordiantesMap);
        coordinates.x = (coordiantesMap[coordinates.names.first].x + coordiantesMap[coordinates.names.second].x) / 2;
        coordinates.y = (coordiantesMap[coordinates.names.first].y + coordiantesMap[coordinates.names.second].y) / 2;
    }
    coordinates.instruction = Instruction::AT;
}

std::pair<ll, ll> findShovelCoordinates(std::vector<std::string> coordinatesLines) {

    std::unordered_map<std::string, Coordinates> coordiantesMap;
    for (auto coordinates : coordinatesLines) {
        auto [sourceName, formattedCoordinates] = interpretInput(coordinates);
        coordiantesMap[sourceName] = formattedCoordinates;
    }

    findCoordinates(coordiantesMap["SHOVEL"], coordiantesMap);

    return {coordiantesMap["SHOVEL"].x, coordiantesMap["SHOVEL"].y};
}

int main() {

    ioStream.readFile(ioStream.getCurrentDirectory() + "/../input.txt");
    auto [a, b] = findShovelCoordinates(ioStream.getAllLines());
    std::cout << a << ":" << b << endl;
}
