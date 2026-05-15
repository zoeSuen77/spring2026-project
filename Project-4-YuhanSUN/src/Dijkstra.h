#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "Graph.h"
#include "mypq.h"
#include <vector>
#include <limits>
#include <utility>
#include <functional>

struct DijkstraResult {
    std::vector<double> distance;
    std::vector<int> parent;
};

class Dijkstra {
public:
    static DijkstraResult run(const Graph& graph, int source) {
        int n = graph.size();
        DijkstraResult result;
        result.distance.assign(n, std::numeric_limits<double>::infinity());
        result.parent.assign(n, -1);

        using NodePair = std::pair<double, int>;
        PriorityQueue<NodePair, std::greater<NodePair>> pq;

        result.distance[source] = 0.0;
        pq.push({0.0, source});

        std::vector<bool> visited(n, false);

        while (!pq.empty()) {
            auto [dist, u] = pq.pop();
            if (visited[u]) {
                continue;
            }
            visited[u] = true;

            for (const auto& edge : graph.neighbors(u)) {
                int v = edge.dest;
                double w = edge.weight;
                if (dist + w < result.distance[v]) {
                    result.distance[v] = dist + w;
                    result.parent[v] = u;
                    pq.push({result.distance[v], v});
                }
            }
        }

        return result;
    }
};

#endif // DIJKSTRA_H
