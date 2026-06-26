#include "Administrator.h"
#include <iostream>

Administrator::Administrator(std::string name, std::string password)
    : User(std::move(name), std::move(password), Role::Administrator) {}

void Administrator::collectTaxByCategory(AircraftCategory category, double amount) {
    airportRevenue += amount;
    taxByCategory[category] += amount;
}

void Administrator::reverseTaxByCategory(AircraftCategory category, double amount) {
    airportRevenue -= amount;
    taxByCategory[category] -= amount;
}

double Administrator::taxFor(AircraftCategory category) const {
    auto it = taxByCategory.find(category);
    return it == taxByCategory.end() ? 0.0 : it->second;
}

std::vector<std::string> Administrator::availableCommands() const {
    return {"build-runway", "build-hangar", "close-runway", "set-weather", "register-airline",
            "buy-aircraft", "clone-aircraft", "send-to-hangar", "schedule-flight",
            "retrieve-from-hangar", "cancel-flight", "flight-revenue", "list-fleet",
            "airport-report", "audit-airline", "view-profile", "logout", "save", "load"};
}

void Administrator::help() const {
    std::cout << "[System] Available commands for Administrator: build-runway, build-hangar, "
              << "close-runway, set-weather, register-airline, buy-aircraft, clone-aircraft, "
              << "send-to-hangar, schedule-flight, retrieve-from-hangar, cancel-flight, "
              << "flight-revenue, list-fleet, airport-report, audit-airline, view-profile, "
              << "logout, save, load\n";
}

void Administrator::viewProfile() const {
    std::cout << "[Profile] User: " << name << " | Role: System Administrator | Privilege: ALL_ACCESS\n";
}
