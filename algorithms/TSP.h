#pragma once
#include <vector>

// Stores the result of the TSP solver
class TSPResult {
public:
    std::vector<int> tour;   // node indices in visit order (starts and ends at 0)
    double totalDist;        // total circuit distance in km

    TSPResult() {
        totalDist = 0.0;
    }
};

// Solves the Travelling Salesman Problem using:
//   Step 1 - Nearest Neighbour (greedy construction)
//   Step 2 - 2-opt (local improvement)
class TSP {
public:
    // dist is an NxN matrix, startIdx is usually 0 (the hub)
    TSPResult solve(const std::vector<std::vector<double>>& dist,
                    int startIdx = 0);

private:
    // Build initial tour greedily
    std::vector<int> nearestNeighbour(
        const std::vector<std::vector<double>>& dist, int startIdx);

    // Try to improve the tour by reversing segments
    void twoOpt(std::vector<int>& tour,
                const std::vector<std::vector<double>>& dist);

    // Calculate total distance of a circuit
    double circuitDist(const std::vector<int>& tour,
                       const std::vector<std::vector<double>>& dist);
};