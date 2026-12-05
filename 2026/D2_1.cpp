#include <iostream>
#include <string>
#include <unordered_map>

#include "InputOutputStream.h"

#define ll long long int
#define endl "\n"

InputOutputStream ioStream;

ll findDistanceTravelled(std::string line) {

    std::unordered_map<char, int> waypoints = {{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};
    int currentPoint = 0;
    ll totalDistance = 0;

    for (char curr : line) {
        if (waypoints[curr] == currentPoint) totalDistance += 6;
        else {
            if (waypoints[curr] < currentPoint) totalDistance += 6 - currentPoint + waypoints[curr];
            else totalDistance += waypoints[curr] - currentPoint;
        }
        currentPoint = waypoints[curr];
    }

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
