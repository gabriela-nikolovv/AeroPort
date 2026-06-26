#pragma once
#include <memory>
#include <string>

enum class AircraftCategory { PassengerCategory, CargoCategory, PrivateCategory };

// DEFENSE NOTE: Aircraft is the abstract base for the PassengerPlane/CargoPlane/PrivateJet
// hierarchy (is-a relationship). Pure virtual functions here (requiredRunwayLength,
// healthLossPerFlight, calculateAirportTax, getCategory, clone) make this an abstract
// class -- every concrete aircraft type must define its own flight rules, which is the
// polymorphism the assignment is testing. getCategory() lets airport-report bucket tax
// revenue by aircraft type WITHOUT dynamic_cast, as required.
class Aircraft {
public:
    Aircraft(int id, std::string model);
    virtual ~Aircraft() = default;

    int getId() const { return id; }
    const std::string& getModel() const { return model; }
    double getHealth() const { return health; }

    bool canFly() const { return health > 20.0; }
    void applyFlightDamage() { health -= healthLossPerFlight(); if (health < 0) health = 0; }
    void repairFully() { health = 100.0; }
    void setHealth(double value) { health = value; }

    virtual double requiredRunwayLength() const = 0;
    virtual bool requiresHeavyDuty() const { return false; }
    virtual bool requiresVipTerminal() const { return false; }
    virtual double healthLossPerFlight() const = 0;
    virtual double calculateAirportTax(double totalTicketRevenue) const = 0;
    virtual AircraftCategory getCategory() const = 0;
    virtual std::string typeName() const = 0;
    virtual std::unique_ptr<Aircraft> clone(int newId) const = 0;

    virtual std::string describe() const;

protected:
    int id;
    std::string model;
    double health = 100.0;
};
