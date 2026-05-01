#include "Huffman.h"
#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

int huffmanCode(std::string fileName);

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <file>" << std::endl;
        return 1;
    }
    return huffmanCode(argv[1]);
}

int huffmanCode(std::string fileName) {
    Huffman T;
    T.initializeFromFile(fileName);
    fs::path outDir("output");
    fs::create_directories(outDir);
    fs::path inputPath(fileName);
    fs::path encPath = outDir / (inputPath.filename().string() + ".enc");
    fs::path decPath = outDir / (inputPath.filename().string() + ".dec");
    T.encodeFile(fileName, encPath.string());
    T.decodeFile(encPath.string(), decPath.string());
    return 0;
}
