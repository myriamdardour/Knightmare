#ifndef READ_H
#define READ_H
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#pragma once

// This function reads the history file
std::vector<std::string> readFile(const std::string& fileName);

// This function reads the openings file 
std::map<std::string, std::vector<std::string>> readOpenings();

#endif