#pragma once
#include "../services/DeliveryPlanner.h"
#include "../models/Graph.h"
#include "../models/Vehicle.h"

// All output/display functions
// Nothing gets printed from any other file
class Display {
public:
    void printTripSummary(const TripResult& result,
                          const std::string& vehicleName,
                          double capacity);

    void printRoute(const TripResult& result, const Graph& city);

    void printCostSummary(const TripResult& result, const Vehicle& vehicle);

    void printBanner(const std::string& title);
};