// ============================================================
//  services/DeliveryPlanner.cpp
// ============================================================
#include "DeliveryPlanner.h"
#include "../algorithms/Knapsack.h"
#include "../algorithms/Dijkstra.h"
#include "../algorithms/TSP.h"
#include <algorithm>

DeliveryPlanner::DeliveryPlanner(const Graph& city, const Vehicle& vehicle)
    : city_(city), vehicle_(vehicle) {}

// ── collectDeliveryNodes ─────────────────────────────────────
std::vector<int> DeliveryPlanner::collectDeliveryNodes(
    const std::vector<Order>& loaded) const
{
    std::vector<int> nodes;
    for (const Order& o : loaded) {
        if (o.nodeId == city_.sourceNode) continue; // hub is always index 0
        bool exists = false;
        for (int n : nodes)
            if (n == o.nodeId) { exists = true; break; }
        if (!exists) nodes.push_back(o.nodeId);
    }
    return nodes;
}

// ── buildDistMatrix ──────────────────────────────────────────
// nodes[0] = sourceNode, nodes[1..] = delivery nodes.
// Runs Dijkstra once per node to fill the NxN matrix.
std::vector<std::vector<double>> DeliveryPlanner::buildDistMatrix(
    const std::vector<int>& nodes) const
{
    int k = static_cast<int>(nodes.size());
    std::vector<std::vector<double>> matrix(k, std::vector<double>(k, 0.0));

    for (int i = 0; i < k; ++i) {
        DijkstraResult dr = dijkstra(city_, nodes[i]);
        for (int j = 0; j < k; ++j)
            matrix[i][j] = dr.dist[nodes[j]];
    }
    return matrix;
}

// ── planTrip ─────────────────────────────────────────────────
TripResult DeliveryPlanner::planTrip(std::vector<Order>& orders,
                                     int tripNumber)
{
    TripResult result;
    result.tripNumber = tripNumber;

    // ── Step 1: Knapsack ─────────────────────────────────────
    runKnapsack(orders, vehicle_.capacity, result.loaded, result.deferred);
    orders = result.deferred; // update caller's list immediately

    // ── Step 2: Collect unique delivery nodes ─────────────────
    std::vector<int> deliveryNodes = collectDeliveryNodes(result.loaded);

    // Build ordered node list: source is always index 0
    std::vector<int> nodes;
    nodes.push_back(city_.sourceNode);
    for (int n : deliveryNodes) nodes.push_back(n);

    // ── Step 3: Build pairwise distance matrix ────────────────
    std::vector<std::vector<double>> distMatrix = buildDistMatrix(nodes);

    // ── Step 4: Solve TSP ─────────────────────────────────────
    TSPResult tsp = solveTSP(distMatrix, 0);

    // ── Step 5: Map TSP indices back to graph node IDs ────────
    result.routeNodeIds.clear();
    for (int idx : tsp.tour)
        result.routeNodeIds.push_back(nodes[idx]);

    // ── Step 6: Fill segment distances ───────────────────────
    result.segmentDists.clear();
    int routeLen = static_cast<int>(result.routeNodeIds.size());
    for (int i = 0; i + 1 < routeLen; ++i) {
        // tsp.tour[i] and tsp.tour[i+1] are matrix indices
        result.segmentDists.push_back(distMatrix[tsp.tour[i]][tsp.tour[i + 1]]);
    }

    // ── Step 7: Compute cost ──────────────────────────────────
    result.totalDistance = tsp.totalDist;
    result.totalCost     = tsp.totalDist * vehicle_.multiplier * BASE_RATE;

    return result;
}