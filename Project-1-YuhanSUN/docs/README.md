# Project 1 (Consumer/Producer)

This project implements the Project 1 specification:
- Consumer reads `project1Text.inpf`, encodes it using 7-bit ASCII + MSB odd parity (8 bits per char),
  and writes an ASCII bit-stream file (`0`/`1`) `project1Bin.binf`.
- Producer decodes `project1Bin.binf`, processes statements using a Binary Search Tree (BST),
  outputs sorted results by identifier name, and writes encoded output `project1Result.outf`.
- Consumer decodes `project1Result.outf` into human-readable `project1Result.done`.

## Build

From the project root:

```sh
make
```

This produces OS-native binaries under `bin/`:
- macOS/Linux: `bin/unix/consumer`, `bin/unix/producer`
- Windows: `bin/win/consumer.exe`, `bin/win/producer.exe`

## Run

From the project root:

```sh
bin/unix/consumer
bin/unix/producer
bin/unix/consumer
```

Defaults:
- input: `input/project1Text.inpf`
- outputs: `output/project1Bin.binf`, `output/project1Result.outf`, `output/project1Result.done`

You may override paths by passing arguments:
- `bin/consumer [inputText] [outputBin] [inputResultOutf] [outputDone]`
- `bin/producer [inputBin] [outputResultOutf]`

## Build Windows `.exe` on macOS/Linux (optional)

If you have MinGW cross compiler installed:

```sh
make win
```

Outputs: `bin/win/consumer.exe`, `bin/win/producer.exe`

## External Documentation

- `docs/ExternalDocumentation.md`
- `docs/Verify.md`
