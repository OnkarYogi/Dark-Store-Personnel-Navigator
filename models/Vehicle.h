#pragma once
#include <string>

// Represents a delivery vehicle with its properties
class Vehicle {
public:
    std::string name;
    double capacity;    // max weight it can carry in kg
    double multiplier;  // cost multiplier (affects delivery cost)

    Vehicle() {
        capacity = 0.0;
        multiplier = 1.0;
    }

    Vehicle(std::string n, double cap, double mult) {
        name = n;
        capacity = cap;
        multiplier = mult;
    }
};