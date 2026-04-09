#include "Dijkstra.h"
#include <queue>
#include <limits>
#include <algorithm>

DijkstraResult Dijkstra::run(const Graph& g, int source) {
    int n = g.numNodes;
    double INF = std::numeric_limits<double>::infinity();

    DijkstraResult result;
    result.dist.assign(n, INF);
    result.parent.assign(n, -1);

    // Min-heap: stores (distance, node)
    using PairDI = std::pair<double, int>;
    std::priority_queue<PairDI, std::vector<PairDI>, std::greater<PairDI>> pq;

    result.dist[source] = 0.0;
    pq.push({0.0, source});

    while (!pq.empty()) {
        double d = pq.top().first;
        int u    = pq.top().second;
        pq.pop();

        // Skip outdated entries
        if (d > result.dist[u]) continue;

        for (int i = 0; i < (int)g.adjList[u].size(); i++) {
            const Edge& e = g.adjList[u][i];
            double newDist = result.dist[u] + e.baseWeight;

            if (newDist < result.dist[e.to]) {
                result.dist[e.to]   = newDist;
                result.parent[e.to] = u;
                pq.push({newDist, e.to});
            }
        }
    }

    return result;
}

std::vector<int> Dijkstra::getPath(const std::vector<int>& parent,
                                    int src, int dst) {
    std::vector<int> path;

    for (int v = dst; v != -1; v = parent[v]) {
        path.push_back(v);
        if (v == src) break;
    }

    if (path.empty() || path.back() != src)
        return {}; // unreachable

    std::reverse(path.begin(), path.end());
    return path;
}