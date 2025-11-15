#include "read.h"
#include "openings.h"
#include <fstream>
#include <iostream>
#include <sstream> //parse strings 
#include <map>
#include <vector>
#include <string>

std::vector<std::string> readFile(const std::string& fileName) {
    std::vector<std::string> moves = {}; // To store the moves

    std::ifstream inputFile(fileName);
    if (!inputFile.is_open()) {
        std::cerr << "Error: Could not open the file " << fileName << "!" << std::endl;
        return moves; // Return an empty vector
    }

     std::string line;
    while (std::getline(inputFile, line)) {
        line.erase(line.find_last_not_of(" \n\r\t") + 1); // Trim trailing whitespace
        if (!line.empty()) {
            moves.push_back(line);
        }
    }

    if (moves.empty()) {
        std::cerr << "Error: The file " << fileName << " is empty or contains no valid moves!" << std::endl;
    }

    inputFile.close();
    return moves;
}

/* 
This will yield something like ['e2e4', 'd2d4', 'f3g5']
This is advantageous because it will allocate memory contiguously and vectors get resized as elements get added.
*/

std::map<std::string, std::vector<std::string>> readOpenings() {
    return getOpenings(); // Get openings from the header file
}

/* we should get the openings of the followng form:  
{
    "Ruy Lopez": {"e2e4", "e7e5", "Nf3", "Nc6", "Bb5"},
    "Sicilian Defense": {"e2e4", "c7c5"},
    "French Defense": {"e2e4", "e7e6"}
}
*/
