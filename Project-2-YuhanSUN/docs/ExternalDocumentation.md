# Project 2: Huffman Coding Compression Tool

**Course:** CSI 403 - Algorithms and Data Structures  
**Student:** Yuhan SUN  
**Date:** April 2026  

## Table of Contents
1. [System Documentation](#system-documentation)
   - [High-Level Data Flow Diagram](#high-level-data-flow-diagram)
   - [List of Routines](#list-of-routines)
   - [Implementation Details](#implementation-details)
2. [Test Documentation](#test-documentation)
   - [Testing Methodology](#testing-methodology)
   - [Test Results](#test-results)
3. [User Documentation](#user-documentation)
   - [How to Run the Program](#how-to-run-the-program)
   - [Parameters](#parameters)

## System Documentation

### High-Level Data Flow Diagram

```
Input File
    ↓
initializeFromFile()
- Read file
- Count frequencies
- Build Min-Heap
- Construct Huffman Tree
    ↓
encodeFile()
- Encode characters to Huffman codes
- Frame data with SYN characters
- Write to .enc file
- Write encoding table to .enc.data
    ↓
decodeFile()
- Read encoding table
- Reconstruct Huffman tree
- Decode framed data
- Write to .dec file
```

### List of Routines

#### Huffman Class
- `initializeFromFile(string fileName)`: Builds Huffman tree from file
- `encodeFile(string inFile, string outFile)`: Compresses file
- `decodeFile(string inFile, string outFile)`: Decompresses file

#### MinHeap Class
- `MinHeapify(int i)`: Maintains heap property
- `buildMinHeap()`: Builds min-heap from array
- `extractMin()`: Removes and returns minimum element
- `insert(HuffmanNode* node)`: Inserts new element
- `decreaseKey(int i, int newVal)`: Decreases key value

#### BitOps (Layer 1)
- `encodeChar(char c, string code)`: Converts char to bit string
- `decodeBits(string bits)`: Converts bit string to char

#### Framing (Layer 2)
- `frameData(string data)`: Adds SYN/length framing
- `frameEncoding(vector<pair<char,string>> codes)`: Adds SOH framing
- `deframeData(string framed)`: Removes framing from data
- `deframeEncoding(string framed)`: Removes framing from encoding

#### FileIO (Layer 3)
- `readFile(string fileName)`: Reads entire file
- `writeFile(string fileName, string content)`: Writes to file
- `getFileSize(string fileName)`: Returns file size in bytes

### Implementation Details

The program uses a layered architecture:

**Layer 1 (BitOps):** Handles low-level bit operations for encoding/decoding individual characters.

**Layer 2 (Framing):** Manages the SYN (ASCII 22) and SOH (ASCII 1) framing protocol as specified:
- Data frames: SYN SYN length data
- Encoding frames: SOH SOH length char/code pairs

**Layer 3 (FileIO):** Provides file input/output operations with size reporting.

The Huffman algorithm follows Cormen's textbook implementation using a Min-Heap priority queue. Character frequencies are counted, then the heap is used to build the Huffman tree by repeatedly extracting minimum frequency nodes and combining them.

## Test Documentation

### Testing Methodology

Testing was performed by:
1. Running the program on each test input file
2. Verifying compression ratios are calculated correctly
3. Comparing decompressed output with original using `diff`
4. Checking that encoding tables contain correct Huffman codes
5. Ensuring framed output follows the required format

### Test Results

#### Test Case 1: project2-test1-input.txt
**Input:** BCCABBDDAECCBBAEDDCCBCCABBDDAECCBBAEDDCC (40 bytes)  
**Character Frequencies:** E:4, D:8, A:6, C:12, B:10  
**Compression:** 225% (90 encoded bytes)  
**Result:** PASS - Perfect reconstruction

#### Test Case 2: project2-test2-input.txt  
**Input:** SISSY SEES THE SEA-SHE SELLS SEA-SHELLS (39 bytes)  
**Character Frequencies:** L:4, A:2, ' ':5, E:8, -:2, Y:1, T:1, I:1, H:3, S:12  
**Compression:** 287% (112 encoded bytes)  
**Result:** PASS - Perfect reconstruction

#### Test Case 3: project2-test3-input.txt
**Input:** NIYON MH MONANOYIN.    NIYON HMATAMHMONAN.  OYIN (48 bytes)  
**Character Frequencies:** H:3, M:5, A:4, ' ':9, .:2, O:6, N:10, Y:4, T:1, I:4  
**Compression:** 315% (151 encoded bytes)  
**Result:** PASS - Perfect reconstruction

## User Documentation

### How to Run the Program

1. Ensure the program is compiled: `make`
2. Run with an input file: `./bin/huffman path/to/input.txt`
3. Check output files in the `output/` directory

> If the instructor requires the executable, submit `bin/huffman` together with your project files.

### Parameters

- **Input:** Text file path (required)
- **Output:** 
  - `<input>.enc`: Compressed data
  - `<input>.enc.data`: Encoding table  
  - `<input>.dec`: Decompressed result

The program will display:
- Bytes read during initialization
- Character frequency counts
- Input/output byte counts and compression ratio
- Decompression statistics