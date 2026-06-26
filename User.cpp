#include "User.h"

std::string roleToString(Role role) {
    switch (role) {
        case Role::Passenger: return "Passenger";
        case Role::Dispatcher: return "Dispatcher";
        case Role::Administrator: return "System Administrator";
    }
    return "Unknown";
}

User::User(std::string name, std::string password, Role role)
    : name(std::move(name)), password(std::move(password)), role(role) {}
