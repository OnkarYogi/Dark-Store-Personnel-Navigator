#pragma once
#include <vector>
#include "../models/Order.h"

// Solves the 0/1 knapsack problem using Dynamic Programming.
// Decides which orders to load now and which to defer to next trip.
class Knapsack {
public:
    // Takes all orders and vehicle capacity.
    // Fills `loaded` with best profit selection,
    // fills `deferred` with the rest.
    void solve(const std::vector<Order>& orders,
               double capacity,
               std::vector<Order>& loaded,
               std::vector<Order>& deferred);
};