#include "DeliveryPlanner.h"
#include "../algorithms/Knapsack.h"
#include "../algorithms/Dijkstra.h"
#include "../algorithms/TSP.h"

const double DeliveryPlanner::BASE_RATE = 10.0; // Rs. per km

DeliveryPlanner::DeliveryPlanner(const Graph& city, const Vehicle& vehicle)
    : city_(city), vehicle_(vehicle) {}

// ── Get unique delivery nodes ─────────────────────────────────
std::vector<int> DeliveryPlanner::getDeliveryNodes(
    const std::vector<Order>& loaded)
{
    std::vector<int> nodes;
    for (int i = 0; i < (int)loaded.size(); i++) {
        int id = loaded[i].nodeId;
        if (id == city_.sourceNode) continue;

        bool found = false;
        for (int j = 0; j < (int)nodes.size(); j++) {
            if (nodes[j] == id) { found = true; break; }
        }
        if (!found) nodes.push_back(id);
    }
    return nodes;
}

// ── Build pairwise distance matrix ───────────────────────────
// nodes[0] is always the hub; nodes[1..] are delivery stops
std::vector<std::vector<double>> DeliveryPlanner::buildDistMatrix(
    const std::vector<int>& nodes)
{
    int k = (int)nodes.size();
    std::vector<std::vector<double>> matrix(k, std::vector<double>(k, 0.0));

    Dijkstra dijk;
    for (int i = 0; i < k; i++) {
        DijkstraResult dr = dijk.run(city_, nodes[i]);
        for (int j = 0; j < k; j++)
            matrix[i][j] = dr.dist[nodes[j]];
    }
    return matrix;
}

// ── Plan one full trip ────────────────────────────────────────
TripResult DeliveryPlanner::planTrip(std::vector<Order>& orders,
                                      int tripNumber)
{
    TripResult result;
    result.tripNumber = tripNumber;

    // Step 1: Knapsack – decide which orders go this trip
    Knapsack knap;
    knap.solve(orders, vehicle_.capacity, result.loaded, result.deferred);
    orders = result.deferred;

    // Step 2: Collect unique delivery node IDs
    std::vector<int> deliveryNodes = getDeliveryNodes(result.loaded);

    // Build node list: hub first, then delivery stops
    std::vector<int> nodes;
    nodes.push_back(city_.sourceNode);
    for (int i = 0; i < (int)deliveryNodes.size(); i++)
        nodes.push_back(deliveryNodes[i]);

    // Step 3: Build shortest-path distance matrix
    std::vector<std::vector<double>> distMatrix = buildDistMatrix(nodes);

    // Step 4: Solve TSP to find best visit order
    TSP tsp;
    TSPResult tspRes = tsp.solve(distMatrix, 0);

    // Step 5: Convert TSP matrix indices back to real graph node IDs
    result.routeNodeIds.clear();
    for (int i = 0; i < (int)tspRes.tour.size(); i++)
        result.routeNodeIds.push_back(nodes[tspRes.tour[i]]);

    // Step 6: Fill per-hop distances
    result.segmentDists.clear();
    for (int i = 0; i + 1 < (int)tspRes.tour.size(); i++)
        result.segmentDists.push_back(
            distMatrix[tspRes.tour[i]][tspRes.tour[i + 1]]);

    // Step 7: Compute totals
    result.totalDistance = tspRes.totalDist;
    result.totalCost = tspRes.totalDist * vehicle_.multiplier * BASE_RATE;

    return result;
}