#pragma once
#include <string>
#include <vector>

enum class Role { Passenger, Dispatcher, Administrator };

std::string roleToString(Role role);

// DEFENSE NOTE: User is the abstract base of the role hierarchy (is-a relationship:
// Passenger/Dispatcher/Administrator are all Users). help() and viewProfile() are
// virtual so each role prints its own thing -> polymorphism.
class User {
public:
    User(std::string name, std::string password, Role role);
    virtual ~User() = default;

    const std::string& getName() const { return name; }
    const std::string& getPassword() const { return password; }
    Role getRole() const { return role; }

    bool checkPassword(const std::string& attempt) const { return password == attempt; }

    virtual void help() const = 0;
    virtual void viewProfile() const = 0;

    virtual std::vector<std::string> availableCommands() const = 0;

protected:
    std::string name;
    std::string password;
    Role role;
};
