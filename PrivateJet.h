#pragma once
#include "Aircraft.h"

class PrivateJet : public Aircraft {
public:
    PrivateJet(int id, std::string model);

    int getCapacity() const { return capacity; }

    double requiredRunwayLength() const override { return 1000.0; }
    bool requiresVipTerminal() const override { return true; }
    double healthLossPerFlight() const override { return 25.0; }
    double calculateAirportTax(double totalTicketRevenue) const override;
    AircraftCategory getCategory() const override { return AircraftCategory::PrivateCategory; }
    std::string typeName() const override { return "PrivateJet"; }
    std::unique_ptr<Aircraft> clone(int newId) const override;

private:
    static const int capacity = 12;
};
