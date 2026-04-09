#pragma once
// ============================================================
//  algorithms/Knapsack.h
//  0/1 Knapsack via bottom-up DP.
//  Weight is scaled x10 internally to handle 0.5 kg steps.
// ============================================================
#include <vector>
#include "../models/Order.h"

// Splits `orders` into:
//   loaded   - best profit subset that fits in `capacity` kg
//   deferred - remaining orders for the next trip
void runKnapsack(const std::vector<Order>& orders,
                 double                    capacity,
                 std::vector<Order>&       loaded,
                 std::vector<Order>&       deferred);