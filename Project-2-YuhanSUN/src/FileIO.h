#ifndef FILEIO_H
#define FILEIO_H

#include <string>

class FileIO {
public:
    static std::string readFile(const std::string& fileName);
    static void writeFile(const std::string& fileName, const std::string& content);
};

#endif