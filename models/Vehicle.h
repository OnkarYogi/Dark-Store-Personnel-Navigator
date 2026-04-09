#pragma once
// ============================================================
//  models/Vehicle.h
//  Delivery vehicle – capacity and per-km cost multiplier.
// ============================================================
#include <string>

struct Vehicle {
    std::string name;
    double      capacity;    // max payload kg
    double      multiplier;  // Rs. per km multiplier
};