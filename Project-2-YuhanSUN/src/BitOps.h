#ifndef BITOPS_H
#define BITOPS_H

#include <string>
#include <unordered_map>

class BitOps {
public:
    static std::string encode(const std::string& text, const std::unordered_map<char, std::string>& codes);
    static std::string decode(const std::string& bits, const std::unordered_map<std::string, char>& reverseCodes);
};

#endif