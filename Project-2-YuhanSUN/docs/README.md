# Project 2 - Huffman Coding Compression Tool

## Overview
This project implements a Huffman coding algorithm for file compression and decompression using C++. The program creates compressed versions of input files using ASCII '0' and '1' characters and can decompress them back to the original content.

## Features
- Huffman tree construction using Min-Heap priority queue
- File compression with framed output (SYN/SOH characters)
- File decompression
- Layered architecture (bit operations, framing, file I/O)
- Support for variable-length encoding

## How to Run

### Prerequisites
- C++17 compatible compiler (clang++ or g++)
- Make build system

### Build Instructions
```bash
cd Project-2-YuhanSUN
make
```

### Usage
```bash
./bin/huffman <input_file>
```

This will:
1. Read the input file and build Huffman tree
2. Create compressed file in `output/`: `output/<input_file>.enc`
3. Create encoding table file in `output/`: `output/<input_file>.enc.data`
4. Decompress to: `output/<input_file>.dec`

> If the instructor requires the executable, submit `bin/huffman` together with the project files.

### Example
```bash
./bin/huffman input/project2-test1-input.txt
```

## Parameters
- `<input_file>`: Path to the text file to be compressed/decompressed

## Output Files
- `output/<input_file>.enc`: Compressed data file with Huffman codes
- `output/<input_file>.enc.data`: Encoding table with character frequencies and codes
- `output/<input_file>.dec`: Decompressed output file

## Testing
The program has been tested with three provided test cases:
1. project2-test1-input.txt
2. project2-test2-input.txt  
3. project2-test3-input.txt

All tests pass with perfect reconstruction.