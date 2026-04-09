#pragma once
// ============================================================
//  algorithms/Dijkstra.h
//  Single-source shortest paths on a non-negative weighted graph.
// ============================================================
#include <vector>
#include "../models/Graph.h"

struct DijkstraResult {
    std::vector<double> dist;   // dist[v]   = shortest distance src -> v
    std::vector<int>    parent; // parent[v] = predecessor on shortest path
};

// Run Dijkstra from `source` on graph `g`.
DijkstraResult dijkstra(const Graph& g, int source);

// Reconstruct node sequence from src to dst using parent array.
// Returns empty vector if dst is unreachable.
std::vector<int> reconstructPath(const std::vector<int>& parent,
                                  int src, int dst);