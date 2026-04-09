// ============================================================
//  main.cpp
//  Entry point. Ties all modules together.
//  No business logic lives here.
// ============================================================
#include <iostream>
#include <vector>

#include "models/Graph.h"
#include "models/Order.h"
#include "models/Vehicle.h"
#include "services/DeliveryPlanner.h"
#include "utils/InputHandler.h"
#include "utils/Display.h"

int main()
{
    // ── Setup ─────────────────────────────────────────────────
    Graph   city    = selectCity();
    Vehicle vehicle = selectVehicle();

    std::vector<Order> orders = enterOrders(vehicle, city);

    DeliveryPlanner planner(city, vehicle);

    // ── Trip loop ─────────────────────────────────────────────
    int tripNumber = 1;
    while (!orders.empty()) {
        TripResult result = planner.planTrip(orders, tripNumber);
        // orders is now updated in-place to contain only deferred items

        printTripSummary(result, vehicle.name, vehicle.capacity);
        printRoute(result, city);
        printCostSummary(result, vehicle);

        if (!orders.empty()) {
            std::cout << "\n[>] " << orders.size()
                      << " deferred order(s). Starting Trip "
                      << tripNumber + 1 << "...\n";
        }
        ++tripNumber;
    }

    std::cout << "\n==========================================\n";
    std::cout << "  All orders dispatched. No pending items.\n";
    std::cout << "==========================================\n";

    return 0;
}