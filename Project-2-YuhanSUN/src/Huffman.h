#ifndef HUFFMAN_H
#define HUFFMAN_H

#include "HuffmanNode.h"
#include <string>
#include <unordered_map>

class Huffman {
private:
    HuffmanNode* root;
    std::unordered_map<char, std::string> codes;
    std::unordered_map<std::string, char> reverseCodes;
    bool initialized;
    void buildTree(const std::string& text);
    void generateCodes(HuffmanNode* node, std::string code);
    void deleteTree(HuffmanNode* node);
public:
    Huffman();
    ~Huffman();
    void initializeFromFile(const std::string& fileName);
    void encodeFile(const std::string& inFile, const std::string& outFile);
    void decodeFile(const std::string& inFile, const std::string& outFile);
};

#endif