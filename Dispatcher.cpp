#include "Dispatcher.h"
#include <iostream>

Dispatcher::Dispatcher(std::string name, std::string password)
    : User(std::move(name), std::move(password), Role::Dispatcher) {}

std::vector<std::string> Dispatcher::availableCommands() const {
    return {"list-airspace", "list-runways", "assign-runway", "delay-flight", "free-runway",
            "undo", "view-profile", "logout"};
}

void Dispatcher::help() const {
    std::cout << "[System] Available commands for Dispatcher: list-airspace, list-runways, "
              << "assign-runway, delay-flight, free-runway, undo, view-profile, logout\n";
}

void Dispatcher::viewProfile() const {
    std::cout << "[Profile] User: " << name << " | Role: Dispatcher\n";
}
