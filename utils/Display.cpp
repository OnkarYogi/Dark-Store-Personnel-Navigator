#include "Display.h"
#include <iostream>
#include <iomanip>

void Display::printBanner(const std::string& title) {
    std::cout << "\n==========================================\n";
    std::cout << "  " << title << "\n";
    std::cout << "==========================================\n";
}

// ── Trip Summary ─────────────────────────────────────────────
void Display::printTripSummary(const TripResult& result,
                                const std::string& vehicleName,
                                double capacity)
{
    printBanner("TRIP " + std::to_string(result.tripNumber) + " SUMMARY");
    std::cout << "Vehicle  : " << vehicleName << "\n";
    std::cout << "Capacity : " << capacity << " kg\n";

    // Loaded orders
    std::cout << "\nLOADED ORDERS\n";
    std::cout << std::string(44, '-') << "\n";
    std::cout << std::left
              << std::setw(12) << "Item"
              << std::setw(12) << "Weight(kg)"
              << std::setw(12) << "Profit(Rs)"
              << "Zone\n";
    std::cout << std::string(44, '-') << "\n";

    double totalW = 0; int totalP = 0;
    for (int i = 0; i < (int)result.loaded.size(); i++) {
        const Order& o = result.loaded[i];
        std::cout << std::left
                  << std::setw(12) << o.itemName
                  << std::setw(12) << o.weight
                  << std::setw(12) << o.profit
                  << o.nodeId << "\n";
        totalW += o.weight;
        totalP += o.profit;
    }
    std::cout << std::string(44, '-') << "\n";
    std::cout << "Total: " << totalW << " kg  |  Rs." << totalP << "\n";

    // Deferred orders
    std::cout << "\nDEFERRED ORDERS (Next Trip)\n";
    std::cout << std::string(44, '-') << "\n";
    if (result.deferred.empty()) {
        std::cout << "None. All orders go out this trip!\n";
    } else {
        std::cout << std::left
                  << std::setw(12) << "Item"
                  << std::setw(12) << "Weight(kg)"
                  << std::setw(12) << "Profit(Rs)"
                  << "Zone\n";
        std::cout << std::string(44, '-') << "\n";
        double dW = 0; int dP = 0;
        for (int i = 0; i < (int)result.deferred.size(); i++) {
            const Order& o = result.deferred[i];
            std::cout << std::left
                      << std::setw(12) << o.itemName
                      << std::setw(12) << o.weight
                      << std::setw(12) << o.profit
                      << o.nodeId << "\n";
            dW += o.weight;
            dP += o.profit;
        }
        std::cout << std::string(44, '-') << "\n";
        std::cout << "Total: " << dW << " kg  |  Rs." << dP << "\n";
    }
}

// ── Route Display ─────────────────────────────────────────────
void Display::printRoute(const TripResult& result, const Graph& city) {
    printBanner("DELIVERY ROUTE");
    std::cout << std::fixed << std::setprecision(1);

    for (int i = 0; i < (int)result.routeNodeIds.size(); i++) {
        int nodeId = result.routeNodeIds[i];
        std::cout << city.nodeNames[nodeId];
        if (i + 1 < (int)result.routeNodeIds.size())
            std::cout << "  -->  (" << result.segmentDists[i] << " km)  -->  ";
    }

    std::cout << "\n\nTotal Distance: " << result.totalDistance << " km\n";
}

// ── Cost Summary ──────────────────────────────────────────────
void Display::printCostSummary(const TripResult& result,
                                const Vehicle& vehicle)
{
    printBanner("COST SUMMARY");
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Distance    : " << result.totalDistance << " km\n";
    std::cout << "Base Rate   : Rs." << DeliveryPlanner::BASE_RATE << " / km\n";
    std::cout << "Vehicle Mult: x" << vehicle.multiplier << "\n";
    std::cout << "------------------------------------------\n";
    std::cout << "Total Cost  : Rs." << result.totalCost << "\n";
    std::cout << "==========================================\n";
}