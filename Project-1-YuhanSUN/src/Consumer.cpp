#include "Codec.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

bool fileExists(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    return f.good();
}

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

void usage(const char* argv0) {
    std::cerr << "Usage: " << argv0
              << " [inputText] [outputBin] [inputResultOutf] [outputDone]\n";
}

} // namespace

int main(int argc, const char* argv[]) {
    try {
        const std::string textIn = (argc >= 2) ? argv[1] : "input/project1Text.inpf";
        const std::string binOut = (argc >= 3) ? argv[2] : "output/project1Bin.binf";
        const std::string resultOut = (argc >= 4) ? argv[3] : "output/project1Result.outf";
        const std::string resultDone = (argc >= 5) ? argv[4] : "output/project1Result.done";
        if (argc > 5) {
            usage(argv[0]);
            return 2;
        }

        const std::string text = readAllText(textIn);
        const auto blocks = codec::buildBlocksFromText(text);
        const std::string bits = codec::encodeBytesToBitStream(blocks);
        writeAllText(binOut, bits);

        if (fileExists(resultOut)) {
            const std::string resultBits = readAllText(resultOut);
            const auto decodedBytes = codec::decodeBitStreamToBytes7(resultBits);
            const std::string decodedText = codec::parseBlocksToText(decodedBytes);
            writeAllText(resultDone, decodedText);
        }

        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}

