// ============================================================
//  algorithms/TSP.cpp
//
//  Step 1 - Nearest Neighbour: greedy tour construction.
//  Step 2 - 2-opt: swap pairs of edges if it shortens the tour.
// ============================================================
#include "TSP.h"
#include <algorithm>
#include <limits>

static const double INF = std::numeric_limits<double>::infinity();

// ── Nearest Neighbour heuristic ─────────────────────────────
static std::vector<int> nearestNeighbour(
    const std::vector<std::vector<double>>& dist, int startIdx)
{
    int n = static_cast<int>(dist.size());
    std::vector<bool> visited(n, false);
    std::vector<int>  tour;
    tour.reserve(n);

    int current = startIdx;
    tour.push_back(current);
    visited[current] = true;

    for (int step = 1; step < n; ++step) {
        double bestD    = INF;
        int    bestNext = -1;
        for (int j = 0; j < n; ++j) {
            if (!visited[j] && dist[current][j] < bestD) {
                bestD    = dist[current][j];
                bestNext = j;
            }
        }
        if (bestNext == -1) break; // disconnected graph guard
        tour.push_back(bestNext);
        visited[bestNext] = true;
        current = bestNext;
    }
    return tour; // length = n, no closing element yet
}

// ── Circuit distance (includes return to start) ──────────────
static double circuitDist(const std::vector<int>& tour,
                           const std::vector<std::vector<double>>& dist)
{
    double total = 0.0;
    int    n     = static_cast<int>(tour.size());
    for (int i = 0; i < n - 1; ++i)
        total += dist[tour[i]][tour[i + 1]];
    total += dist[tour[n - 1]][tour[0]]; // closing leg
    return total;
}

// ── 2-opt improvement ────────────────────────────────────────
// For each pair of non-adjacent edges, try reversing the
// segment between them. Accept if the circuit shortens.
static void twoOpt(std::vector<int>& tour,
                   const std::vector<std::vector<double>>& dist)
{
    int  n        = static_cast<int>(tour.size());
    bool improved = true;

    while (improved) {
        improved = false;
        for (int i = 0; i < n - 1; ++i) {
            for (int j = i + 2; j < n; ++j) {
                if (i == 0 && j == n - 1) continue; // same edge, skip

                int a = tour[i],         b = tour[i + 1];
                int c = tour[j],         d = tour[(j + 1) % n];

                double removed = dist[a][b] + dist[c][d];
                double added   = dist[a][c] + dist[b][d];

                if (added < removed - 1e-9) {
                    std::reverse(tour.begin() + i + 1,
                                 tour.begin() + j + 1);
                    improved = true;
                }
            }
        }
    }
}

// ── Public entry point ───────────────────────────────────────
TSPResult solveTSP(const std::vector<std::vector<double>>& dist,
                   int startIdx)
{
    if (dist.size() <= 1) {
        return {{startIdx, startIdx}, 0.0};
    }

    std::vector<int> tour = nearestNeighbour(dist, startIdx);
    twoOpt(tour, dist);

    double total = circuitDist(tour, dist);
    tour.push_back(tour[0]); // close the circuit for display

    return {tour, total};
}