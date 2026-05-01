# External Documentation

## Title Page

**Course**: ICSI 403 - Design and Analysis of Algorithms  
**Project**: Project 1 (Consumer / Producer with odd parity encoding)  
**Term**: Spring 2026  
**Student**: Yuhan SUN  
**Language**: C++  

## Table of Contents

1. System Documentation  
2. Test Documentation  
3. User Documentation  

## 1. System Documentation

### 1.1 High-Level Data Flow Diagram

```mermaid
flowchart LR
  U["User"] -->|creates| IN["input/project1Text.inpf (ASCII text)"]
  IN -->|read| C["Consumer"]
  C -->|encode (odd parity + blocks)| BIN["output/project1Bin.binf (0/1 ASCII bitstream)"]
  BIN -->|read| P["Producer"]
  P -->|decode + compute using BST| RESBIN["output/project1Result.outf (0/1 ASCII bitstream)"]
  RESBIN -->|read| C
  C -->|decode| DONE["output/project1Result.done (ASCII text)"]
  DONE -->|reads| U
```

### 1.2 Routines (Brief Descriptions)

**Consumer (`src/Consumer.cpp`)**
- `main(...)`: Reads `project1Text.inpf`, encodes to `project1Bin.binf`; if `project1Result.outf` exists, decodes it to `project1Result.done`.
- `readAllText(path)`: Reads entire file into a string (binary-safe).
- `writeAllText(path, text)`: Writes entire string to file (binary-safe).
- `fileExists(path)`: Checks whether a file exists and is readable.

**Producer (`src/Producer.cpp`)**
- `main(...)`: Decodes `project1Bin.binf`, processes statements, outputs sorted results, encodes to `project1Result.outf`.
- `parseStatement(line, id, op, value)`: Parses initialization (`=`) and arithmetic (`+=`, `-=`, `*=`, `/=`) statements.
- `trim(s)`: Removes leading/trailing whitespace to make parsing robust.
- `readAllText(path)` / `writeAllText(path, text)`: File I/O helpers.

**Codec (`src/Codec.h`, `src/Codec.cpp`)**
- `buildBlocksFromText(text)`: Splits ASCII text into blocks: `SYN SYN LEN DATA` with `LEN <= 16`.
- `parseBlocksToText(bytes)`: Reconstructs original text by scanning `SYN SYN` headers and copying `LEN` bytes.
- `encodeOddParityByte(v7)`: Encodes 7-bit payload into an 8-bit byte by setting MSB parity so total 1-bits is odd.
- `decodeOddParityByte(b8)`: Verifies odd parity and returns 7-bit payload; throws on parity failure.
- `encodeBytesToBitStream(bytes7)`: Converts bytes to an ASCII bitstream of `0/1` (MSB-first).
- `decodeBitStreamToBytes7(bitStreamText)`: Reads `0/1` characters (ignoring whitespace) and reconstructs bytes; validates multiple-of-8 bit length.

**Symbols (`src/Symbols.h`, `src/Symbols.cpp`)**
- `Symbols(identifier, value)`: Constructor.
- `performOperation(operation, operand)`: Applies `=`, `+=`, `-=`, `*=`, `/=` to the symbol value.
- `toString()`: Produces output line in format: `<id> = <value>`.

**Binary Search Tree (`src/BST.h`, `src/BST.cpp`)**
- `findOrInsert(id, initValue)`: Searches by identifier; inserts a new node if missing; returns a pointer to `Symbols`.
- `inOrderLines(lines)`: In-order traversal that produces lexicographically sorted `<id> = <value>` lines.

### 1.3 Implementation Details (Evidence of BST Use)

The Producer stores each identifier as a node in a Binary Search Tree (BST) keyed by the identifier string:
- If an identifier does not exist, `BST::findOrInsert()` inserts a new node in the BST in the correct position (`id < node.id` goes left; otherwise goes right).
- If it exists, the same routine returns the existing `Symbols` object so arithmetic operations update the correct value.

Sorting is achieved by in-order traversal:
- `BST::inOrderLines()` visits nodes in `left -> node -> right` order.
- This yields identifiers in lexicographic (alphabetic) order because the BST invariant is preserved on every insert.

This design directly satisfies the requirement that the Producer uses a Binary Search Tree for processing and outputs results in alphabetic sequence.

## 2. Test Documentation

### 2.1 How the Program Was Tested

Each test set was validated using the exact 3-step workflow required by the project:
1. Run Consumer once to encode `input/project1Text.inpf` into `output/project1Bin.binf`.
2. Run Producer to decode `output/project1Bin.binf`, compute the results using the BST, and encode them into `output/project1Result.outf`.
3. Run Consumer again to decode `output/project1Result.outf` into human-readable `output/project1Result.done`.

The produced `output/project1Result.done` was compared against the expected output:
- Sorting must be lexicographic by identifier.
- Values must match the correct arithmetic results.

On Windows, you can automate this with `docs/verify.ps1` (see `docs/Verify.md`).

### 2.2 Testing Outputs (4 Test Sets)

Test inputs are stored in:
- `docs/tests/testset1-input.txt`
- `docs/tests/testset2-input.txt` (matches the PDF-provided `project1-test1-input.txt`)
- `docs/tests/testset3-input.txt`
- `docs/tests/testset4-input.txt`

Expected outputs are stored in:
- `docs/expected/testset1.done`
- `docs/expected/testset2.done`
- `docs/expected/testset3.done`
- `docs/expected/testset4.done`

#### Test Set 1 Output (expected)
```
id_1 = 350
k_27 = 4
var_2 = 30
```

#### Test Set 2 Output (expected; PDF provided file)
```
f_32 = 10
id_1 = 350
k_27 = 4
l_20 = 20
ls_20 = 22
p_52 = 52
var_2 = 30
z_11 = 21
```

#### Test Set 3 Output (expected; additional)
```
x_1 = -7
y_2 = 2
```

#### Test Set 4 Output (expected; additional)
```
q_1 = 25
r_2 = 3
```

## 3. User Documentation

### 3.1 How to Run the Program

This project contains two programs:
- `consumer` / `consumer.exe`
- `producer` / `producer.exe`

Run them in this order (from the project root):
1. Consumer (encode request)
2. Producer (compute result)
3. Consumer (decode result)

**macOS / Linux**
```sh
make
bin/unix/consumer
bin/unix/producer
bin/unix/consumer
```

**Windows**
```bat
make
bin\win\consumer.exe
bin\win\producer.exe
bin\win\consumer.exe
```

Final readable results are written to: `output/project1Result.done`.

### 3.2 Parameters (Optional)

**Consumer**

`consumer [inputText] [outputBin] [inputResultOutf] [outputDone]`

Defaults:
- `input/project1Text.inpf`
- `output/project1Bin.binf`
- `output/project1Result.outf`
- `output/project1Result.done`

**Producer**

`producer [inputBin] [outputResultOutf]`

Defaults:
- `output/project1Bin.binf`
- `output/project1Result.outf`

