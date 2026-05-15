#include "Graph.h"
#include "Dijkstra.h"
#include "BellmanFord.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <limits>
#include <iomanip>
#include <algorithm>

static std::vector<int> reconstructPath(const std::vector<int>& parent, int dest, int source) {
    std::vector<int> path;
    if (dest == source) {
        return path;
    }
    int current = dest;
    while (current != -1 && current != source) {
        path.push_back(current);
        current = parent[current];
    }
    if (current == source) {
        path.push_back(source);
        std::reverse(path.begin(), path.end());
    } else {
        path.clear();
    }
    return path;
}

static void printDistances(const std::vector<double>& distance,
                           const std::vector<int>& parent,
                           int source,
                           std::ofstream& output) {
    int n = static_cast<int>(distance.size());
    for (int node = 0; node < n; node++) {
        if (distance[node] == std::numeric_limits<double>::infinity()) {
            output << node << " = INF; path = < >" << std::endl;
            continue;
        }

        output << node << " = ";
        output << std::fixed << std::setprecision(1) << distance[node];
        output << "; path = < ";

        std::vector<int> path = reconstructPath(parent, node, source);
        if (!path.empty()) {
            for (size_t i = 0; i < path.size(); i++) {
                output << path[i];
                if (i + 1 < path.size()) {
                    output << ", ";
                }
            }
        }

        output << " >" << std::endl;
    }
}

static bool readGraph(const std::string& filename, Graph& graph, int& source) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open input file " << filename << std::endl;
        return false;
    }

    int numNodes = 0;
    if (!(file >> numNodes)) {
        std::cerr << "Error: Invalid node count." << std::endl;
        return false;
    }
    if (numNodes < 0 || numNodes > 100) {
        std::cerr << "Error: Node count must be between 0 and 100." << std::endl;
        return false;
    }

    if (!(file >> source)) {
        std::cerr << "Error: Invalid source node." << std::endl;
        return false;
    }
    if (source < 0 || source >= numNodes) {
        std::cerr << "Error: Source node out of range." << std::endl;
        return false;
    }

    graph = Graph(numNodes);
    int u, v;
    double w;
    while (file >> u >> v >> w) {
        if (u < 0 || u >= numNodes || v < 0 || v >= numNodes) {
            std::cerr << "Warning: edge (" << u << ", " << v << ") ignored because node is out of range." << std::endl;
            continue;
        }
        graph.addEdge(u, v, w);
    }

    return true;
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <input_file> <output_file>" << std::endl;
        return 1;
    }

    std::string inputFile = argv[1];
    std::string outputFile = argv[2];
    Graph graph;
    int source = 0;

    if (!readGraph(inputFile, graph, source)) {
        return 1;
    }

    DijkstraResult dijkstraResult = Dijkstra::run(graph, source);
    BellmanFordResult bellmanResult = BellmanFord::run(graph, source);

    std::ofstream output(outputFile);
    if (!output.is_open()) {
        std::cerr << "Error: Cannot write to output file " << outputFile << std::endl;
        return 1;
    }

    output << "=== Dijkstra's Algorithm ===" << std::endl;
    printDistances(dijkstraResult.distance, dijkstraResult.parent, source, output);
    output << std::endl;
    output << "=== Bellman-Ford Algorithm ===" << std::endl;
    if (bellmanResult.hasNegativeCycle) {
        output << "Negative cycle detected!" << std::endl;
    } else {
        printDistances(bellmanResult.distance, bellmanResult.parent, source, output);
    }

    output.close();
    std::cout << "Output written to " << outputFile << std::endl;
    return 0;
}
