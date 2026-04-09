#include "CityData.h"

// ── PUNE ──────────────────────────────────────────────────────
// Source = Node 4 (Shivajinagar) - the central dark store hub
Graph buildPune() {
    Graph g;
    g.cityName   = "Pune";
    g.sourceNode = 4;
    g.nodeNames  = {
        "Kothrud",       // 0
        "Hinjewadi",     // 1
        "Baner",         // 2
        "Aundh",         // 3
        "Shivajinagar",  // 4  <-- HUB
        "Koregaon Park", // 5
        "Hadapsar",      // 6
        "Kondhwa",       // 7
        "Katraj",        // 8
        "Swargate"       // 9
    };
    g.init(10);

    g.addEdge(0, 2, 4.0);
    g.addEdge(0, 3, 5.0);
    g.addEdge(0, 4, 6.0);
    g.addEdge(1, 2, 3.5);
    g.addEdge(2, 3, 2.5);
    g.addEdge(2, 4, 5.0);
    g.addEdge(3, 4, 4.0);
    g.addEdge(4, 5, 3.0);
    g.addEdge(4, 9, 4.5);
    g.addEdge(5, 6, 6.0);
    g.addEdge(6, 7, 5.5);
    g.addEdge(7, 8, 4.0);
    g.addEdge(8, 9, 3.5);
    g.addEdge(9, 4, 4.5);
    g.addEdge(5, 7, 7.0);

    return g;
}

// ── MUMBAI ────────────────────────────────────────────────────
// Source = Node 4 (Dadar) - the central dark store hub
Graph buildMumbai() {
    Graph g;
    g.cityName   = "Mumbai";
    g.sourceNode = 4;
    g.nodeNames  = {
        "Borivali",    // 0
        "Andheri",     // 1
        "Bandra",      // 2
        "Worli",       // 3
        "Dadar",       // 4  <-- HUB
        "Kurla",       // 5
        "Ghatkopar",   // 6
        "Thane",       // 7
        "Navi Mumbai", // 8
        "Colaba"       // 9
    };
    g.init(10);

    g.addEdge(0, 1,  8.0);
    g.addEdge(1, 2,  7.0);
    g.addEdge(2, 3,  5.5);
    g.addEdge(3, 4,  4.0);
    g.addEdge(4, 5,  6.0);
    g.addEdge(4, 9,  9.0);
    g.addEdge(5, 6,  4.5);
    g.addEdge(6, 7,  8.0);
    g.addEdge(7, 8,  7.5);
    g.addEdge(8, 5,  9.0);
    g.addEdge(1, 5,  6.5);
    g.addEdge(2, 4,  6.0);
    g.addEdge(3, 9,  7.0);
    g.addEdge(0, 7, 15.0);
    g.addEdge(6, 8, 10.0);

    return g;
}

// ── DELHI ─────────────────────────────────────────────────────
// Source = Node 4 (Connaught Place) - the central dark store hub
Graph buildDelhi() {
    Graph g;
    g.cityName   = "Delhi";
    g.sourceNode = 4;
    g.nodeNames  = {
        "Dwarka",          // 0
        "Janakpuri",       // 1
        "Rajouri Garden",  // 2
        "Karol Bagh",      // 3
        "Connaught Place", // 4  <-- HUB
        "Lajpat Nagar",    // 5
        "Saket",           // 6
        "Noida Sec 18",    // 7
        "Rohini",          // 8
        "Pitampura"        // 9
    };
    g.init(10);

    g.addEdge(0, 1,  6.0);
    g.addEdge(1, 2,  5.0);
    g.addEdge(2, 3,  4.5);
    g.addEdge(3, 4,  3.5);
    g.addEdge(4, 5,  5.0);
    g.addEdge(5, 6,  4.0);
    g.addEdge(4, 7, 12.0);
    g.addEdge(7, 5,  9.0);
    g.addEdge(4, 8, 14.0);
    g.addEdge(8, 9,  5.0);
    g.addEdge(9, 3,  8.0);
    g.addEdge(0, 4, 14.0);
    g.addEdge(6, 7, 11.0);
    g.addEdge(2, 4,  7.0);
    g.addEdge(1, 3,  7.5);

    return g;
}

// ── CHENNAI ───────────────────────────────────────────────────
// Source = Node 4 (Anna Nagar) - the central dark store hub
Graph buildChennai() {
    Graph g;
    g.cityName   = "Chennai";
    g.sourceNode = 4;
    g.nodeNames  = {
        "Ambattur",   // 0
        "Mogappair",  // 1
        "Adyar",      // 2
        "T. Nagar",   // 3
        "Anna Nagar", // 4  <-- HUB
        "Velachery",  // 5
        "Tambaram",   // 6
        "Chromepet",  // 7
        "Porur",      // 8
        "Perambur"    // 9
    };
    g.init(10);

    g.addEdge(0, 1, 4.0);
    g.addEdge(1, 4, 5.0);
    g.addEdge(4, 3, 4.5);
    g.addEdge(3, 2, 5.5);
    g.addEdge(3, 5, 6.0);
    g.addEdge(5, 6, 7.0);
    g.addEdge(6, 7, 4.5);
    g.addEdge(7, 8, 9.0);
    g.addEdge(8, 4, 8.0);
    g.addEdge(0, 9, 6.0);
    g.addEdge(9, 4, 7.5);
    g.addEdge(4, 2, 9.0);
    g.addEdge(2, 5, 4.0);
    g.addEdge(8, 1, 7.0);
    g.addEdge(0, 4, 6.5);

    return g;
}