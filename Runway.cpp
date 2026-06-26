#include "Runway.h"

std::string runwayStatusToString(RunwayStatus status) {
    switch (status) {
        case RunwayStatus::Free: return "Free";
        case RunwayStatus::Occupied: return "Occupied";
        case RunwayStatus::Maintenance: return "Maintenance";
    }
    return "Unknown";
}

Runway::Runway(int id, double length, bool hasIls, bool hasVipTerminal, bool hasHeavyDuty)
    : id(id), length(length), ils(hasIls), vipTerminal(hasVipTerminal), heavyDuty(hasHeavyDuty) {}

void Runway::occupy(int aircraftId) {
    status = RunwayStatus::Occupied;
    occupyingAircraftId = aircraftId;
}

void Runway::free() {
    status = RunwayStatus::Free;
    occupyingAircraftId = -1;
}

std::string Runway::describe() const {
    std::string mods;
    if (ils) mods += ", ILS";
    if (vipTerminal) mods += ", VIP Terminal";
    if (heavyDuty) mods += ", HeavyDuty";
    if (mods.empty()) mods = ", Basic";
    return "R" + std::to_string(id) + " (" + std::to_string((int)length) + "m" + mods + ")";
}
