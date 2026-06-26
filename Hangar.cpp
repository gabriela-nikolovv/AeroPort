#include "Hangar.h"
#include <algorithm>

Hangar::Hangar(std::string id, int capacity, double repairFee)
    : id(std::move(id)), capacity(capacity), repairFee(repairFee) {}

void Hangar::admit(int aircraftId) {
    storedAircraftIds.push_back(aircraftId);
}

void Hangar::release(int aircraftId) {
    storedAircraftIds.erase(
        std::remove(storedAircraftIds.begin(), storedAircraftIds.end(), aircraftId),
        storedAircraftIds.end());
}

bool Hangar::contains(int aircraftId) const {
    return std::find(storedAircraftIds.begin(), storedAircraftIds.end(), aircraftId) != storedAircraftIds.end();
}
