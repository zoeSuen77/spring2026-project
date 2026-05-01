#include "Framing.h"

std::string Framing::frameBlock(const std::string& data, int len, char control1, char control2) {
    return std::string(1, control1) + std::string(1, control2) + char(len) + data;
}

std::vector<std::pair<std::string, int>> Framing::deframeBlocks(const std::string& framed, char control1, char control2) {
    std::vector<std::pair<std::string, int>> blocks;
    size_t pos = 0;
    while (pos + 2 < framed.size()) {
        if (framed[pos] != control1 || framed[pos + 1] != control2) break;
        pos += 2;
        int len = (unsigned char)framed[pos++];
        std::string data;
        while (pos < framed.size()) {
            if (pos + 1 < framed.size() && framed[pos] == control1 && framed[pos + 1] == control2) break;
            data += framed[pos++];
        }
        blocks.emplace_back(data, len);
    }
    return blocks;
}