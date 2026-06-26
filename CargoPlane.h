#pragma once
#include "Aircraft.h"

class CargoPlane : public Aircraft {
public:
    CargoPlane(int id, std::string model, double tonnage);

    double getTonnage() const { return tonnage; }

    double requiredRunwayLength() const override { return 3000.0; }
    bool requiresHeavyDuty() const override { return true; }
    double healthLossPerFlight() const override { return 45.0; }
    double calculateAirportTax(double totalTicketRevenue) const override;
    AircraftCategory getCategory() const override { return AircraftCategory::CargoCategory; }
    std::string typeName() const override { return "CargoPlane"; }
    std::unique_ptr<Aircraft> clone(int newId) const override;

private:
    double tonnage;
};
