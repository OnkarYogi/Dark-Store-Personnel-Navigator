#pragma once
#include <vector>
#include <string>

// Represents one road connection between two areas
class Edge {
public:
    int to;
    double baseWeight; // distance in km

    Edge(int t, double w) {
        to = t;
        baseWeight = w;
    }
};

// Represents the entire city road network
class Graph {
public:
    std::string cityName;
    int sourceNode;   // index of the dark store hub
    int numNodes;
    std::vector<std::string> nodeNames;
    std::vector<std::vector<Edge>> adjList;

    Graph() {
        sourceNode = 0;
        numNodes = 0;
    }

    // Adds an undirected road between two nodes
    void addEdge(int u, int v, double w) {
        adjList[u].push_back(Edge(v, w));
        adjList[v].push_back(Edge(u, w));
    }

    void init(int n) {
        numNodes = n;
        adjList.resize(n);
    }
};