# Project 3 — Spreadsheet Precedence Ordering

This project implements the Lab 3 requirement from `spring2026-project3.pdf`.
The program reads spreadsheet-style algebraic expressions, constructs a precedence graph, performs a DFS-based topological sort, and prints the execution order plus evaluated results.

## Build

From the project root:

```bash
make
```

This produces the Windows executable:

```bash
bin/win/project3.exe
```

## Run

```bash
./bin/win/project3.exe input/project3-data.txt
```

Supported input formats:

1. Explicit assignment lines:
   ```txt
   A1 = C4-7
   A2 = A3+A1-C4
   A3 = 7
   C4 = 9
   ```

2. Spreadsheet rows using commas or whitespace:
   ```txt
   C4-7, , 
   A3+A1-C4, , 
   7, , 
   , , 9
   ```

## Output

The program displays:

- spreadsheet dimensions
- topological order of cells
- computed values for each cell

For the sample input, the expected topological order is `A3`, `C4`, `A1`, `A2`.
