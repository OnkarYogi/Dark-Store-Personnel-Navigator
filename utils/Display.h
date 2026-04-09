#pragma once
// ============================================================
//  utils/Display.h
//  All console output functions. Zero business logic here.
// ============================================================
#include "../services/DeliveryPlanner.h"
#include "../models/Graph.h"

// Print the knapsack result table (loaded + deferred orders).
void printTripSummary(const TripResult& result,
                      const std::string& vehicleName,
                      double capacity);

// Print the optimised delivery route with per-hop distances.
void printRoute(const TripResult& result, const Graph& city);

// Print the final cost breakdown.
void printCostSummary(const TripResult& result,
                      const Vehicle& vehicle);

// Print a separator banner.
void printBanner(const std::string& title);