# How To Verify The `.exe` Is Correct

This project is verified by running 4 test sets and comparing the final human-readable output file
`output/project1Result.done` against expected results.

## Quick Verify On Windows (recommended)

1. Build the Windows binaries (on Windows):

```bat
cd Project-1-YuhanSUN
make
```

Expected binaries:
- `bin\win\consumer.exe`
- `bin\win\producer.exe`

2. Run the verification script:

```powershell
cd Project-1-YuhanSUN
powershell -ExecutionPolicy Bypass -File docs\verify.ps1
```

If everything is correct, it prints `PASS` for all 4 test sets.

## Manual Verify (any OS)

For any one test set:

1. Put the test input into `input/project1Text.inpf`.
2. Run in this exact order:
   - Consumer (encode request): `consumer`
   - Producer (decode + compute + encode result): `producer`
   - Consumer (decode result): `consumer`
3. Compare `output/project1Result.done` with the expected output in `docs/expected/*.done`.

## Extra Sanity Checks (bitstream)

These should hold for encoded files:
- `output/project1Bin.binf` and `output/project1Result.outf` contain only `0`/`1` plus whitespace/newlines.
- After removing whitespace, the total number of bits is a multiple of 8.

