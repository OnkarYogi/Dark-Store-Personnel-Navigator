#include "TSP.h"
#include <algorithm>
#include <limits>

// ── Nearest Neighbour ─────────────────────────────────────────
// Start at hub, always go to the closest unvisited node next
std::vector<int> TSP::nearestNeighbour(
    const std::vector<std::vector<double>>& dist, int startIdx)
{
    int n = (int)dist.size();
    double INF = std::numeric_limits<double>::infinity();

    std::vector<bool> visited(n, false);
    std::vector<int> tour;

    int current = startIdx;
    tour.push_back(current);
    visited[current] = true;

    for (int step = 1; step < n; step++) {
        double bestDist = INF;
        int bestNext = -1;

        for (int j = 0; j < n; j++) {
            if (!visited[j] && dist[current][j] < bestDist) {
                bestDist = dist[current][j];
                bestNext = j;
            }
        }

        if (bestNext == -1) break; // safety check
        tour.push_back(bestNext);
        visited[bestNext] = true;
        current = bestNext;
    }

    return tour;
}

// ── Circuit Distance ──────────────────────────────────────────
double TSP::circuitDist(const std::vector<int>& tour,
                         const std::vector<std::vector<double>>& dist)
{
    double total = 0.0;
    int n = (int)tour.size();
    for (int i = 0; i < n - 1; i++)
        total += dist[tour[i]][tour[i + 1]];
    total += dist[tour[n - 1]][tour[0]]; // return to start
    return total;
}

// ── 2-opt Improvement ─────────────────────────────────────────
// Try reversing every possible segment; keep it if it's shorter
void TSP::twoOpt(std::vector<int>& tour,
                  const std::vector<std::vector<double>>& dist)
{
    int n = (int)tour.size();
    bool improved = true;

    while (improved) {
        improved = false;
        for (int i = 0; i < n - 1; i++) {
            for (int j = i + 2; j < n; j++) {
                if (i == 0 && j == n - 1) continue;

                int a = tour[i],     b = tour[i + 1];
                int c = tour[j],     d = tour[(j + 1) % n];

                double before = dist[a][b] + dist[c][d];
                double after  = dist[a][c] + dist[b][d];

                if (after < before - 1e-9) {
                    std::reverse(tour.begin() + i + 1,
                                 tour.begin() + j + 1);
                    improved = true;
                }
            }
        }
    }
}

// ── Main Solve Function ───────────────────────────────────────
TSPResult TSP::solve(const std::vector<std::vector<double>>& dist,
                      int startIdx)
{
    TSPResult result;

    if ((int)dist.size() <= 1) {
        result.tour = {startIdx, startIdx};
        result.totalDist = 0.0;
        return result;
    }

    // Step 1: Build initial tour using Nearest Neighbour
    std::vector<int> tour = nearestNeighbour(dist, startIdx);

    // Step 2: Improve it using 2-opt
    twoOpt(tour, dist);

    // Record final distance and close the circuit
    result.totalDist = circuitDist(tour, dist);
    tour.push_back(tour[0]); // add return to hub
    result.tour = tour;

    return result;
}