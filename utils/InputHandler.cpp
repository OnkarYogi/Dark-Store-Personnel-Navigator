#include "InputHandler.h"
#include <iostream>
#include <iomanip>

// ── City Selection ────────────────────────────────────────────
Graph InputHandler::selectCity() {
    std::vector<Graph> cities;
    cities.push_back(buildPune());
    cities.push_back(buildMumbai());
    cities.push_back(buildDelhi());
    cities.push_back(buildChennai());

    std::cout << "==========================================\n";
    std::cout << "      DARK STORE DELIVERY SYSTEM\n";
    std::cout << "==========================================\n";
    std::cout << "Select a City:\n";
    for (int i = 0; i < (int)cities.size(); i++)
        std::cout << "  " << i + 1 << ". " << cities[i].cityName << "\n";

    int choice;
    while (true) {
        std::cout << "Enter choice (1-4): ";
        std::cin >> choice;
        if (choice >= 1 && choice <= 4) break;
        std::cout << "Invalid. Try again.\n";
    }

    Graph selected = cities[choice - 1];
    std::cout << "\nCity      : " << selected.cityName << "\n";
    std::cout << "Hub (Dark Store): "
              << selected.nodeNames[selected.sourceNode]
              << " (Node " << selected.sourceNode << ")\n";

    std::cout << "\nDelivery Zones:\n";
    for (int i = 0; i < selected.numNodes; i++) {
        std::cout << "  [" << i << "] " << selected.nodeNames[i];
        if (i == selected.sourceNode) std::cout << "  <-- HUB";
        std::cout << "\n";
    }

    return selected;
}

// ── Vehicle Selection ─────────────────────────────────────────
Vehicle InputHandler::selectVehicle() {
    std::vector<Vehicle> vehicles;
    vehicles.push_back(Vehicle("Two-Wheeler", 6.0,  1.0));
    vehicles.push_back(Vehicle("Tempo",       15.0, 1.5));
    vehicles.push_back(Vehicle("Truck",       25.0, 2.0));

    std::cout << "\n==========================================\n";
    std::cout << "          SELECT VEHICLE\n";
    std::cout << "==========================================\n";
    for (int i = 0; i < (int)vehicles.size(); i++) {
        std::cout << "  " << i + 1 << ". " << vehicles[i].name
                  << "  (Capacity: " << vehicles[i].capacity << " kg, "
                  << "Multiplier: x" << vehicles[i].multiplier << ")\n";
    }

    int choice;
    while (true) {
        std::cout << "Enter choice (1-3): ";
        std::cin >> choice;
        if (choice >= 1 && choice <= 3) break;
        std::cout << "Invalid. Try again.\n";
    }

    std::cout << "Selected: " << vehicles[choice - 1].name << "\n";
    return vehicles[choice - 1];
}

// ── Order Entry ───────────────────────────────────────────────
std::vector<Order> InputHandler::enterOrders(const Vehicle& vehicle,
                                              const Graph& city)
{
    std::vector<Order> orders;
    int itemCount = 1;
    double maxTotal = 2.0 * vehicle.capacity;

    std::cout << "\n==========================================\n";
    std::cout << "            ORDER ENTRY\n";
    std::cout << "Vehicle  : " << vehicle.name << "\n";
    std::cout << "Capacity : " << vehicle.capacity << " kg per trip\n";
    std::cout << "Max Total: " << maxTotal << " kg (across 2 trips)\n";
    std::cout << "Enter weight = 0 to stop.\n";
    std::cout << "==========================================\n";

    while (true) {
        std::string itemName = "Item " + std::to_string(itemCount);
        std::cout << "\n-- " << itemName << " --\n";

        double weight;
        std::cout << "  Weight (kg) [0 to finish]: ";
        std::cin >> weight;

        if (weight == 0.0) {
            if (orders.empty()) {
                std::cout << "  Please enter at least one order.\n";
                continue;
            }
            break;
        }

        if (weight > vehicle.capacity) {
            std::cout << "  [!] Item too heavy for this vehicle ("
                      << vehicle.capacity << " kg max). Skipped.\n";
            continue;
        }

        int profit;
        std::cout << "  Profit (Rs.): ";
        std::cin >> profit;

        // Check running total
        double runTotal = weight;
        for (int i = 0; i < (int)orders.size(); i++)
            runTotal += orders[i].weight;

        if (runTotal > maxTotal) {
            std::cout << "  [!] Total would be " << runTotal
                      << " kg, exceeds 2-trip limit of "
                      << maxTotal << " kg. Skipped.\n";
            continue;
        }

        // Choose delivery zone
        std::cout << "  Delivery zone for " << itemName << ":\n";
        for (int i = 0; i < city.numNodes; i++) {
            if (i == city.sourceNode) continue;
            std::cout << "    [" << i << "] " << city.nodeNames[i] << "\n";
        }

        int nodeId;
        while (true) {
            std::cout << "  Select zone number: ";
            std::cin >> nodeId;
            if (nodeId >= 0 && nodeId < city.numNodes
                    && nodeId != city.sourceNode) break;
            std::cout << "  Invalid. Try again.\n";
        }

        orders.push_back(Order(itemName, weight, profit, nodeId));
        itemCount++;

        // Show current list
        std::cout << "\n  Current Orders:\n";
        std::cout << "  " << std::left
                  << std::setw(10) << "Item"
                  << std::setw(10) << "Weight"
                  << std::setw(10) << "Profit"
                  << "Zone\n";
        double runW = 0;
        for (int i = 0; i < (int)orders.size(); i++) {
            std::cout << "  " << std::left
                      << std::setw(10) << orders[i].itemName
                      << std::setw(10) << orders[i].weight
                      << std::setw(10) << orders[i].profit
                      << city.nodeNames[orders[i].nodeId] << "\n";
            runW += orders[i].weight;
        }
        std::cout << "  Running Total: " << runW << " kg\n";

        // Option to remove an item
        char rem;
        std::cout << "\n  Remove an item? (Y/N): ";
        std::cin >> rem;
        if (rem == 'Y' || rem == 'y') {
            std::cout << "  Item number to remove (1 to "
                      << orders.size() << "): ";
            int idx;
            std::cin >> idx;
            if (idx >= 1 && idx <= (int)orders.size()) {
                std::cout << "  Removed: " << orders[idx - 1].itemName << "\n";
                orders.erase(orders.begin() + idx - 1);
                for (int i = 0; i < (int)orders.size(); i++)
                    orders[i].itemName = "Item " + std::to_string(i + 1);
                itemCount = (int)orders.size() + 1;
            } else {
                std::cout << "  Invalid. Nothing removed.\n";
            }
        }
    }

    return orders;
}