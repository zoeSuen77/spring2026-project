#include "BitOps.h"

std::string BitOps::encode(const std::string& text, const std::unordered_map<char, std::string>& codes) {
    std::string encoded;
    for (char c : text) {
        encoded += codes.at(c);
    }
    return encoded;
}

std::string BitOps::decode(const std::string& bits, const std::unordered_map<std::string, char>& reverseCodes) {
    std::string decoded;
    std::string current;
    for (char bit : bits) {
        current += bit;
        if (reverseCodes.count(current)) {
            decoded += reverseCodes.at(current);
            current = "";
        }
    }
    return decoded;
}