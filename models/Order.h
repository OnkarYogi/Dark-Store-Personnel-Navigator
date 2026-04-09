#pragma once
// ============================================================
//  models/Order.h
//  A single customer delivery order.
// ============================================================
#include <string>

struct Order {
    std::string itemName;  // "Item 1", "Item 2", …
    double      weight;    // kg
    int         profit;    // Rs.
    int         nodeId;    // delivery destination (graph node index)
};