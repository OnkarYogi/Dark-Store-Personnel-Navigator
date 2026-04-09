// ============================================================
//  data/CityData.cpp
//  Builds weighted undirected graphs for each city.
//  Edge weights = approximate road distances (km).
// ============================================================
#include "CityData.h"

// Helper: add undirected edge
static void addEdge(Graph& g, int u, int v, double w) {
    g.adjList[u].push_back({v, w});
    g.adjList[v].push_back({u, w});
}

// ============================================================
//  PUNE – source = node 4 (Shivajinagar)
// ============================================================
Graph buildPune() {
    Graph g;
    g.cityName   = "Pune";
    g.numNodes   = 10;
    g.sourceNode = 4;
    g.nodeNames  = {
        "Kothrud",        // 0
        "Hinjewadi",      // 1
        "Baner",          // 2
        "Aundh",          // 3
        "Shivajinagar",   // 4  SOURCE
        "Koregaon Park",  // 5
        "Hadapsar",       // 6
        "Kondhwa",        // 7
        "Katraj",         // 8
        "Swargate"        // 9
    };
    g.adjList.resize(g.numNodes);

    addEdge(g, 0, 2, 4.0);
    addEdge(g, 0, 3, 5.0);
    addEdge(g, 0, 4, 6.0);
    addEdge(g, 1, 2, 3.5);
    addEdge(g, 2, 3, 2.5);
    addEdge(g, 2, 4, 5.0);
    addEdge(g, 3, 4, 4.0);
    addEdge(g, 4, 5, 3.0);
    addEdge(g, 4, 9, 4.5);
    addEdge(g, 5, 6, 6.0);
    addEdge(g, 6, 7, 5.5);
    addEdge(g, 7, 8, 4.0);
    addEdge(g, 8, 9, 3.5);
    addEdge(g, 9, 4, 4.5);
    addEdge(g, 5, 7, 7.0);
    return g;
}

// ============================================================
//  MUMBAI – source = node 4 (Dadar)
// ============================================================
Graph buildMumbai() {
    Graph g;
    g.cityName   = "Mumbai";
    g.numNodes   = 10;
    g.sourceNode = 4;
    g.nodeNames  = {
        "Borivali",     // 0
        "Andheri",      // 1
        "Bandra",       // 2
        "Worli",        // 3
        "Dadar",        // 4  SOURCE
        "Kurla",        // 5
        "Ghatkopar",    // 6
        "Thane",        // 7
        "Navi Mumbai",  // 8
        "Colaba"        // 9
    };
    g.adjList.resize(g.numNodes);

    addEdge(g, 0, 1,  8.0);
    addEdge(g, 1, 2,  7.0);
    addEdge(g, 2, 3,  5.5);
    addEdge(g, 3, 4,  4.0);
    addEdge(g, 4, 5,  6.0);
    addEdge(g, 4, 9,  9.0);
    addEdge(g, 5, 6,  4.5);
    addEdge(g, 6, 7,  8.0);
    addEdge(g, 7, 8,  7.5);
    addEdge(g, 8, 5,  9.0);
    addEdge(g, 1, 5,  6.5);
    addEdge(g, 2, 4,  6.0);
    addEdge(g, 3, 9,  7.0);
    addEdge(g, 0, 7, 15.0);
    addEdge(g, 6, 8, 10.0);
    return g;
}

// ============================================================
//  DELHI – source = node 4 (Connaught Place)
// ============================================================
Graph buildDelhi() {
    Graph g;
    g.cityName   = "Delhi";
    g.numNodes   = 10;
    g.sourceNode = 4;
    g.nodeNames  = {
        "Dwarka",           // 0
        "Janakpuri",        // 1
        "Rajouri Garden",   // 2
        "Karol Bagh",       // 3
        "Connaught Place",  // 4  SOURCE
        "Lajpat Nagar",     // 5
        "Saket",            // 6
        "Noida Sec 18",     // 7
        "Rohini",           // 8
        "Pitampura"         // 9
    };
    g.adjList.resize(g.numNodes);

    addEdge(g, 0, 1,  6.0);
    addEdge(g, 1, 2,  5.0);
    addEdge(g, 2, 3,  4.5);
    addEdge(g, 3, 4,  3.5);
    addEdge(g, 4, 5,  5.0);
    addEdge(g, 5, 6,  4.0);
    addEdge(g, 4, 7, 12.0);
    addEdge(g, 7, 5,  9.0);
    addEdge(g, 4, 8, 14.0);
    addEdge(g, 8, 9,  5.0);
    addEdge(g, 9, 3,  8.0);
    addEdge(g, 0, 4, 14.0);
    addEdge(g, 6, 7, 11.0);
    addEdge(g, 2, 4,  7.0);
    addEdge(g, 1, 3,  7.5);
    return g;
}

// ============================================================
//  CHENNAI – source = node 4 (Anna Nagar)
// ============================================================
Graph buildChennai() {
    Graph g;
    g.cityName   = "Chennai";
    g.numNodes   = 10;
    g.sourceNode = 4;
    g.nodeNames  = {
        "Ambattur",   // 0
        "Mogappair",  // 1
        "Adyar",      // 2
        "T. Nagar",   // 3
        "Anna Nagar", // 4  SOURCE
        "Velachery",  // 5
        "Tambaram",   // 6
        "Chromepet",  // 7
        "Porur",      // 8
        "Perambur"    // 9
    };
    g.adjList.resize(g.numNodes);

    addEdge(g, 0, 1, 4.0);
    addEdge(g, 1, 4, 5.0);
    addEdge(g, 4, 3, 4.5);
    addEdge(g, 3, 2, 5.5);
    addEdge(g, 3, 5, 6.0);
    addEdge(g, 5, 6, 7.0);
    addEdge(g, 6, 7, 4.5);
    addEdge(g, 7, 8, 9.0);
    addEdge(g, 8, 4, 8.0);
    addEdge(g, 0, 9, 6.0);
    addEdge(g, 9, 4, 7.5);
    addEdge(g, 4, 2, 9.0);
    addEdge(g, 2, 5, 4.0);
    addEdge(g, 8, 1, 7.0);
    addEdge(g, 0, 4, 6.5);
    return g;
}