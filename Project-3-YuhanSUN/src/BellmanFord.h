#ifndef BELLMANFORD_H
#define BELLMANFORD_H

#include "Graph.h"
#include <limits>
#include <vector>
#include <iostream>

/**
 * @file BellmanFord.h
 * @brief Bellman-Ford's shortest path algorithm implementation
 * @details Finds shortest paths from source to all other nodes
 * Can handle negative edge weights but detects negative cycles
 */

struct BellmanFordResult {
    std::vector<double> distance;  ///< Shortest distances from source
    std::vector<int> parent;       ///< Parent node in shortest path tree
    bool hasNegativeCycle;         ///< True if negative cycle detected
};

class BellmanFord {
public:
    /**
     * @brief Find shortest paths using Bellman-Ford algorithm
     * @param graph The graph to process
     * @param source Starting node
     * @return BellmanFordResult containing distances and parent pointers
     */
    static BellmanFordResult findShortestPaths(const Graph& graph, int source) {
        int n = graph.getNumNodes();
        BellmanFordResult result;
        result.distance.assign(n, std::numeric_limits<double>::infinity());
        result.parent.assign(n, -1);
        result.hasNegativeCycle = false;

        // Initialize source distance
        result.distance[source] = 0.0;

        // Relax edges n-1 times
        for (int i = 0; i < n - 1; i++) {
            for (int u = 0; u < n; u++) {
                if (result.distance[u] == std::numeric_limits<double>::infinity()) {
                    continue;
                }

                for (const Edge& edge : graph.getAdjList(u)) {
                    int v = edge.dest;
                    double weight = edge.weight;

                    if (result.distance[u] + weight < result.distance[v]) {
                        result.distance[v] = result.distance[u] + weight;
                        result.parent[v] = u;
                    }
                }
            }
        }

        // Check for negative cycles
        for (int u = 0; u < n; u++) {
            if (result.distance[u] == std::numeric_limits<double>::infinity()) {
                continue;
            }

            for (const Edge& edge : graph.getAdjList(u)) {
                int v = edge.dest;
                double weight = edge.weight;

                if (result.distance[u] + weight < result.distance[v]) {
                    result.hasNegativeCycle = true;
                    return result;
                }
            }
        }

        return result;
    }
};

#endif // BELLMANFORD_H
