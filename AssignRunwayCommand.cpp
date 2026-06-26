#include "AssignRunwayCommand.h"

AssignRunwayCommand::AssignRunwayCommand(Flight* flight, Runway* runway, FlightStatus previousFlightStatus)
    : flight(flight), runway(runway), previousFlightStatus(previousFlightStatus) {}

void AssignRunwayCommand::undo() {
    flight->setStatus(previousFlightStatus);
    flight->setRunwayId(-1);
    runway->free();
}
