#ifndef GRAPH_H
#define GRAPH_H

#include <vector>

/**
 * @file Graph.h
 * @brief A simple directed weighted graph representation.
 */

struct Edge {
    int dest;
    double weight;
    Edge(int d, double w) : dest(d), weight(w) {}
};

class Graph {
private:
    int numNodes;
    std::vector<std::vector<Edge>> adjList;

public:
    explicit Graph(int n = 0) : numNodes(n), adjList(n) {}

    void addEdge(int src, int dest, double weight) {
        if (src < 0 || src >= numNodes || dest < 0 || dest >= numNodes) {
            return;
        }
        adjList[src].emplace_back(dest, weight);
    }

    int size() const {
        return numNodes;
    }

    const std::vector<Edge>& neighbors(int node) const {
        return adjList[node];
    }
};

#endif // GRAPH_H
