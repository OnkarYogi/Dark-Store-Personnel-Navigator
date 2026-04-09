// ============================================================
//  algorithms/Dijkstra.cpp
//  Min-heap Dijkstra - O((V + E) log V)
// ============================================================
#include "Dijkstra.h"
#include <queue>
#include <limits>
#include <algorithm>

static const double INF = std::numeric_limits<double>::infinity();

DijkstraResult dijkstra(const Graph& g, int source)
{
    int n = g.numNodes;
    DijkstraResult res;
    res.dist.assign(n, INF);
    res.parent.assign(n, -1);

    // Min-heap: (distance, node)
    using PDD = std::pair<double, int>;
    std::priority_queue<PDD, std::vector<PDD>, std::greater<PDD>> pq;

    res.dist[source] = 0.0;
    pq.push({0.0, source});

    while (!pq.empty()) {
        double d = pq.top().first;
        int    u = pq.top().second;
        pq.pop();

        if (d > res.dist[u]) continue; // stale entry

        for (const Edge& e : g.adjList[u]) {
            double nd = res.dist[u] + e.baseWeight;
            if (nd < res.dist[e.to]) {
                res.dist[e.to]   = nd;
                res.parent[e.to] = u;
                pq.push({nd, e.to});
            }
        }
    }
    return res;
}

std::vector<int> reconstructPath(const std::vector<int>& parent,
                                  int src, int dst)
{
    std::vector<int> path;
    for (int v = dst; v != -1; v = parent[v]) {
        path.push_back(v);
        if (v == src) break;
    }
    if (path.empty() || path.back() != src) return {};
    std::reverse(path.begin(), path.end());
    return path;
}