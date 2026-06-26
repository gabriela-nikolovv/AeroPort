#include "FreeRunwayCommand.h"

FreeRunwayCommand::FreeRunwayCommand(Flight* flight, Runway* runway, Aircraft* aircraft, Airline* airline,
                                      Administrator* admin, double healthBefore, double taxCollected,
                                      double airlineProfit)
    : flight(flight), runway(runway), aircraft(aircraft), airline(airline), admin(admin),
      healthBefore(healthBefore), taxCollected(taxCollected), airlineProfit(airlineProfit) {}

void FreeRunwayCommand::undo() {
    flight->setStatus(FlightStatus::Boarding);
    runway->occupy(aircraft->getId());
    aircraft->setHealth(healthBefore);
    admin->reverseTaxByCategory(aircraft->getCategory(), taxCollected);
    airline->withdraw(airlineProfit);
}
