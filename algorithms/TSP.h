#pragma once
// ============================================================
//  algorithms/TSP.h
//  TSP heuristic: Nearest Neighbour + 2-opt improvement.
//
//  Input : NxN distance matrix (pre-computed via Dijkstra).
//          Index 0 = source/hub. Indices 1..N-1 = deliveries.
//  Output: tour including closing return to index 0.
// ============================================================
#include <vector>

struct TSPResult {
    std::vector<int> tour;      // visit order (first == last == startIdx)
    double           totalDist; // full circuit distance in km
};

TSPResult solveTSP(const std::vector<std::vector<double>>& dist,
                   int startIdx = 0);