#pragma once
// ============================================================
//  utils/InputHandler.h
//  All cin / user-prompt functions. No business logic.
// ============================================================
#include <vector>
#include "../models/Graph.h"
#include "../models/Vehicle.h"
#include "../models/Order.h"
#include "../data/CityData.h"

Graph   selectCity();
Vehicle selectVehicle();

// Orders require the city graph so delivery nodes can be chosen.
std::vector<Order> enterOrders(const Vehicle& vehicle, const Graph& city);