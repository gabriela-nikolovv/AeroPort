#pragma once
#include "User.h"
#include "Passenger.h"
#include "Dispatcher.h"
#include "Administrator.h"
#include "Airline.h"
#include "Runway.h"
#include "Hangar.h"
#include "Flight.h"
#include "Ticket.h"
#include "WeatherStation.h"
#include "DispatcherCommand.h"
#include <map>
#include <memory>
#include <string>
#include <vector>

// DEFENSE NOTE: AeroportSystem is the engine/facade for the whole application,
// implemented as a Singleton (assignment explicitly requires the main engine class
// to use a design pattern, and also requires exactly one Administrator account to
// ever exist -- both constraints are naturally enforced here in one place since
// this is the only class that creates Users and runs the program loop).
class AeroportSystem {
public:
    static AeroportSystem& instance();

    void run();

private:
    AeroportSystem();

    // command line processing
    void processCommand(const std::string& line);
    std::vector<std::string> tokenize(const std::string& line) const;

    // session commands
    void cmdLogin(const std::vector<std::string>& args);
    void cmdRegister(const std::vector<std::string>& args);
    void cmdLogout();
    void cmdHelp();
    void cmdViewProfile();
    void cmdSave();
    void cmdLoad();

    // passenger commands
    void cmdAddFunds(const std::vector<std::string>& args);
    void cmdListFlights(const std::vector<std::string>& args);
    void cmdFilterFlights(const std::vector<std::string>& args);
    void cmdBookTicket(const std::vector<std::string>& args);
    void cmdUpgradeTicket(const std::vector<std::string>& args);
    void cmdAddBaggage(const std::vector<std::string>& args);
    void cmdCancelTicket(const std::vector<std::string>& args);
    void cmdMyTickets();

    // dispatcher commands
    void cmdListAirspace();
    void cmdListRunways();
    void cmdAssignRunway(const std::vector<std::string>& args);
    void cmdDelayFlight(const std::vector<std::string>& args);
    void cmdFreeRunway(const std::vector<std::string>& args);
    void cmdUndo();

    // administrator commands
    void cmdBuildRunway(const std::vector<std::string>& args);
    void cmdBuildHangar(const std::vector<std::string>& args);
    void cmdCloseRunway(const std::vector<std::string>& args);
    void cmdSetWeather(const std::vector<std::string>& args);
    void cmdRegisterAirline(const std::vector<std::string>& args);
    void cmdBuyAircraft(const std::vector<std::string>& args);
    void cmdCloneAircraft(const std::vector<std::string>& args);
    void cmdSendToHangar(const std::vector<std::string>& args);
    void cmdScheduleFlight(const std::vector<std::string>& args);
    void cmdRetrieveFromHangar(const std::vector<std::string>& args);
    void cmdCancelFlight(const std::vector<std::string>& args);
    void cmdFlightRevenue(const std::vector<std::string>& args);
    void cmdListFleet(const std::vector<std::string>& args);
    void cmdAirportReport();
    void cmdAuditAirline(const std::vector<std::string>& args);

    // helpers
    User* findUser(const std::string& name) const;
    Flight* findFlight(const std::string& flightId) const;
    Runway* findRunway(int runwayId) const;
    Hangar* findHangar(const std::string& hangarId) const;
    Airline* findAirline(const std::string& airlineName) const;
    Airline* findAirlineOwning(int aircraftId) const;
    Aircraft* findAircraft(int aircraftId) const;
    void refundAllTicketsForFlight(Flight* flight);
    bool anyRunwayHasIls() const;
    int parseRunwayId(const std::string& token) const;
    std::unique_ptr<Aircraft> makeAircraft(const std::string& type, int id, const std::string& model,
                                            double capacityOrTonnage) const;

    std::vector<std::unique_ptr<User>> users;
    std::vector<std::unique_ptr<Airline>> airlines;
    std::vector<std::unique_ptr<Runway>> runways;
    std::vector<std::unique_ptr<Hangar>> hangars;
    std::vector<std::unique_ptr<Flight>> flights;
    std::vector<std::unique_ptr<Ticket>> tickets;
    std::vector<std::unique_ptr<DispatcherCommand>> history;

    WeatherStation weather;
    User* currentUser = nullptr;
    int nextAircraftId = 1;
    bool running = true;

    static const std::string saveFileName;
};
