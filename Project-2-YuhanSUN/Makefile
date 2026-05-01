CXX ?= clang++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -pedantic

SRC_DIR := src
BIN_ROOT := bin

HUFFMAN_SRCS := $(SRC_DIR)/MinHeap.cpp $(SRC_DIR)/BitOps.cpp $(SRC_DIR)/Framing.cpp $(SRC_DIR)/FileIO.cpp $(SRC_DIR)/Huffman.cpp

HUFFMAN_BIN := $(BIN_ROOT)/huffman

all: $(HUFFMAN_BIN)

$(BIN_ROOT):
	mkdir -p $(BIN_ROOT)

$(HUFFMAN_BIN): $(BIN_ROOT) $(HUFFMAN_SRCS) $(SRC_DIR)/main.cpp
	$(CXX) $(CXXFLAGS) $(HUFFMAN_SRCS) $(SRC_DIR)/main.cpp -o $@

clean:
	rm -rf $(BIN_ROOT)

.PHONY: all clean