#include "write.h"

// iostream, fstream already included

void write(std::string move, std::string outputPath) {
    std::ofstream outputFile(outputPath);

    if (outputFile.is_open()) { // check if the file was opened successfully
        outputFile << move; // write data to the file
        outputFile.close(); // close the file when done
    } else {
        std::cerr << "Error opening file" << std::endl;
    }
}