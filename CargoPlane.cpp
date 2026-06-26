#include "CargoPlane.h"

CargoPlane::CargoPlane(int id, std::string model, double tonnage)
    : Aircraft(id, std::move(model)), tonnage(tonnage) {}

double CargoPlane::calculateAirportTax(double /*totalTicketRevenue*/) const {
    // Cargo tax is flat per ton of capacity, independent of how full the flight was.
    return tonnage * 15.0;
}

std::unique_ptr<Aircraft> CargoPlane::clone(int newId) const {
    auto copy = std::make_unique<CargoPlane>(newId, model, tonnage);
    copy->health = health;
    return copy;
}
