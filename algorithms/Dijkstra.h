#pragma once
#include <vector>
#include "../models/Graph.h"

// Stores the result of running Dijkstra from one source node
class DijkstraResult {
public:
    std::vector<double> dist;   // shortest distance to each node
    std::vector<int> parent;    // previous node on shortest path

    DijkstraResult() {}
};

// Runs Dijkstra's shortest path algorithm on a Graph
class Dijkstra {
public:
    // Run from a given source node
    DijkstraResult run(const Graph& g, int source);

    // Rebuild the path from src to dst using parent array
    std::vector<int> getPath(const std::vector<int>& parent, int src, int dst);
};