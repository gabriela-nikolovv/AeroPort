#include "Airline.h"

Airline::Airline(std::string name, double initialCapital) : name(std::move(name)), balance(initialCapital) {}

bool Airline::withdraw(double amount) {
    if (amount > balance) return false;
    balance -= amount;
    return true;
}

void Airline::addAircraft(std::unique_ptr<Aircraft> aircraft) {
    fleet.push_back(std::move(aircraft));
}

Aircraft* Airline::findAircraft(int aircraftId) const {
    for (const auto& plane : fleet) {
        if (plane->getId() == aircraftId) return plane.get();
    }
    return nullptr;
}
