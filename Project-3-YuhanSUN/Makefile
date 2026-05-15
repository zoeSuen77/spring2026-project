# Makefile for Project 4: Shortest Path Algorithms
# ICSI 403 - Design and Analysis of Algorithms

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -g
SRCDIR = src
BINDIR = bin
INPUTDIR = input
OUTPUTDIR = output

# Source files
SOURCES = $(SRCDIR)/main.cpp
HEADERS = $(SRCDIR)/mypq.h $(SRCDIR)/Graph.h $(SRCDIR)/Dijkstra.h $(SRCDIR)/BellmanFord.h
EXECUTABLE = $(BINDIR)/shortestpath

# Default target
all: $(EXECUTABLE)

# Build the executable
$(EXECUTABLE): $(SOURCES) $(HEADERS)
	@mkdir -p $(BINDIR)
	$(CXX) $(CXXFLAGS) -o $(EXECUTABLE) $(SOURCES)
	@echo "Build successful: $(EXECUTABLE)"

# Run tests
test: $(EXECUTABLE)
	@mkdir -p $(OUTPUTDIR)
	@echo "Running test 1..."
	@$(EXECUTABLE) $(INPUTDIR)/test1.txt $(OUTPUTDIR)/test1_output.txt
	@echo "Test 1 output:"
	@cat $(OUTPUTDIR)/test1_output.txt
	@echo "\n================================\n"
	@echo "Running test 2..."
	@$(EXECUTABLE) $(INPUTDIR)/test2.txt $(OUTPUTDIR)/test2_output.txt
	@echo "Test 2 output:"
	@cat $(OUTPUTDIR)/test2_output.txt
	@echo "\n================================\n"
	@echo "Running test 3..."
	@$(EXECUTABLE) $(INPUTDIR)/test3.txt $(OUTPUTDIR)/test3_output.txt
	@echo "Test 3 output:"
	@cat $(OUTPUTDIR)/test3_output.txt

# Clean up build files
clean:
	rm -rf $(BINDIR)

# Clean all including outputs
cleanall: clean
	rm -rf $(OUTPUTDIR)/*.txt

# Rebuild
rebuild: clean all

.PHONY: all test clean cleanall rebuild
