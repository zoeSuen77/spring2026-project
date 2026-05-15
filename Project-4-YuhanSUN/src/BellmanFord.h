#ifndef BELLMANFORD_H
#define BELLMANFORD_H

#include "Graph.h"
#include <vector>
#include <limits>

struct BellmanFordResult {
    std::vector<double> distance;
    std::vector<int> parent;
    bool hasNegativeCycle;
};

class BellmanFord {
public:
    static BellmanFordResult run(const Graph& graph, int source) {
        int n = graph.size();
        BellmanFordResult result;
        result.distance.assign(n, std::numeric_limits<double>::infinity());
        result.parent.assign(n, -1);
        result.hasNegativeCycle = false;

        result.distance[source] = 0.0;

        for (int i = 0; i < n - 1; i++) {
            bool updated = false;
            for (int u = 0; u < n; u++) {
                if (result.distance[u] == std::numeric_limits<double>::infinity()) {
                    continue;
                }
                for (const auto& edge : graph.neighbors(u)) {
                    int v = edge.dest;
                    double w = edge.weight;
                    if (result.distance[u] + w < result.distance[v]) {
                        result.distance[v] = result.distance[u] + w;
                        result.parent[v] = u;
                        updated = true;
                    }
                }
            }
            if (!updated) {
                break;
            }
        }

        for (int u = 0; u < n; u++) {
            if (result.distance[u] == std::numeric_limits<double>::infinity()) {
                continue;
            }
            for (const auto& edge : graph.neighbors(u)) {
                int v = edge.dest;
                double w = edge.weight;
                if (result.distance[u] + w < result.distance[v]) {
                    result.hasNegativeCycle = true;
                    return result;
                }
            }
        }

        return result;
    }
};

#endif // BELLMANFORD_H
