// ============================================================
//  utils/Display.cpp
// ============================================================
#include "Display.h"
#include <iostream>
#include <iomanip>

static const int COL = 14; // column width for tables

void printBanner(const std::string& title) {
    std::cout << "\n==========================================\n";
    std::cout << "  " << title << "\n";
    std::cout << "==========================================\n";
}

// ── Trip Summary ─────────────────────────────────────────────
void printTripSummary(const TripResult& result,
                      const std::string& vehicleName,
                      double capacity)
{
    printBanner("TRIP " + std::to_string(result.tripNumber) + " SUMMARY");
    std::cout << "Vehicle  : " << vehicleName << "\n";
    std::cout << "Capacity : " << capacity << " kg\n";

    // Loaded orders table
    std::cout << "\nLOADED ORDERS\n";
    std::cout << std::string(42, '-') << "\n";
    std::cout << std::left
              << std::setw(COL) << "Item"
              << std::setw(COL) << "Weight (kg)"
              << "Profit (Rs.)\n";
    std::cout << std::string(42, '-') << "\n";

    double loadW = 0; int loadP = 0;
    for (const Order& o : result.loaded) {
        std::cout << std::left
                  << std::setw(COL) << o.itemName
                  << std::setw(COL) << o.weight
                  << o.profit << "\n";
        loadW += o.weight;
        loadP += o.profit;
    }
    std::cout << std::string(42, '-') << "\n";
    std::cout << "Total  ->  " << loadW << " kg   |   Rs." << loadP << "\n";

    // Deferred orders table
    std::cout << "\nDEFERRED ORDERS\n";
    std::cout << std::string(42, '-') << "\n";
    if (result.deferred.empty()) {
        std::cout << "None. All orders dispatched this trip.\n";
    } else {
        std::cout << std::left
                  << std::setw(COL) << "Item"
                  << std::setw(COL) << "Weight (kg)"
                  << "Profit (Rs.)\n";
        std::cout << std::string(42, '-') << "\n";
        double defW = 0; int defP = 0;
        for (const Order& o : result.deferred) {
            std::cout << std::left
                      << std::setw(COL) << o.itemName
                      << std::setw(COL) << o.weight
                      << o.profit << "\n";
            defW += o.weight;
            defP += o.profit;
        }
        std::cout << std::string(42, '-') << "\n";
        std::cout << "Total  ->  " << defW << " kg   |   Rs." << defP << "\n";
    }
}

// ── Route Display ────────────────────────────────────────────
void printRoute(const TripResult& result, const Graph& city)
{
    printBanner("DELIVERY ROUTE");

    const std::vector<int>&    route = result.routeNodeIds;
    const std::vector<double>& segs  = result.segmentDists;

    std::cout << std::fixed << std::setprecision(1);

    for (int i = 0; i < static_cast<int>(route.size()); ++i) {
        std::cout << city.nodeNames[route[i]];
        if (i + 1 < static_cast<int>(route.size())) {
            std::cout << "  -->  (" << segs[i] << " km)  -->  ";
        }
    }
    std::cout << "\n\n";
    std::cout << "Total Distance : " << result.totalDistance << " km\n";
}

// ── Cost Summary ─────────────────────────────────────────────
void printCostSummary(const TripResult& result, const Vehicle& vehicle)
{
    printBanner("COST SUMMARY");
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Distance      : " << result.totalDistance << " km\n";
    std::cout << "Base Rate     : Rs." << DeliveryPlanner::BASE_RATE << " / km\n";
    std::cout << "Vehicle Mult  : x" << vehicle.multiplier << "\n";
    std::cout << "------------------------------------------\n";
    std::cout << "Total Cost    : Rs." << result.totalCost << "\n";
    std::cout << "==========================================\n";
}