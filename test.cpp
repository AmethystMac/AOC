#include <iostream>
#include <string>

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

ll findDistanceTravelled(std::string line) {

    std::unordered_map<char, int> waypointCount;
    ll totalDistance = 0;
    int previousLargePoint = 5;

    for (char curr : line) waypointCount[curr]++;

    if (waypointCount['r'] != 0) totalDistance += 6 * waypointCount['r'];
    if (waypointCount['v'] != 0) totalDistance += previousLargePoint + (6 * (waypointCount['v'] - 1)), previousLargePoint = 5;
    else previousLargePoint--;
    if (waypointCount['b'] != 0) totalDistance += previousLargePoint + (6 * (waypointCount['b'] - 1)), previousLargePoint = 5;
    else previousLargePoint--; 
    if (waypointCount['g'] != 0) totalDistance += previousLargePoint + (6 * (waypointCount['g'] - 1)), previousLargePoint = 5;
    else previousLargePoint--;
    if (waypointCount['y'] != 0) totalDistance += previousLargePoint + (6 * (waypointCount['y'] - 1)), previousLargePoint = 5;
    else previousLargePoint--;
    if (waypointCount['o'] != 0) totalDistance += previousLargePoint + (6 * (waypointCount['o'] - 1));

    return totalDistance;
}

int main() {

    ioStream.readFile(ioStream.getCurrentDirectory() + "/../input.txt");

    ll ans;
    std::string line;
    while ((line = ioStream.getLine()) != "") {
        ans = findDistanceTravelled(line);
    }

    std::cout << ans << endl;
}
