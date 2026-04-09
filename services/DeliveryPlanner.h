#pragma once
#include <vector>
#include "../models/Graph.h"
#include "../models/Vehicle.h"
#include "../models/Order.h"

// Holds everything about one delivery trip
class TripResult {
public:
    int tripNumber;
    std::vector<Order> loaded;           // orders dispatched this trip
    std::vector<Order> deferred;         // orders for next trip
    std::vector<int> routeNodeIds;       // actual graph nodes visited
    std::vector<double> segmentDists;    // distance of each hop
    double totalDistance;                // full trip in km
    double totalCost;                    // in Rs.

    TripResult() {
        tripNumber    = 1;
        totalDistance = 0.0;
        totalCost     = 0.0;
    }
};

// Runs the full pipeline for each trip:
//   Knapsack -> Dijkstra -> TSP -> TripResult
class DeliveryPlanner {
public:
    static const double BASE_RATE; // Rs. per km (base rate before multiplier)

    DeliveryPlanner(const Graph& city, const Vehicle& vehicle);

    // Plans one trip and updates orders to only hold deferred items
    TripResult planTrip(std::vector<Order>& orders, int tripNumber);

private:
    const Graph& city_;
    const Vehicle& vehicle_;

    // Build NxN distance matrix for given nodes using Dijkstra
    std::vector<std::vector<double>> buildDistMatrix(
        const std::vector<int>& nodes);

    // Get unique delivery node IDs from loaded orders
    std::vector<int> getDeliveryNodes(const std::vector<Order>& loaded);
};