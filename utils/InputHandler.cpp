// ============================================================
//  utils/InputHandler.cpp
// ============================================================
#include "InputHandler.h"
#include <iostream>
#include <iomanip>
#include <limits>

static const int COL = 14;

// ── City Selection ───────────────────────────────────────────
Graph selectCity()
{
    std::vector<Graph> cities = {
        buildPune(), buildMumbai(), buildDelhi(), buildChennai()
    };

    std::cout << "==========================================\n";
    std::cout << "      DARK STORE DELIVERY SYSTEM\n";
    std::cout << "==========================================\n";
    std::cout << "Select a City:\n";
    for (int i = 0; i < static_cast<int>(cities.size()); ++i)
        std::cout << "  " << i + 1 << ". " << cities[i].cityName << "\n";

    int choice;
    while (true) {
        std::cout << "Enter choice (1-4): ";
        std::cin >> choice;
        if (choice >= 1 && choice <= 4) break;
        std::cout << "Invalid. Try again.\n";
    }

    Graph selected = cities[choice - 1];
    std::cout << "\nCity       : " << selected.cityName << "\n";
    std::cout << "Dark Store : "
              << selected.nodeNames[selected.sourceNode]
              << " (Node " << selected.sourceNode << ")\n";

    std::cout << "\nAll delivery zones in " << selected.cityName << ":\n";
    for (int i = 0; i < selected.numNodes; ++i) {
        std::cout << "  [" << i << "] " << selected.nodeNames[i];
        if (i == selected.sourceNode) std::cout << "  <-- HUB";
        std::cout << "\n";
    }
    return selected;
}

// ── Vehicle Selection ────────────────────────────────────────
Vehicle selectVehicle()
{
    std::vector<Vehicle> vehicles = {
        {"Two-Wheeler", 6.0,  1.0},
        {"Tempo",       15.0, 1.5},
        {"Truck",       25.0, 2.0}
    };

    std::cout << "\n==========================================\n";
    std::cout << "           SELECT VEHICLE\n";
    std::cout << "==========================================\n";
    for (int i = 0; i < static_cast<int>(vehicles.size()); ++i) {
        std::cout << "  " << i + 1 << ". " << vehicles[i].name
                  << "  (Capacity: " << vehicles[i].capacity << " kg"
                  << ", Multiplier: x" << vehicles[i].multiplier << ")\n";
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

// ── Order Entry ──────────────────────────────────────────────
std::vector<Order> enterOrders(const Vehicle& vehicle, const Graph& city)
{
    std::vector<Order> orders;
    int itemCount = 1;
    double maxTotal = 2.0 * vehicle.capacity;

    std::cout << "\n==========================================\n";
    std::cout << "           ORDER ENTRY\n";
    std::cout << "Vehicle  : " << vehicle.name << "\n";
    std::cout << "Capacity : " << vehicle.capacity << " kg per trip\n";
    std::cout << "Max total: " << maxTotal << " kg (2 trips)\n";
    std::cout << "Enter weight = 0 to finish.\n";
    std::cout << "==========================================\n";

    while (true) {
        std::string itemName = "Item " + std::to_string(itemCount);
        std::cout << "\n-- " << itemName << " --\n";

        // Weight
        double weight;
        std::cout << "  Weight (kg) [0 to finish]: ";
        std::cin >> weight;

        if (weight == 0.0) {
            if (orders.empty()) {
                std::cout << "  [!] Enter at least one order.\n";
                continue;
            }
            break;
        }

        if (weight > vehicle.capacity) {
            std::cout << "  [!] Exceeds vehicle capacity ("
                      << vehicle.capacity << " kg). "
                      << "Consider a larger vehicle. Item skipped.\n";
            continue;
        }

        // Profit
        int profit;
        std::cout << "  Profit (Rs.): ";
        std::cin >> profit;

        // Running total check
        double runTotal = weight;
        for (const Order& o : orders) runTotal += o.weight;
        if (runTotal > maxTotal) {
            std::cout << "  [!] Adding this item brings total to "
                      << runTotal << " kg, exceeding the 2-trip limit ("
                      << maxTotal << " kg). Item skipped.\n";
            continue;
        }

        // Delivery node selection
        std::cout << "  Delivery zone for " << itemName << ":\n";
        for (int i = 0; i < city.numNodes; ++i) {
            if (i == city.sourceNode) continue; // can't deliver to hub
            std::cout << "    [" << i << "] " << city.nodeNames[i] << "\n";
        }
        int nodeId;
        while (true) {
            std::cout << "  Select node: ";
            std::cin >> nodeId;
            if (nodeId >= 0 && nodeId < city.numNodes
                    && nodeId != city.sourceNode) break;
            std::cout << "  Invalid node. Try again.\n";
        }

        orders.push_back({itemName, weight, profit, nodeId});
        itemCount++;

        // Show current list
        std::cout << "\n  Current orders:\n";
        std::cout << "  " << std::left
                  << std::setw(COL) << "Item"
                  << std::setw(COL) << "Weight"
                  << std::setw(COL) << "Profit"
                  << "Zone\n";
        double runW = 0;
        for (const Order& o : orders) {
            std::cout << "  " << std::left
                      << std::setw(COL) << o.itemName
                      << std::setw(COL) << o.weight
                      << std::setw(COL) << o.profit
                      << city.nodeNames[o.nodeId] << "\n";
            runW += o.weight;
        }
        std::cout << "  Running weight: " << runW << " kg\n";

        // Optional deletion
        std::cout << "\n  Remove an item? (Y/N): ";
        char rem;
        std::cin >> rem;
        if (rem == 'Y' || rem == 'y') {
            std::cout << "  Enter item number to remove (1-"
                      << orders.size() << "): ";
            int idx;
            std::cin >> idx;
            if (idx >= 1 && idx <= static_cast<int>(orders.size())) {
                std::cout << "  Removed: " << orders[idx - 1].itemName << "\n";
                orders.erase(orders.begin() + idx - 1);
                for (int i = 0; i < static_cast<int>(orders.size()); ++i)
                    orders[i].itemName = "Item " + std::to_string(i + 1);
                itemCount = static_cast<int>(orders.size()) + 1;
            } else {
                std::cout << "  Invalid index. Nothing removed.\n";
            }
        }
    }
    return orders;
}