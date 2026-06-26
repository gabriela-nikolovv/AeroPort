#include "Flight.h"
#include <algorithm>

std::string flightStatusToString(FlightStatus status) {
    switch (status) {
        case FlightStatus::Scheduled: return "Scheduled";
        case FlightStatus::Boarding: return "Boarding";
        case FlightStatus::Delayed: return "Delayed";
        case FlightStatus::Departed: return "Departed";
        case FlightStatus::Cancelled: return "Cancelled";
    }
    return "Unknown";
}

Flight::Flight(std::string number, int aircraftId, std::string airlineName, std::string destination, double basePrice)
    : number(std::move(number)), aircraftId(aircraftId), airlineName(std::move(airlineName)),
      destination(std::move(destination)), basePrice(basePrice) {}

void Flight::removeTicket(Ticket* ticket) {
    tickets.erase(std::remove(tickets.begin(), tickets.end(), ticket), tickets.end());
}

double Flight::totalTicketRevenue() const {
    double total = 0.0;
    for (const auto* t : tickets) total += t->getPaidAmount();
    return total;
}

void Flight::onWeatherChanged(bool stormWithNoIls) {
    // Only flights still waiting on the ground for a runway are at risk.
    if (stormWithNoIls && isWaitingOnGround()) {
        status = FlightStatus::Cancelled;
    }
}
