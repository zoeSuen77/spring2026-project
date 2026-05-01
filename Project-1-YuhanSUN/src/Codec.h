#pragma once

#include <cstdint>
#include <string>
#include <vector>

// Codec for Project 1 (odd parity, SYN SYN LEN DATA blocks).
//
// - Input ASCII text is split into blocks:
//   SYN (22), SYN (22), LEN (0..16), followed by LEN data bytes.
// - Each 7-bit payload byte is encoded into 8 bits by adding an MSB odd parity bit.
// - Encoded files are written as an ASCII stream of '0' and '1'.
namespace codec {

constexpr uint8_t kSyn = 22;       // ASCII SYN
constexpr size_t kMaxDataLen = 16; // max data chars per block

uint8_t encodeOddParityByte(uint8_t v7);
uint8_t decodeOddParityByte(uint8_t b8);

std::vector<uint8_t> buildBlocksFromText(const std::string& text);
std::string parseBlocksToText(const std::vector<uint8_t>& bytes);

std::string encodeBytesToBitStream(const std::vector<uint8_t>& bytes7);
std::vector<uint8_t> decodeBitStreamToBytes7(const std::string& bitStreamText);

} // namespace codec

