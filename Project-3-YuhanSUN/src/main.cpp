#include "Graph.h"
#include "Dijkstra.h"
#include "BellmanFord.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <iomanip>
#include <limits>
#include <algorithm>

/**
 * @file main.cpp
 * @brief Main program for shortest path computation
 * @details Reads graph data, computes shortest paths using both
 *          Dijkstra and Bellman-Ford algorithms, outputs results
 */

/**
 * @brief Reconstruct path from source to destination
 * @param parent Parent array from algorithm result
 * @param dest Destination node
 * @param source Source node
 * @return Vector representing the path
 */
std::vector<int> getPath(const std::vector<int>& parent, int dest, int source) {
    std::vector<int> path;
    int current = dest;

    while (current != -1) {
        path.push_back(current);
        if (current == source) break;
        current = parent[current];
    }

    // Reverse to get source->dest order
    std::reverse(path.begin(), path.end());
    return path;
}

/**
 * @brief Convert node index to label (0->A, 1->B, etc.)
 * @param node Node index
 * @return Character label for node
 */
char nodeToLabel(int node) {
    return static_cast<char>('A' + node);
}

/**
 * @brief Print results in required format
 * @param distances Distances from algorithm result
 * @param parents Parent array from algorithm result
 * @param source Source node
 * @param numNodes Total number of nodes
 * @param output Output stream
 */
void printResults(const std::vector<double>& distances,
                  const std::vector<int>& parents,
                  int source, int numNodes,
                  std::ofstream& output) {
    for (int i = 0; i < numNodes; i++) {
        // Print distance
        if (distances[i] == std::numeric_limits<double>::infinity()) {
            output << nodeToLabel(i) << " = INF; path = < >";
        } else {
            // Format distance without trailing zeros
            std::ostringstream oss;
            oss << std::fixed << std::setprecision(1) << distances[i];
            std::string dist_str = oss.str();

            // Remove trailing zeros
            size_t dot_pos = dist_str.find('.');
            if (dot_pos != std::string::npos) {
                size_t last_nonzero = dist_str.find_last_not_of('0');
                if (last_nonzero != std::string::npos) {
                    if (dist_str[last_nonzero] == '.') {
                        dist_str = dist_str.substr(0, last_nonzero);
                    } else {
                        dist_str = dist_str.substr(0, last_nonzero + 1);
                    }
                }
            }

            output << nodeToLabel(i) << " = " << dist_str << "; path = < ";

            // Print path
            std::vector<int> path = getPath(parents, i, source);
            for (size_t j = 0; j < path.size(); j++) {
                output << nodeToLabel(path[j]);
                if (j < path.size() - 1) output << ", ";
            }
            output << " >";
        }
        output << std::endl;
    }
}

/**
 * @brief Read graph from input file
 * @param filename Input file name
 * @param graph Graph object to populate
 * @param source Reference to store source node
 * @return true if successful, false otherwise
 */
bool readGraphFromFile(const std::string& filename, Graph& graph, int& source) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file " << filename << std::endl;
        return false;
    }

    int numNodes;
    file >> numNodes;
    graph = Graph(numNodes);

    file >> source;

    int src, dest;
    double weight;
    while (file >> src >> dest >> weight) {
        graph.addEdge(src, dest, weight);
    }

    file.close();
    return true;
}

/**
 * @brief Main program entry point
 * @param argc Command line argument count
 * @param argv Command line arguments: input_file output_file
 * @return 0 on success, 1 on error
 */
int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <input_file> <output_file>" << std::endl;
        return 1;
    }

    std::string inputFile = argv[1];
    std::string outputFile = argv[2];

    // Read graph
    Graph graph(1); // Placeholder
    int source;
    if (!readGraphFromFile(inputFile, graph, source)) {
        return 1;
    }

    // Compute shortest paths using Dijkstra
    DijkstraResult dijkstraResult = Dijkstra::findShortestPaths(graph, source);

    // Compute shortest paths using Bellman-Ford
    BellmanFordResult bellmanfordResult = BellmanFord::findShortestPaths(graph, source);

    // Write results to file
    std::ofstream outfile(outputFile);
    if (!outfile.is_open()) {
        std::cerr << "Error: Cannot create output file " << outputFile << std::endl;
        return 1;
    }

    // Write Dijkstra results
    outfile << "=== Dijkstra's Algorithm ===" << std::endl;
    printResults(dijkstraResult.distance, dijkstraResult.parent, source,
                 graph.getNumNodes(), outfile);

    outfile << std::endl << "=== Bellman-Ford Algorithm ===" << std::endl;

    if (bellmanfordResult.hasNegativeCycle) {
        outfile << "Negative cycle detected!" << std::endl;
    } else {
        printResults(bellmanfordResult.distance, bellmanfordResult.parent, source,
                     graph.getNumNodes(), outfile);
    }

    outfile.close();

    std::cout << "Results written to " << outputFile << std::endl;
    return 0;
}
