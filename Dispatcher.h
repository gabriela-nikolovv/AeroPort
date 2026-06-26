#pragma once
#include "User.h"

class Dispatcher : public User {
public:
    Dispatcher(std::string name, std::string password);

    void help() const override;
    void viewProfile() const override;
    std::vector<std::string> availableCommands() const override;
};
