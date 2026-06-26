#include "Passenger.h"
#include <iostream>

Passenger::Passenger(std::string name, std::string password)
    : User(std::move(name), std::move(password), Role::Passenger) {}

bool Passenger::charge(double amount) {
    if (amount > balance) return false;
    balance -= amount;
    return true;
}

std::vector<std::string> Passenger::availableCommands() const {
    return {"add-funds", "list-flights", "filter-flights", "book-ticket", "upgrade-ticket",
            "add-baggage", "cancel-ticket", "my-tickets", "view-profile", "logout"};
}

void Passenger::help() const {
    std::cout << "[System] Available commands for Passenger: add-funds, list-flights, filter-flights, "
              << "book-ticket, upgrade-ticket, add-baggage, cancel-ticket, my-tickets, view-profile, logout\n";
}

void Passenger::viewProfile() const {
    std::cout << "[Profile] User: " << name << " | Role: Passenger | Balance: "
              << balance << " EUR\n";
}
