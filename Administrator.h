#pragma once
#include "User.h"
#include "Aircraft.h"
#include <map>

// DEFENSE NOTE: The Administrator class itself is a normal User subclass. The
// "only one Administrator may exist" rule is enforced one level up, in
// AeroportSystem (which acts as the registry/guard), not here -- Administrator
// has no business knowing about uniqueness, that's a system-level policy.
class Administrator : public User {
public:
    Administrator(std::string name, std::string password);

    double getAirportRevenue() const { return airportRevenue; }

    void collectTaxByCategory(AircraftCategory category, double amount);
    void reverseTaxByCategory(AircraftCategory category, double amount);
    double taxFor(AircraftCategory category) const;

    void help() const override;
    void viewProfile() const override;
    std::vector<std::string> availableCommands() const override;

private:
    double airportRevenue = 0.0;
    std::map<AircraftCategory, double> taxByCategory;
};
