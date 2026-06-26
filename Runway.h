#pragma once
#include <string>

enum class RunwayStatus { Free, Occupied, Maintenance };

std::string runwayStatusToString(RunwayStatus status);

class Runway {
public:
    Runway(int id, double length, bool hasIls, bool hasVipTerminal, bool hasHeavyDuty);

    int getId() const { return id; }
    double getLength() const { return length; }
    RunwayStatus getStatus() const { return status; }
    bool hasIls() const { return ils; }
    bool hasVipTerminal() const { return vipTerminal; }
    bool hasHeavyDuty() const { return heavyDuty; }
    int getOccupyingAircraftId() const { return occupyingAircraftId; }

    void setStatus(RunwayStatus newStatus) { status = newStatus; }
    void occupy(int aircraftId);
    void free();

    std::string describe() const;

private:
    int id;
    double length;
    bool ils;
    bool vipTerminal;
    bool heavyDuty;
    RunwayStatus status = RunwayStatus::Free;
    int occupyingAircraftId = -1;
};
