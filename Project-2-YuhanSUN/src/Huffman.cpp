#include "Huffman.h"
#include "MinHeap.h"
#include "BitOps.h"
#include "Framing.h"
#include "FileIO.h"
#include <fstream>
#include <iostream>
#include <unordered_map>

Huffman::Huffman() : root(nullptr), initialized(false) {}

Huffman::~Huffman() {
    deleteTree(root);
}

void Huffman::deleteTree(HuffmanNode* node) {
    if (node) {
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }
}

void Huffman::buildTree(const std::string& text) {
    std::unordered_map<char, int> freq;
    for (char c : text) freq[c]++;
    MinHeap heap;
    for (auto& p : freq) {
        heap.insert(new HuffmanNode(p.first, p.second));
    }
    while (heap.size() > 1) {
        HuffmanNode* left = heap.extractMin();
        HuffmanNode* right = heap.extractMin();
        HuffmanNode* parent = new HuffmanNode('\0', left->freq + right->freq);
        parent->left = left;
        parent->right = right;
        heap.insert(parent);
    }
    root = heap.extractMin();
}

void Huffman::generateCodes(HuffmanNode* node, std::string code) {
    if (!node) return;
    if (!node->left && !node->right) {
        codes[node->data] = code;
        reverseCodes[code] = node->data;
    }
    generateCodes(node->left, code + "0");
    generateCodes(node->right, code + "1");
}

void Huffman::initializeFromFile(const std::string& fileName) {
    std::string text = FileIO::readFile(fileName);
    std::cout << "Bytes read: " << text.size() << std::endl;
    std::unordered_map<char, int> freq;
    for (char c : text) freq[c]++;
    for (auto& p : freq) {
        std::cout << p.first << ": " << p.second << std::endl;
    }
    buildTree(text);
    generateCodes(root, "");
    initialized = true;
}

void Huffman::encodeFile(const std::string& inFile, const std::string& outFile) {
    if (!initialized) {
        std::cerr << "Not initialized" << std::endl;
        return;
    }
    std::string text = FileIO::readFile(inFile);
    std::string encoded = BitOps::encode(text, codes);
    // create data file
    std::string dataContent;
    size_t pos = 0;
    while (pos < text.size()) {
        size_t len = std::min(16, (int)(text.size() - pos));
        std::string blockText = text.substr(pos, len);
        std::string blockEncoded = BitOps::encode(blockText, codes);
        dataContent += Framing::frameBlock(blockEncoded, len, 22, 22);
        pos += len;
    }
    FileIO::writeFile(outFile + ".data", dataContent);
    // encoding file
    std::string codesStr;
    for (auto& p : codes) {
        codesStr += p.first + p.second;
    }
    std::string encContent = Framing::frameBlock(codesStr, codes.size(), 1, 1);
    FileIO::writeFile(outFile, encContent);
    std::cout << "Input bytes: " << text.size() << std::endl;
    std::cout << "Encoded bytes: " << encoded.size() << std::endl;
    std::cout << "Compression: " << (double)encoded.size() / text.size() * 100 << "%" << std::endl;
}

void Huffman::decodeFile(const std::string& inFile, const std::string& outFile) {
    // read enc file
    std::string encContent = FileIO::readFile(inFile);
    auto encBlocks = Framing::deframeBlocks(encContent, 1, 1);
    if (encBlocks.empty()) {
        std::cerr << "Error in enc file" << std::endl;
        return;
    }
    auto [codesStr, numPairs] = encBlocks[0];
    // parse codesStr
    size_t cpos = 0;
    codes.clear();
    reverseCodes.clear();
    for (int i = 0; i < numPairs; ++i) {
        char c = codesStr[cpos++];
        std::string code;
        while (cpos < codesStr.size() && (codesStr[cpos] == '0' || codesStr[cpos] == '1')) {
            code += codesStr[cpos++];
        }
        codes[c] = code;
        reverseCodes[code] = c;
    }
    // read data file
    std::string dataContent = FileIO::readFile(inFile + ".data");
    auto dataBlocks = Framing::deframeBlocks(dataContent, 22, 22);
    std::string allDecoded;
    for (auto& block : dataBlocks) {
        auto [blockEncoded, len] = block;
        std::string decodedBlock = BitOps::decode(blockEncoded, reverseCodes);
        allDecoded += decodedBlock;
    }
    FileIO::writeFile(outFile, allDecoded);
    std::cout << "Bytes received: " << allDecoded.size() << std::endl;
    std::cout << "Bytes decoded: " << allDecoded.size() << std::endl;
}