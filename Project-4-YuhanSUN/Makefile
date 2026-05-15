CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
WIN_CXX = x86_64-w64-mingw32-g++
SRCDIR = src
BINDIR = bin
INPUTDIR = input
OUTPUTDIR = output
TARGET = $(BINDIR)/project4
WIN_TARGET = $(BINDIR)/project4.exe

SRCS = $(SRCDIR)/main.cpp
HEADERS = $(SRCDIR)/Graph.h $(SRCDIR)/Dijkstra.h $(SRCDIR)/BellmanFord.h $(SRCDIR)/mypq.h

all: $(TARGET)

$(TARGET): $(SRCS) $(HEADERS)
	@mkdir -p $(BINDIR)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS)
	@echo "Built $(TARGET)"

windows: $(WIN_TARGET)

$(WIN_TARGET): $(SRCS) $(HEADERS)
	@mkdir -p $(BINDIR)
	$(WIN_CXX) $(CXXFLAGS) -o $(WIN_TARGET) $(SRCS)
	@echo "Built $(WIN_TARGET) for Windows"

test: $(TARGET)
	@mkdir -p $(OUTPUTDIR)
	@echo "Running test1..."
	@$(TARGET) $(INPUTDIR)/test1.txt $(OUTPUTDIR)/test1_output.txt
	@cat $(OUTPUTDIR)/test1_output.txt
	@echo "\nRunning test2..."
	@$(TARGET) $(INPUTDIR)/test2.txt $(OUTPUTDIR)/test2_output.txt
	@cat $(OUTPUTDIR)/test2_output.txt
	@echo "\nRunning test3..."
	@$(TARGET) $(INPUTDIR)/test3.txt $(OUTPUTDIR)/test3_output.txt
	@cat $(OUTPUTDIR)/test3_output.txt

clean:
	rm -rf $(BINDIR) $(OUTPUTDIR)

.PHONY: all test clean
