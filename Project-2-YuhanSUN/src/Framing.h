#ifndef FRAMING_H
#define FRAMING_H

#include <vector>
#include <string>
#include <utility>

class Framing {
public:
    static std::string frameBlock(const std::string& data, int len, char control1, char control2);
    static std::vector<std::pair<std::string, int>> deframeBlocks(const std::string& framed, char control1, char control2);
};

#endif