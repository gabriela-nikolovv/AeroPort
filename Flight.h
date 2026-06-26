#pragma once
#include "Ticket.h"
#include <string>
#include <vector>

enum class FlightStatus { Scheduled, Boarding, Delayed, Departed, Cancelled };

std::string flightStatusToString(FlightStatus status);

// DEFENSE NOTE: Flight plays the Observer role in the weather Observer pattern.
// onWeatherChanged() is how WeatherStation notifies a flight; the flight decides
// for itself whether it needs to cancel, instead of WeatherStation reaching into
// flight internals.
class Flight {
public:
    Flight(std::string number, int aircraftId, std::string airlineName, std::string destination, double basePrice);

    const std::string& getNumber() const { return number; }
    int getAircraftId() const { return aircraftId; }
    const std::string& getAirlineName() const { return airlineName; }
    const std::string& getDestination() const { return destination; }
    double getBasePrice() const { return basePrice; }
    FlightStatus getStatus() const { return status; }
    int getRunwayId() const { return runwayId; }

    void setStatus(FlightStatus newStatus) { status = newStatus; }
    void setRunwayId(int id) { runwayId = id; }

    void addTicket(Ticket* ticket) { tickets.push_back(ticket); }
    void removeTicket(Ticket* ticket);
    const std::vector<Ticket*>& getTickets() const { return tickets; }

    double totalTicketRevenue() const;

    bool isWaitingOnGround() const { return status == FlightStatus::Scheduled || status == FlightStatus::Delayed; }

    void onWeatherChanged(bool stormWithNoIls);

private:
    std::string number;
    int aircraftId;
    std::string airlineName;
    std::string destination;
    double basePrice;
    FlightStatus status = FlightStatus::Scheduled;
    int runwayId = -1;
    std::vector<Ticket*> tickets;
};
