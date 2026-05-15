 # Project 3 External Documentation

## Title
Spreadsheet precedence ordering and topological sort tool

## Table of Contents
1. Overview
2. System documentation
   1. Data flow diagram
   2. Routine descriptions
   3. Implementation details
3. Test documentation
4. User documentation

## 1. Overview
This program reads a spreadsheet-style text file containing algebraic expressions, constructs a directed acyclic graph (DAG) for cell dependencies, and produces a linear execution order using topological sort.

## 2. System documentation

### 2.1 Data flow diagram
1. Read input file
2. Parse spreadsheet cells
3. Build dependency graph
4. Run DFS-based topological sort
5. Evaluate expressions in order
6. Print results

### 2.2 Routine descriptions
- `main(...)`: Program entry point, file reading, parsing, graph construction, sorting, evaluation, output.
- `trim(...)`: Remove leading/trailing whitespace.
- `parseCellName(...)`: Convert cell labels like `A1` to a row/column index.
- `splitRow(...)`: Split a text line into spreadsheet cell values.
- `ExpressionParser`: Parse and evaluate arithmetic expressions with cell references.
- `collectDependencies(...)`: Find referenced cells inside a formula.
- `formatCellName(...)`: Convert row/column indices back to labels like `B2`.

### 2.3 Implementation details
- Data Structures:
  - `vector<vector<string>>` stores cell formulas for every spreadsheet cell.
  - `vector<vector<int>> adjacency` stores the graph edges for dependencies.
  - `vector<int> state` tracks DFS visitation state.
  - `vector<long long> values` stores evaluated numeric results.
- Algorithms:
  - Topological sort using DFS to produce a valid execution order.
  - Expression evaluation supports integers, cell references, parentheses, `+`, `-`, `*`, and `/`.
  - Explicit assignment format and grid-row format are both accepted.

## 3. Test documentation
### 3.1 How tested
- Built the project with the provided `Makefile`.
- Ran the sample input file `input/project3-data.txt`.
- Verified the produced topological ordering and evaluated values.

### 3.2 Testing outputs
Sample output for `input/project3-data.txt`:
```
Spreadsheet size: 3 columns x 4 rows
Topological order:
  A3
  C4
  A1
  A2
  A4 (empty)
  B1 (empty)
  B2 (empty)
  B3 (empty)
  B4 (empty)
  C1 (empty)
  C2 (empty)
  C3 (empty)

Evaluation results:
  A3 = 7   [7]
  C4 = 9   [9]
  A1 = 2   [C4-7]
  A2 = 0   [A3+A1-C4]
  A4 = <empty>
  B1 = <empty>
  B2 = <empty>
  B3 = <empty>
  B4 = <empty>
  C1 = <empty>
  C2 = <empty>
  C3 = <empty>
```

## 4. User documentation
### 4.1 How to run
Run the executable from the project root:
```bash
./bin/win/project3.exe input/project3-data.txt
```

### 4.2 Parameters
- `input/project3-data.txt`: The input text file containing spreadsheet expressions.
