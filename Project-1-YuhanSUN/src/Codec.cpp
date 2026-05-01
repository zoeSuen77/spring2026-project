#include "Codec.h"

#include <cstddef>
#include <stdexcept>

namespace codec {
namespace {

int countOnes7(uint8_t v7) {
    v7 &= 0x7F;
    int cnt = 0;
    for (int i = 0; i < 7; i++) {
        if ((v7 >> i) & 1U) cnt++;
    }
    return cnt;
}

} // namespace

uint8_t encodeOddParityByte(uint8_t v7) {
    v7 &= 0x7F;
    const int ones = countOnes7(v7);
    const uint8_t parity = (ones % 2 == 0) ? 0x80 : 0x00;
    return static_cast<uint8_t>(parity | v7);
}

uint8_t decodeOddParityByte(uint8_t b8) {
    const uint8_t payload = static_cast<uint8_t>(b8 & 0x7F);
    const int ones = countOnes7(payload) + (((b8 >> 7) & 1U) ? 1 : 0);
    if ((ones % 2) == 0) {
        throw std::runtime_error("Odd parity check failed while decoding.");
    }
    return payload;
}

std::vector<uint8_t> buildBlocksFromText(const std::string& text) {
    std::vector<uint8_t> bytes;
    size_t i = 0;
    while (i < text.size()) {
        const size_t remaining = text.size() - i;
        const size_t chunkLen = (remaining > kMaxDataLen) ? kMaxDataLen : remaining;

        bytes.push_back(kSyn);
        bytes.push_back(kSyn);
        bytes.push_back(static_cast<uint8_t>(chunkLen));
        for (size_t j = 0; j < chunkLen; j++) {
            bytes.push_back(static_cast<uint8_t>(text[i + j]));
        }
        i += chunkLen;
    }
    return bytes;
}

std::string parseBlocksToText(const std::vector<uint8_t>& bytes) {
    std::string out;
    size_t i = 0;
    while (i + 2 < bytes.size()) {
        while (i + 1 < bytes.size() && !(bytes[i] == kSyn && bytes[i + 1] == kSyn)) {
            i++;
        }
        if (i + 2 >= bytes.size()) break;

        const uint8_t len = bytes[i + 2];
        const size_t need = 3 + static_cast<size_t>(len);
        if (i + need > bytes.size()) {
            throw std::runtime_error("Truncated block while decoding.");
        }
        for (size_t j = 0; j < len; j++) {
            out.push_back(static_cast<char>(bytes[i + 3 + j] & 0x7F));
        }
        i += need;
    }
    return out;
}

std::string encodeBytesToBitStream(const std::vector<uint8_t>& bytes7) {
    std::string bits;
    bits.reserve(bytes7.size() * 8);
    for (uint8_t v7 : bytes7) {
        const uint8_t b8 = encodeOddParityByte(static_cast<uint8_t>(v7 & 0x7F));
        for (int bit = 7; bit >= 0; bit--) {
            bits.push_back(((b8 >> bit) & 1U) ? '1' : '0');
        }
    }
    return bits;
}

std::vector<uint8_t> decodeBitStreamToBytes7(const std::string& bitStreamText) {
    std::vector<uint8_t> out;
    uint8_t cur = 0;
    int n = 0;

    for (unsigned char ch : bitStreamText) {
        if (ch != '0' && ch != '1') continue;
        cur = static_cast<uint8_t>((cur << 1) | (ch == '1' ? 1U : 0U));
        n++;
        if (n == 8) {
            out.push_back(decodeOddParityByte(cur));
            cur = 0;
            n = 0;
        }
    }
    if (n != 0) {
        throw std::runtime_error("Bit stream length is not a multiple of 8.");
    }
    return out;
}

} // namespace codec

