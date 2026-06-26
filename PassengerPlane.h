#pragma once
#include "Aircraft.h"

class PassengerPlane : public Aircraft {
public:
    PassengerPlane(int id, std::string model, int capacity);

    int getCapacity() const { return capacity; }

    double requiredRunwayLength() const override { return 2000.0; }
    double healthLossPerFlight() const override { return 35.0; }
    double calculateAirportTax(double totalTicketRevenue) const override;
    AircraftCategory getCategory() const override { return AircraftCategory::PassengerCategory; }
    std::string typeName() const override { return "PassengerPlane"; }
    std::unique_ptr<Aircraft> clone(int newId) const override;

private:
    int capacity;
};
