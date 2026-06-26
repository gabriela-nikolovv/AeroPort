#pragma once
#include "DispatcherCommand.h"
#include "Runway.h"
#include "Flight.h"

class AssignRunwayCommand : public DispatcherCommand {
public:
    AssignRunwayCommand(Flight* flight, Runway* runway, FlightStatus previousFlightStatus);

    void undo() override;
    const char* name() const override { return "assign-runway"; }

private:
    Flight* flight;
    Runway* runway;
    FlightStatus previousFlightStatus;
};
