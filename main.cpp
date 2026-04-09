// ============================================================
//  main.cpp
//  Entry point only - no logic lives here.
//  Wires InputHandler, DeliveryPlanner, and Display together.
// ============================================================
#include <iostream>
#include <vector>
#include "models/Graph.h"
#include "models/Order.h"
#include "models/Vehicle.h"
#include "services/DeliveryPlanner.h"
#include "utils/InputHandler.h"
#include "utils/Display.h"

int main() {
    InputHandler input;
    Display display;

    // Get city, vehicle and orders from user
    Graph   city    = input.selectCity();
    Vehicle vehicle = input.selectVehicle();
    std::vector<Order> orders = input.enterOrders(vehicle, city);

    DeliveryPlanner planner(city, vehicle);

    // Keep running trips until all orders are dispatched
    int tripNumber = 1;
    while (!orders.empty()) {
        TripResult result = planner.planTrip(orders, tripNumber);

        display.printTripSummary(result, vehicle.name, vehicle.capacity);
        display.printRoute(result, city);
        display.printCostSummary(result, vehicle);

        if (!orders.empty()) {
            std::cout << "\n[>] " << orders.size()
                      << " order(s) deferred. Starting Trip "
                      << tripNumber + 1 << "...\n";
        }
        tripNumber++;
    }

    std::cout << "\n==========================================\n";
    std::cout << "  All orders dispatched. No pending items.\n";
    std::cout << "==========================================\n";

    return 0;
}