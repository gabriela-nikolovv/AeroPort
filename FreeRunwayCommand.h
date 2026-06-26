#pragma once
#include "DispatcherCommand.h"
#include "Runway.h"
#include "Flight.h"
#include "Aircraft.h"
#include "Airline.h"
#include "Administrator.h"

// DEFENSE NOTE: free-runway is the more complex undo case: it changes flight status,
// runway status, aircraft health, airline balance and admin revenue all at once.
// The command snapshots exactly the numbers it changed so undo() can restore them
// precisely, instead of re-deriving them.
class FreeRunwayCommand : public DispatcherCommand {
public:
    FreeRunwayCommand(Flight* flight, Runway* runway, Aircraft* aircraft, Airline* airline,
                       Administrator* admin, double healthBefore, double taxCollected, double airlineProfit);

    void undo() override;
    const char* name() const override { return "free-runway"; }

private:
    Flight* flight;
    Runway* runway;
    Aircraft* aircraft;
    Airline* airline;
    Administrator* admin;
    double healthBefore;
    double taxCollected;
    double airlineProfit;
};
