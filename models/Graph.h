#pragma once
// ============================================================
//  models/Graph.h
//  Weighted undirected graph stored as adjacency list.
//  Shared by Dijkstra, TSP, and DeliveryPlanner.
// ============================================================
#include <vector>
#include <string>

// A single directed half-edge (graph is undirected, so
// both directions are stored in adjList).
struct Edge {
    int    to;
    double baseWeight;  // km
};

struct Graph {
    std::string                    cityName;
    int                            sourceNode;   // dark-store hub index
    int                            numNodes;
    std::vector<std::string>       nodeNames;
    std::vector<std::vector<Edge>> adjList;
};