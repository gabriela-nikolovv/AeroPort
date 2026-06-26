#pragma once
#include "Aircraft.h"
#include <memory>
#include <string>
#include <vector>

class Airline {
public:
    Airline(std::string name, double initialCapital);

    const std::string& getName() const { return name; }
    double getBalance() const { return balance; }

    void deposit(double amount) { balance += amount; }
    bool withdraw(double amount);

    void addAircraft(std::unique_ptr<Aircraft> aircraft);
    Aircraft* findAircraft(int aircraftId) const;
    const std::vector<std::unique_ptr<Aircraft>>& getFleet() const { return fleet; }

    void recordCompletedFlight() { completedFlights++; }
    void recordCancelledFlight() { cancelledFlights++; }
    int getCompletedFlights() const { return completedFlights; }
    int getCancelledFlights() const { return cancelledFlights; }

private:
    std::string name;
    double balance;
    std::vector<std::unique_ptr<Aircraft>> fleet;
    int completedFlights = 0;
    int cancelledFlights = 0;
};
