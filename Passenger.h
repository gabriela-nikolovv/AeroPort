#pragma once
#include "User.h"

class Passenger : public User {
public:
    Passenger(std::string name, std::string password);

    double getBalance() const { return balance; }
    void addFunds(double amount) { balance += amount; }
    bool charge(double amount);
    void refund(double amount) { balance += amount; }

    void help() const override;
    void viewProfile() const override;
    std::vector<std::string> availableCommands() const override;

private:
    double balance = 0.0;
};
