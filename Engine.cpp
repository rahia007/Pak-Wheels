#include "Engine.h"

#include <iostream>

Engine::Engine(std::string sn, std::string ft, int hp, float cap)
    : serialNumber(sn), fuelType(ft), horsepower(hp), capacity(cap) {}

bool Engine::operator==(const Engine& other) const {
    return horsepower == other.horsepower && capacity == other.capacity;
}

Engine Engine::operator+(const Engine& other) const {
    return Engine(serialNumber + "_TUNED", fuelType,
                  horsepower + other.horsepower, capacity);
}

void Engine::displaySpecs() const {
    std::cout << "Engine: " << fuelType << ", " << capacity << "L, "
              << horsepower << "HP" << std::endl;
}

#include "Engine.h"
