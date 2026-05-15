#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "Graph.h"
#include "mypq.h"
#include <limits>
#include <vector>
#include <iostream>

/**
 * @file Dijkstra.h
 * @brief Dijkstra's shortest path algorithm implementation
 * @details Finds shortest paths from source to all other nodes
 */

struct DijkstraResult {
    std::vector<double> distance;  ///< Shortest distances from source
    std::vector<int> parent;       ///< Parent node in shortest path tree
};

class Dijkstra {
public:
    /**
     * @brief Find shortest paths using Dijkstra's algorithm
     * @param graph The graph to process
     * @param source Starting node
     * @return DijkstraResult containing distances and parent pointers
     */
    static DijkstraResult findShortestPaths(const Graph& graph, int source) {
        int n = graph.getNumNodes();
        DijkstraResult result;
        result.distance.assign(n, std::numeric_limits<double>::infinity());
        result.parent.assign(n, -1);

        // Priority queue: (distance, node)
        PriorityQueue<std::pair<double, int>, 
                      std::greater<std::pair<double, int>>> pq;

        result.distance[source] = 0.0;
        pq.push({0.0, source});

        std::vector<bool> visited(n, false);

        while (!pq.empty()) {
            auto [dist, u] = pq.top();
            pq.pop();

            if (visited[u]) continue;
            visited[u] = true;

            // Relax edges
            for (const Edge& edge : graph.getAdjList(u)) {
                int v = edge.dest;
                double weight = edge.weight;

                if (result.distance[u] + weight < result.distance[v]) {
                    result.distance[v] = result.distance[u] + weight;
                    result.parent[v] = u;
                    pq.push({result.distance[v], v});
                }
            }
        }

        return result;
    }
};

#endif // DIJKSTRA_H
