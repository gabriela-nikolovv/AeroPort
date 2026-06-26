#include "Aircraft.h"

Aircraft::Aircraft(int id, std::string model) : id(id), model(std::move(model)) {}

std::string Aircraft::describe() const {
    return typeName() + " (ID: " + std::to_string(id) + ") - Health: " + std::to_string((int)health) + "%";
}
