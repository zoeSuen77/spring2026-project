CXX ?= clang++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -pedantic

SRC_DIR := src
BIN_ROOT := bin

COMMON_SRCS := $(SRC_DIR)/Codec.cpp $(SRC_DIR)/Symbols.cpp $(SRC_DIR)/BST.cpp

ifeq ($(OS),Windows_NT)
NATIVE_SUBDIR := win
NATIVE_EXEEXT := .exe
else
NATIVE_SUBDIR := unix
NATIVE_EXEEXT :=
endif

all: native

native:
	$(MAKE) build OUT_DIR=$(BIN_ROOT)/$(NATIVE_SUBDIR) EXEEXT=$(NATIVE_EXEEXT)

unix:
	$(MAKE) build OUT_DIR=$(BIN_ROOT)/unix EXEEXT=

# Windows EXE build:
# - On Windows: just run `make` (native target).
# - On macOS/Linux: requires MinGW cross compiler (e.g. x86_64-w64-mingw32-g++).
win:
	$(MAKE) build OUT_DIR=$(BIN_ROOT)/win EXEEXT=.exe CXX?=x86_64-w64-mingw32-g++

CONSUMER_BIN := $(OUT_DIR)/consumer$(EXEEXT)
PRODUCER_BIN := $(OUT_DIR)/producer$(EXEEXT)

build: $(CONSUMER_BIN) $(PRODUCER_BIN)

$(OUT_DIR):
	mkdir -p $(OUT_DIR)

$(CONSUMER_BIN): $(OUT_DIR) $(COMMON_SRCS) $(SRC_DIR)/Consumer.cpp
	$(CXX) $(CXXFLAGS) $(COMMON_SRCS) $(SRC_DIR)/Consumer.cpp -o $@

$(PRODUCER_BIN): $(OUT_DIR) $(COMMON_SRCS) $(SRC_DIR)/Producer.cpp
	$(CXX) $(CXXFLAGS) $(COMMON_SRCS) $(SRC_DIR)/Producer.cpp -o $@

clean:
	rm -rf $(BIN_ROOT)

.PHONY: all native unix win build clean
