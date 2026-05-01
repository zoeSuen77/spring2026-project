#include "FileIO.h"
#include <fstream>

std::string FileIO::readFile(const std::string& fileName) {
    std::ifstream file(fileName, std::ios::binary);
    return std::string((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
}

void FileIO::writeFile(const std::string& fileName, const std::string& content) {
    std::ofstream file(fileName, std::ios::binary);
    file << content;
}