# Project 4 External Documentation

## Title Page
- Project: Programming Assignment 4
- Course: ICSI 403 - Design and Analysis of Algorithms
- Author: Yuhan SUN
- Semester: Spring 2026

## Table of Contents
1. Overview
2. System Documentation
   1. Data Flow Diagram
   2. Routine Descriptions
   3. Implementation Details
3. Test Documentation
   1. Test Strategy
   2. Test Results
4. User Documentation

## 1. Overview
This program reads a directed weighted graph from a text file and computes shortest paths from a given source node using both Dijkstra's and Bellman-Ford algorithms.

## 2. System Documentation

### 2.1 Data Flow Diagram
1. Read input file
2. Parse node count, source node, and edges
3. Build directed graph adjacency list
4. Run Dijkstra algorithm
5. Run Bellman-Ford algorithm
6. Write results to output file

### 2.2 Routine Descriptions
- `main`: Entry point, reads arguments, executes algorithms, writes output.
- `readGraph`: Loads graph data from file and validates nodes.
- `printDistances`: Formats and writes shortest path results.
- `reconstructPath`: Backtracks parent pointers to rebuild each path.
- `Dijkstra::run`: Computes shortest paths using a priority queue.
- `BellmanFord::run`: Computes shortest paths and detects negative cycles.

### 2.3 Implementation Details
- Graph stored using `Graph` class with adjacency list.
- Priority queue implemented in `mypq.h` as a binary min-heap.
- Dijkstra uses `PriorityQueue<std::pair<double,int>>` with `std::greater` comparator.
- Bellman-Ford relaxes edges up to `n-1` times and checks negative cycles.
- Path output uses integer node IDs as provided by input data.

## 3. Test Documentation

### 3.1 Test Strategy
- Use the example input from the project specification.
- Test with a graph that includes negative edge weights but no negative cycles.
- Test with a small graph to verify all nodes and path outputs.

### 3.2 Test Results
- `test1.txt`: Example graph from project instructions.
- `test2.txt`: Graph with negative edge weights and no negative cycle.
- `test3.txt`: Simple five-node graph.

## 4. User Documentation

### 4.1 How to Run
1. Build the program:
   ```
   make
   ```
2. Run the program:
   ```
   ./bin/project4 input/test1.txt output/test1_output.txt
   ```
3. Or use:
   ```
   make test
   ```

### 4.2 Parameters
- `<input_file>`: Path to the graph input file.
- `<output_file>`: Path to the output report file.
