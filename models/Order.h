#pragma once
#include <string>

// Represents one customer delivery order
class Order {
public:
    std::string itemName;
    double weight;   // in kg
    int profit;      // in Rs.
    int nodeId;      // which area this order is delivered to

    Order() {
        weight = 0.0;
        profit = 0;
        nodeId = 0;
    }

    Order(std::string name, double w, int p, int node) {
        itemName = name;
        weight = w;
        profit = p;
        nodeId = node;
    }
};