#pragma once
// ============================================================
//  services/DeliveryPlanner.h
//  Orchestrates: Knapsack -> Dijkstra -> TSP -> TripResult
// ============================================================
#include <vector>
#include "../models/Graph.h"
#include "../models/Vehicle.h"
#include "../models/Order.h"

struct TripResult {
    int                 tripNumber;
    std::vector<Order>  loaded;          // dispatched this trip
    std::vector<Order>  deferred;        // pushed to next trip

    // Route as actual graph node IDs, first == last == sourceNode
    std::vector<int>    routeNodeIds;
    // Distance of each hop: segmentDists[i] = dist(route[i] -> route[i+1])
    std::vector<double> segmentDists;

    double totalDistance; // km, full circuit
    double totalCost;     // Rs.
};

class DeliveryPlanner {
public:
    static constexpr double BASE_RATE = 10.0; // Rs. per km before multiplier

    DeliveryPlanner(const Graph& city, const Vehicle& vehicle);

    // Plan one trip. `orders` is modified in-place:
    // after the call it contains only the deferred orders.
    TripResult planTrip(std::vector<Order>& orders, int tripNumber);

private:
    const Graph&   city_;
    const Vehicle& vehicle_;

    // Run Dijkstra from every node in `nodes` and build
    // the NxN pairwise shortest-distance matrix.
    std::vector<std::vector<double>> buildDistMatrix(
        const std::vector<int>& nodes) const;

    // Collect unique delivery node IDs from loaded orders,
    // excluding sourceNode (always position 0 in the matrix).
    std::vector<int> collectDeliveryNodes(
        const std::vector<Order>& loaded) const;
};