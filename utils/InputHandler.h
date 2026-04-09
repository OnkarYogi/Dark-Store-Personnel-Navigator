#pragma once
#include <vector>
#include "../models/Graph.h"
#include "../models/Vehicle.h"
#include "../models/Order.h"
#include "../data/CityData.h"

// Handles all user input (cin)
// Nothing else in the project touches cin
class InputHandler {
public:
    Graph selectCity();
    Vehicle selectVehicle();
    std::vector<Order> enterOrders(const Vehicle& vehicle, const Graph& city);
};