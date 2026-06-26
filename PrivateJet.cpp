#include "PrivateJet.h"

PrivateJet::PrivateJet(int id, std::string model) : Aircraft(id, std::move(model)) {}

double PrivateJet::calculateAirportTax(double /*totalTicketRevenue*/) const {
    return 5000.0;
}

std::unique_ptr<Aircraft> PrivateJet::clone(int newId) const {
    auto copy = std::make_unique<PrivateJet>(newId, model);
    copy->health = health;
    return copy;
}
