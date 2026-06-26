#include "PassengerPlane.h"

PassengerPlane::PassengerPlane(int id, std::string model, int capacity)
    : Aircraft(id, std::move(model)), capacity(capacity) {}

double PassengerPlane::calculateAirportTax(double totalTicketRevenue) const {
    return totalTicketRevenue * 0.10;
}

std::unique_ptr<Aircraft> PassengerPlane::clone(int newId) const {
    auto copy = std::make_unique<PassengerPlane>(newId, model, capacity);
    copy->health = health;
    return copy;
}
