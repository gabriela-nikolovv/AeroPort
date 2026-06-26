#pragma once
#include <string>
#include <vector>

class Hangar {
public:
    Hangar(std::string id, int capacity, double repairFee);

    const std::string& getId() const { return id; }
    int getCapacity() const { return capacity; }
    double getRepairFee() const { return repairFee; }

    bool isFull() const { return (int)storedAircraftIds.size() >= capacity; }
    int occupiedSlots() const { return (int)storedAircraftIds.size(); }
    const std::vector<int>& getStoredAircraftIds() const { return storedAircraftIds; }

    void admit(int aircraftId);
    void release(int aircraftId);
    bool contains(int aircraftId) const;

private:
    std::string id;
    int capacity;
    double repairFee;
    std::vector<int> storedAircraftIds;
};
