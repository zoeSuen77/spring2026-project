#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <limits>
#include <queue>
#include <stack>
#include <iostream>
#include <iomanip>

/**
 * @file Graph.h
 * @brief Graph representation using adjacency list
 * @details Supports directed weighted graphs with up to 100 nodes
 */

struct Edge {
    int dest;      ///< Destination node
    double weight; ///< Edge weight

    Edge(int d, double w) : dest(d), weight(w) {}
};

class Graph {
private:
    int numNodes;                              ///< Number of nodes in graph
    std::vector<std::vector<Edge>> adjList;    ///< Adjacency list representation

public:
    /**
     * @brief Constructor for graph with specified number of nodes
     * @param n Number of nodes (0 to n-1)
     */
    Graph(int n) : numNodes(n), adjList(n) {}

    /**
     * @brief Add directed edge to graph
     * @param src Source node
     * @param dest Destination node
     * @param weight Edge weight
     */
    void addEdge(int src, int dest, double weight) {
        if (src >= 0 && src < numNodes && dest >= 0 && dest < numNodes) {
            adjList[src].push_back(Edge(dest, weight));
        }
    }

    /**
     * @brief Get number of nodes
     * @return Number of nodes
     */
    int getNumNodes() const {
        return numNodes;
    }

    /**
     * @brief Get adjacency list for a node
     * @param node Node index
     * @return Vector of edges from this node
     */
    const std::vector<Edge>& getAdjList(int node) const {
        return adjList[node];
    }

    /**
     * @brief Get all nodes
     * @return Vector of node indices
     */
    std::vector<int> getNodes() const {
        std::vector<int> nodes;
        for (int i = 0; i < numNodes; i++) {
            nodes.push_back(i);
        }
        return nodes;
    }
};

#endif // GRAPH_H
