#include "BST.h"
#include "Codec.h"

#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

std::string readAllText(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) throw std::runtime_error("Failed to open file: " + path);
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

void writeAllText(const std::string& path, const std::string& text) {
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    if (!out) throw std::runtime_error("Failed to open file: " + path);
    out.write(text.data(), static_cast<std::streamsize>(text.size()));
}

std::string trim(const std::string& s) {
    size_t a = 0;
    while (a < s.size() && std::isspace(static_cast<unsigned char>(s[a]))) a++;
    size_t b = s.size();
    while (b > a && std::isspace(static_cast<unsigned char>(s[b - 1]))) b--;
    return s.substr(a, b - a);
}

bool parseStatement(const std::string& line, std::string& id, std::string& op, int& value) {
    std::string s = trim(line);
    if (s.empty()) return false;
    if (s == "</end/>") return false;

    size_t i = 0;
    while (i < s.size() && !std::isspace(static_cast<unsigned char>(s[i])) && s[i] != '=' && s[i] != '+' &&
           s[i] != '-' && s[i] != '*' && s[i] != '/') {
        i++;
    }
    id = s.substr(0, i);
    s = trim(s.substr(i));
    if (id.empty()) return false;

    if (s.size() >= 2 && (s.substr(0, 2) == "+=" || s.substr(0, 2) == "-=" || s.substr(0, 2) == "*=" ||
                          s.substr(0, 2) == "/=")) {
        op = s.substr(0, 2);
        s = trim(s.substr(2));
    } else if (!s.empty() && s[0] == '=') {
        op = "=";
        s = trim(s.substr(1));
    } else {
        return false;
    }

    try {
        size_t consumed = 0;
        value = std::stoi(s, &consumed, 10);
        (void)consumed;
    } catch (...) {
        return false;
    }
    return true;
}

void usage(const char* argv0) {
    std::cerr << "Usage: " << argv0 << " [inputBin] [outputResultOutf]\n";
}

} // namespace

int main(int argc, const char* argv[]) {
    try {
        const std::string binIn = (argc >= 2) ? argv[1] : "output/project1Bin.binf";
        const std::string resultOut = (argc >= 3) ? argv[2] : "output/project1Result.outf";
        if (argc > 3) {
            usage(argv[0]);
            return 2;
        }

        const std::string bits = readAllText(binIn);
        const auto decodedBytes = codec::decodeBitStreamToBytes7(bits);
        const std::string text = codec::parseBlocksToText(decodedBytes);

        BST bst;
        std::istringstream in(text);
        std::string line;
        while (std::getline(in, line)) {
            const std::string s = trim(line);
            if (s.empty()) continue;
            if (s == "</end/>") break;

            std::string id, op;
            int value = 0;
            if (!parseStatement(s, id, op, value)) {
                throw std::runtime_error("Failed to parse statement: " + s);
            }
            Symbols* sym = bst.findOrInsert(id, 0);
            sym->performOperation(op, value);
        }

        std::vector<std::string> lines;
        bst.inOrderLines(lines);

        std::ostringstream outText;
        for (const auto& l : lines) outText << l << "\n";

        const auto outBlocks = codec::buildBlocksFromText(outText.str());
        const std::string outBits = codec::encodeBytesToBitStream(outBlocks);
        writeAllText(resultOut, outBits);

        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}

