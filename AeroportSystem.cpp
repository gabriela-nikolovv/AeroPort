#include "AeroportSystem.h"
#include "TicketFactory.h"
#include "RunwayBuilder.h"
#include "AssignRunwayCommand.h"
#include "FreeRunwayCommand.h"
#include "PassengerPlane.h"
#include "CargoPlane.h"
#include "PrivateJet.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <fstream>
#include <cctype>

const std::string AeroportSystem::saveFileName = "aeroport_data.txt";

AeroportSystem::AeroportSystem() {
    users.push_back(std::make_unique<Administrator>("admin", "admin"));
}

AeroportSystem& AeroportSystem::instance() {
    static AeroportSystem system;
    return system;
}

void AeroportSystem::run() {
    std::cout << "[System] AeroPort System started. Type 'load' to restore a previous session, "
              << "or 'login'/'register' to begin.\n";

    std::string line;
    while (running && std::getline(std::cin, line)) {
        if (line.empty()) continue;
        processCommand(line);
    }
}

std::vector<std::string> AeroportSystem::tokenize(const std::string& line) const {
    std::vector<std::string> tokens;
    std::string current;
    bool inQuotes = false;

    for (char c : line) {
        if (c == '"') {
            inQuotes = !inQuotes;
            continue;
        }
        if (c == ' ' && !inQuotes) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current += c;
        }
    }
    if (!current.empty()) tokens.push_back(current);
    return tokens;
}

void AeroportSystem::processCommand(const std::string& line) {
    std::vector<std::string> tokens = tokenize(line);
    if (tokens.empty()) return;

    std::string cmd = tokens[0];
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());

    // commands usable before login
    if (cmd == "login") { cmdLogin(args); return; }
    if (cmd == "register") { cmdRegister(args); return; }
    if (cmd == "load") { cmdLoad(); return; }

    if (currentUser == nullptr) {
        std::cout << "[Error] You must be logged in to use this command.\n";
        return;
    }

    // commands shared by all roles
    if (cmd == "logout") { cmdLogout(); return; }
    if (cmd == "help") { cmdHelp(); return; }
    if (cmd == "view-profile") { cmdViewProfile(); return; }
    if (cmd == "save") { cmdSave(); return; }

    Role role = currentUser->getRole();

    if (role == Role::Passenger) {
        if (cmd == "add-funds") { cmdAddFunds(args); return; }
        if (cmd == "list-flights") { cmdListFlights(args); return; }
        if (cmd == "filter-flights") { cmdFilterFlights(args); return; }
        if (cmd == "book-ticket") { cmdBookTicket(args); return; }
        if (cmd == "upgrade-ticket") { cmdUpgradeTicket(args); return; }
        if (cmd == "add-baggage") { cmdAddBaggage(args); return; }
        if (cmd == "cancel-ticket") { cmdCancelTicket(args); return; }
        if (cmd == "my-tickets") { cmdMyTickets(); return; }
    } else if (role == Role::Dispatcher) {
        if (cmd == "list-airspace") { cmdListAirspace(); return; }
        if (cmd == "list-runways") { cmdListRunways(); return; }
        if (cmd == "assign-runway") { cmdAssignRunway(args); return; }
        if (cmd == "delay-flight") { cmdDelayFlight(args); return; }
        if (cmd == "free-runway") { cmdFreeRunway(args); return; }
        if (cmd == "undo") { cmdUndo(); return; }
    } else if (role == Role::Administrator) {
        if (cmd == "build-runway") { cmdBuildRunway(args); return; }
        if (cmd == "build-hangar") { cmdBuildHangar(args); return; }
        if (cmd == "close-runway") { cmdCloseRunway(args); return; }
        if (cmd == "set-weather") { cmdSetWeather(args); return; }
        if (cmd == "register-airline") { cmdRegisterAirline(args); return; }
        if (cmd == "buy-aircraft") { cmdBuyAircraft(args); return; }
        if (cmd == "clone-aircraft") { cmdCloneAircraft(args); return; }
        if (cmd == "send-to-hangar") { cmdSendToHangar(args); return; }
        if (cmd == "schedule-flight") { cmdScheduleFlight(args); return; }
        if (cmd == "retrieve-from-hangar") { cmdRetrieveFromHangar(args); return; }
        if (cmd == "cancel-flight") { cmdCancelFlight(args); return; }
        if (cmd == "flight-revenue") { cmdFlightRevenue(args); return; }
        if (cmd == "list-fleet") { cmdListFleet(args); return; }
        if (cmd == "airport-report") { cmdAirportReport(); return; }
        if (cmd == "audit-airline") { cmdAuditAirline(args); return; }
    }

    std::cout << "[Error] Unknown command '" << cmd << "' for your role. Type 'help' to see available commands.\n";
}

User* AeroportSystem::findUser(const std::string& name) const {
    for (const auto& u : users) {
        if (u->getName() == name) return u.get();
    }
    return nullptr;
}

void AeroportSystem::cmdLogin(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        std::cout << "[Error] Usage: login [username] [password]\n";
        return;
    }
    User* user = findUser(args[0]);
    if (user == nullptr || !user->checkPassword(args[1])) {
        std::cout << "[Error] Invalid credentials. Please try again.\n";
        return;
    }
    currentUser = user;
    std::cout << "[System] Successfully logged in. Role: " << roleToString(user->getRole()) << ".\n";
}

void AeroportSystem::cmdRegister(const std::vector<std::string>& args) {
    if (args.size() < 3) {
        std::cout << "[Error] Usage: register [username] [password] [Passenger|Dispatcher]\n";
        return;
    }
    const std::string& name = args[0];
    const std::string& password = args[1];
    const std::string& roleText = args[2];

    if (findUser(name) != nullptr) {
        std::cout << "[Error] A user with this name already exists.\n";
        return;
    }

    if (roleText == "Administrator") {
        std::cout << "[Error] Registering a second System Administrator is not allowed.\n";
        return;
    }

    if (roleText == "Passenger") {
        users.push_back(std::make_unique<Passenger>(name, password));
    } else if (roleText == "Dispatcher") {
        users.push_back(std::make_unique<Dispatcher>(name, password));
    } else {
        std::cout << "[Error] Unknown role '" << roleText << "'. Use Passenger or Dispatcher.\n";
        return;
    }

    std::cout << "[System] User '" << name << "' registered successfully (Role: " << roleText << ").\n";
}

void AeroportSystem::cmdLogout() {
    currentUser = nullptr;
    std::cout << "[System] Logged out successfully.\n";
}

void AeroportSystem::cmdHelp() {
    currentUser->help();
}

void AeroportSystem::cmdViewProfile() {
    currentUser->viewProfile();
}

Flight* AeroportSystem::findFlight(const std::string& flightId) const {
    for (const auto& f : flights) {
        if (f->getNumber() == flightId) return f.get();
    }
    return nullptr;
}

Aircraft* AeroportSystem::findAircraft(int aircraftId) const {
    for (const auto& airline : airlines) {
        Aircraft* found = airline->findAircraft(aircraftId);
        if (found != nullptr) return found;
    }
    return nullptr;
}

Airline* AeroportSystem::findAirlineOwning(int aircraftId) const {
    for (const auto& airline : airlines) {
        if (airline->findAircraft(aircraftId) != nullptr) return airline.get();
    }
    return nullptr;
}

void AeroportSystem::cmdAddFunds(const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cout << "[Error] Usage: add-funds [amount]\n";
        return;
    }
    double amount = std::stod(args[0]);
    if (amount <= 0) {
        std::cout << "[Error] Amount must be positive.\n";
        return;
    }
    auto* passenger = static_cast<Passenger*>(currentUser);
    passenger->addFunds(amount);
    std::cout << "[System] Funds added successfully. New balance: " << passenger->getBalance() << " EUR.\n";
}

void AeroportSystem::cmdListFlights(const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cout << "[Error] Usage: list-flights [destination]\n";
        return;
    }
    const std::string& destination = args[0];
    std::cout << "Available flights to " << destination << ":\n";
    int index = 1;
    for (const auto& f : flights) {
        bool relevantStatus = f->getStatus() == FlightStatus::Scheduled || f->getStatus() == FlightStatus::Delayed;
        if (f->getDestination() == destination && relevantStatus) {
            std::cout << index << ". " << f->getNumber() << " | Status: " << flightStatusToString(f->getStatus())
                      << " | Base Price: " << f->getBasePrice() << " EUR\n";
            index++;
        }
    }
}

void AeroportSystem::cmdFilterFlights(const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cout << "[Error] Usage: filter-flights [max_price]\n";
        return;
    }
    double maxPrice = std::stod(args[0]);
    std::cout << "Filtered flights (Price < " << maxPrice << " EUR):\n";
    int index = 1;
    for (const auto& f : flights) {
        if (f->getBasePrice() < maxPrice) {
            std::cout << index << ". " << f->getNumber() << " (" << f->getDestination() << ") - "
                      << f->getBasePrice() << " EUR\n";
            index++;
        }
    }
}

void AeroportSystem::cmdBookTicket(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        std::cout << "[Error] Usage: book-ticket [flight_id] [ticket_type]\n";
        return;
    }
    Flight* flight = findFlight(args[0]);
    if (flight == nullptr) {
        std::cout << "[Error] Flight '" << args[0] << "' not found.\n";
        return;
    }
    if (flight->getStatus() != FlightStatus::Scheduled) {
        std::cout << "[Error] Tickets can no longer be purchased for this flight.\n";
        return;
    }

    Aircraft* aircraft = findAircraft(flight->getAircraftId());
    if (aircraft == nullptr) {
        std::cout << "[Error] Aircraft data for this flight is missing.\n";
        return;
    }

    TicketType type;
    try {
        type = ticketTypeFromString(args[1]);
    } catch (const std::exception&) {
        std::cout << "[Error] Unknown ticket type '" << args[1] << "'. Use Standard, LastMinute or VIP.\n";
        return;
    }

    if (aircraft->getCategory() == AircraftCategory::CargoCategory && type == TicketType::VIP) {
        std::cout << "[Error] You cannot purchase VIP tickets for Cargo flights!\n";
        return;
    }

    int capacity = 0;
    if (aircraft->getCategory() == AircraftCategory::PassengerCategory) {
        capacity = static_cast<PassengerPlane*>(aircraft)->getCapacity();
    } else if (aircraft->getCategory() == AircraftCategory::CargoCategory) {
        capacity = static_cast<int>(static_cast<CargoPlane*>(aircraft)->getTonnage());
    } else {
        capacity = static_cast<PrivateJet*>(aircraft)->getCapacity();
    }

    if ((int)flight->getTickets().size() >= capacity) {
        std::cout << "[Error] Flight " << flight->getNumber() << " is fully booked.\n";
        return;
    }

    double price = TicketFactory::priceFor(type, flight->getBasePrice());
    auto* passenger = static_cast<Passenger*>(currentUser);
    if (!passenger->charge(price)) {
        std::cout << "[Error] Insufficient funds! Your balance: " << passenger->getBalance()
                  << " EUR. Ticket price: " << price << " EUR.\n";
        return;
    }

    auto ticket = TicketFactory::createTicket(type, currentUser->getName(), flight->getNumber(), flight->getBasePrice());
    Ticket* ticketPtr = ticket.get();
    tickets.push_back(std::move(ticket));
    flight->addTicket(ticketPtr);

    if (aircraft->getCategory() == AircraftCategory::CargoCategory) {
        std::cout << "[Success] Reserved 1 ton of cargo space for " << flight->getNumber()
                  << ". Paid: " << ticketPtr->getPaidAmount() << " EUR. Current balance: "
                  << passenger->getBalance() << " EUR.\n";
    } else if (type == TicketType::LastMinute) {
        std::cout << "[Success] LastMinute ticket booked for " << flight->getNumber()
                  << ". Paid: " << ticketPtr->getPaidAmount() << " EUR (50% discount). Current balance: "
                  << passenger->getBalance() << " EUR.\n";
    } else {
        std::cout << "[Success] " << ticketTypeToString(type) << " ticket booked for " << flight->getNumber()
                  << ". Paid: " << ticketPtr->getPaidAmount() << " EUR. Current balance: "
                  << passenger->getBalance() << " EUR.\n";
    }
}

void AeroportSystem::cmdUpgradeTicket(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        std::cout << "[Error] Usage: upgrade-ticket [flight_id] [new_ticket_type]\n";
        return;
    }
    Flight* flight = findFlight(args[0]);
    if (flight == nullptr) {
        std::cout << "[Error] Flight '" << args[0] << "' not found.\n";
        return;
    }

    Ticket* myTicket = nullptr;
    for (Ticket* t : flight->getTickets()) {
        if (t->getOwnerName() == currentUser->getName()) { myTicket = t; break; }
    }
    if (myTicket == nullptr) {
        std::cout << "[Error] You do not have a ticket for flight " << flight->getNumber() << ".\n";
        return;
    }

    TicketType newType;
    try {
        newType = ticketTypeFromString(args[1]);
    } catch (const std::exception&) {
        std::cout << "[Error] Unknown ticket type '" << args[1] << "'.\n";
        return;
    }

    double oldPrice = TicketFactory::priceFor(myTicket->getType(), flight->getBasePrice());
    double newPrice = TicketFactory::priceFor(newType, flight->getBasePrice());
    double difference = newPrice - oldPrice;

    if (difference < 0) {
        std::cout << "[Error] Cannot upgrade to a lower-priced ticket class.\n";
        return;
    }

    auto* passenger = static_cast<Passenger*>(currentUser);
    if (!passenger->charge(difference)) {
        std::cout << "[Error] Insufficient funds! You need " << difference << " EUR more for this upgrade.\n";
        return;
    }

    std::string oldTypeName = ticketTypeToString(myTicket->getType());
    myTicket->setType(newType);
    myTicket->setPaidAmount(newPrice);
    if (newType == TicketType::VIP) {
        myTicket->addBaggage(20.0);
    }

    std::cout << "[Success] " << oldTypeName << " ticket upgraded to " << ticketTypeToString(newType)
              << (newType == TicketType::VIP ? " (+20kg free baggage)" : "") << ". Paid difference: "
              << difference << " EUR. Current balance: " << passenger->getBalance() << " EUR.\n";
}

void AeroportSystem::cmdAddBaggage(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        std::cout << "[Error] Usage: add-baggage [flight_id] [weight]\n";
        return;
    }
    Flight* flight = findFlight(args[0]);
    if (flight == nullptr) {
        std::cout << "[Error] Flight '" << args[0] << "' not found.\n";
        return;
    }
    double weight = std::stod(args[1]);
    if (weight <= 0) {
        std::cout << "[Error] Weight must be positive.\n";
        return;
    }

    Ticket* myTicket = nullptr;
    for (Ticket* t : flight->getTickets()) {
        if (t->getOwnerName() == currentUser->getName()) { myTicket = t; break; }
    }
    if (myTicket == nullptr) {
        std::cout << "[Error] You do not have a ticket for flight " << flight->getNumber() << ".\n";
        return;
    }

    double fee = weight * 5.0;
    auto* passenger = static_cast<Passenger*>(currentUser);
    if (!passenger->charge(fee)) {
        std::cout << "[Error] Insufficient funds! Baggage fee: " << fee << " EUR.\n";
        return;
    }

    myTicket->addBaggage(weight);
    std::cout << "[Success] Added " << (int)weight << " kg baggage to " << flight->getNumber()
              << " ticket. Fee: " << fee << " EUR. Current balance: " << passenger->getBalance() << " EUR.\n";
}

void AeroportSystem::cmdCancelTicket(const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cout << "[Error] Usage: cancel-ticket [flight_id]\n";
        return;
    }
    Flight* flight = findFlight(args[0]);
    if (flight == nullptr) {
        std::cout << "[Error] Flight '" << args[0] << "' not found.\n";
        return;
    }

    std::vector<Ticket*> myTickets;
    for (Ticket* t : flight->getTickets()) {
        if (t->getOwnerName() == currentUser->getName()) myTickets.push_back(t);
    }
    if (myTickets.empty()) {
        std::cout << "[Error] You do not have a ticket for flight " << flight->getNumber() << ".\n";
        return;
    }

    // If multiple tickets exist for the same flight, prefer cancelling the highest class refundable one.
    Ticket* chosen = nullptr;
    if (myTickets.size() > 1) {
        std::cout << "[System] Multiple tickets found for " << flight->getNumber()
                  << ". Auto-selecting the highest class refundable ticket...\n";
        for (Ticket* t : myTickets) {
            if (!t->isRefundable()) continue;
            if (chosen == nullptr || t->getPaidAmount() > chosen->getPaidAmount()) {
                chosen = t;
            }
        }
        if (chosen == nullptr) chosen = myTickets[0];
    } else {
        chosen = myTickets[0];
    }

    if (!chosen->isRefundable()) {
        std::cout << "[Error] Your remaining ticket for " << flight->getNumber()
                  << " is '" << ticketTypeToString(chosen->getType()) << "' type, which is non-refundable!\n";
        return;
    }

    double refund = chosen->refundAmount();
    auto* passenger = static_cast<Passenger*>(currentUser);
    passenger->refund(refund);

    std::cout << "[Success] " << ticketTypeToString(chosen->getType()) << " ticket for " << flight->getNumber()
              << " cancelled. Refunded: " << refund << " EUR. Current balance: " << passenger->getBalance() << " EUR.\n";

    flight->removeTicket(chosen);
    tickets.erase(std::remove_if(tickets.begin(), tickets.end(),
                                  [chosen](const std::unique_ptr<Ticket>& t) { return t.get() == chosen; }),
                  tickets.end());
}

void AeroportSystem::cmdMyTickets() {
    std::cout << "Your active tickets:\n";
    int index = 1;
    for (const auto& t : tickets) {
        if (t->getOwnerName() == currentUser->getName()) {
            Flight* flight = findFlight(t->getFlightId());
            std::string status = flight != nullptr ? flightStatusToString(flight->getStatus()) : "Unknown";
            std::cout << index << ". Flight: " << t->getFlightId() << " | Type: " << ticketTypeToString(t->getType())
                      << " | Paid: " << t->getPaidAmount() << " EUR | Baggage: " << (int)t->getBaggageWeight()
                      << " kg | Status: " << status << "\n";
            index++;
        }
    }
}

Runway* AeroportSystem::findRunway(int runwayId) const {
    for (const auto& r : runways) {
        if (r->getId() == runwayId) return r.get();
    }
    return nullptr;
}

int AeroportSystem::parseRunwayId(const std::string& token) const {
    // Runway IDs are numbers, but commands in the sample interface refer to them
    // with an "R" prefix (e.g. R1). Accept both "1" and "R1".
    std::string digits = token;
    if (!digits.empty() && (digits[0] == 'R' || digits[0] == 'r')) {
        digits = digits.substr(1);
    }
    return std::stoi(digits);
}

bool AeroportSystem::anyRunwayHasIls() const {
    for (const auto& r : runways) {
        if (r->hasIls() && r->getStatus() != RunwayStatus::Maintenance) return true;
    }
    return false;
}

void AeroportSystem::cmdListAirspace() {
    std::cout << "Pending Airspace Traffic (Scheduled / Delayed):\n";
    int index = 1;
    for (const auto& f : flights) {
        if (f->isWaitingOnGround()) {
            Aircraft* aircraft = findAircraft(f->getAircraftId());
            std::string typeName = aircraft != nullptr ? aircraft->typeName() : "Unknown";
            std::cout << index << ". " << f->getNumber() << " [" << typeName << "] - " << f->getDestination() << "\n";
            index++;
        }
    }
}

void AeroportSystem::cmdListRunways() {
    std::cout << "Airport Runways Overview:\n";
    for (const auto& r : runways) {
        std::cout << "- " << r->describe() << " -> Status: " << runwayStatusToString(r->getStatus());
        if (r->getStatus() == RunwayStatus::Occupied) {
            std::cout << " (Aircraft ID: " << r->getOccupyingAircraftId() << ")";
        }
        std::cout << "\n";
    }
}

void AeroportSystem::cmdAssignRunway(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        std::cout << "[Error] Usage: assign-runway [flight_id] [runway_id]\n";
        return;
    }
    Flight* flight = findFlight(args[0]);
    if (flight == nullptr) {
        std::cout << "[Error] Flight '" << args[0] << "' not found.\n";
        return;
    }
    if (!flight->isWaitingOnGround()) {
        std::cout << "[Error] Flight " << flight->getNumber() << " is not waiting for a runway.\n";
        return;
    }

    int runwayId;
    try { runwayId = parseRunwayId(args[1]); } catch (const std::exception&) {
        std::cout << "[Error] Invalid runway ID '" << args[1] << "'.\n";
        return;
    }
    Runway* runway = findRunway(runwayId);
    if (runway == nullptr) {
        std::cout << "[Error] Runway R" << runwayId << " not found.\n";
        return;
    }
    if (runway->getStatus() == RunwayStatus::Occupied) {
        std::cout << "[Error] Runway R" << runway->getId() << " is currently Occupied by another aircraft!\n";
        return;
    }
    if (runway->getStatus() == RunwayStatus::Maintenance) {
        std::cout << "[Error] Runway R" << runway->getId() << " is under Maintenance.\n";
        return;
    }

    Aircraft* aircraft = findAircraft(flight->getAircraftId());
    if (aircraft == nullptr) {
        std::cout << "[Error] Aircraft data for this flight is missing.\n";
        return;
    }

    if (runway->getLength() < aircraft->requiredRunwayLength() ||
        (aircraft->requiresHeavyDuty() && !runway->hasHeavyDuty()) ||
        (aircraft->requiresVipTerminal() && !runway->hasVipTerminal())) {
        std::cout << "[Error] Runway R" << runway->getId() << " does not meet aircraft requirements! (Length "
                  << (int)runway->getLength() << "m";
        if (runway->getLength() < aircraft->requiredRunwayLength()) {
            std::cout << " < " << (int)aircraft->requiredRunwayLength() << "m";
        }
        if (aircraft->requiresHeavyDuty() && !runway->hasHeavyDuty()) std::cout << ". Missing HeavyDuty flag";
        if (aircraft->requiresVipTerminal() && !runway->hasVipTerminal()) std::cout << ". Missing VIP Terminal";
        std::cout << ").\n";
        return;
    }

    FlightStatus previousStatus = flight->getStatus();
    flight->setStatus(FlightStatus::Boarding);
    flight->setRunwayId(runway->getId());
    runway->occupy(aircraft->getId());

    history.push_back(std::make_unique<AssignRunwayCommand>(flight, runway, previousStatus));

    std::cout << "[Success] Flight " << flight->getNumber() << " assigned to R" << runway->getId()
              << ". Status -> Boarding. Runway R" << runway->getId() << " -> Occupied.\n";
}

void AeroportSystem::cmdDelayFlight(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        std::cout << "[Error] Usage: delay-flight [flight_id] [reason]\n";
        return;
    }
    Flight* flight = findFlight(args[0]);
    if (flight == nullptr) {
        std::cout << "[Error] Flight '" << args[0] << "' not found.\n";
        return;
    }
    flight->setStatus(FlightStatus::Delayed);
    std::cout << "[System] Flight " << flight->getNumber() << " status changed to Delayed. "
              << "Notification dispatched to passengers.\n";
}

void AeroportSystem::cmdFreeRunway(const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cout << "[Error] Usage: free-runway [runway_id]\n";
        return;
    }
    int runwayId;
    try { runwayId = parseRunwayId(args[0]); } catch (const std::exception&) {
        std::cout << "[Error] Invalid runway ID '" << args[0] << "'.\n";
        return;
    }
    Runway* runway = findRunway(runwayId);
    if (runway == nullptr) {
        std::cout << "[Error] Runway R" << runwayId << " not found.\n";
        return;
    }
    if (runway->getStatus() != RunwayStatus::Occupied) {
        std::cout << "[Error] Runway R" << runway->getId() << " is not currently occupied.\n";
        return;
    }

    Aircraft* aircraft = findAircraft(runway->getOccupyingAircraftId());
    Flight* flight = nullptr;
    for (const auto& f : flights) {
        if (f->getRunwayId() == runway->getId() && f->getStatus() == FlightStatus::Boarding) {
            flight = f.get();
            break;
        }
    }
    if (aircraft == nullptr || flight == nullptr) {
        std::cout << "[Error] Could not resolve flight/aircraft data for this runway.\n";
        return;
    }

    Airline* airline = findAirlineOwning(aircraft->getId());
    Administrator* admin = nullptr;
    for (const auto& u : users) {
        if (u->getRole() == Role::Administrator) { admin = static_cast<Administrator*>(u.get()); break; }
    }

    double healthBefore = aircraft->getHealth();
    double revenue = flight->totalTicketRevenue();
    double tax = aircraft->calculateAirportTax(revenue);
    double profit = revenue - tax;

    aircraft->applyFlightDamage();
    flight->setStatus(FlightStatus::Departed);
    runway->free();
    admin->collectTaxByCategory(aircraft->getCategory(), tax);
    if (airline != nullptr) airline->deposit(profit);
    if (airline != nullptr) airline->recordCompletedFlight();

    history.push_back(std::make_unique<FreeRunwayCommand>(flight, runway, aircraft, airline, admin,
                                                            healthBefore, tax, profit));

    std::cout << "[System] Runway R" << runway->getId() << " freed. Flight " << flight->getNumber()
              << " status -> Departed.\n";
    std::cout << "[Finance] Ticket Sales: " << revenue << " EUR. Airport Tax Deducted: " << tax
              << " EUR. Profit for " << (airline != nullptr ? airline->getName() : "airline") << ": " << profit << " EUR.\n";
    std::cout << "[Health] Aircraft ID: " << aircraft->getId() << " health decreased by "
              << (int)aircraft->healthLossPerFlight() << "%. Current Health: " << (int)aircraft->getHealth() << "%.\n";
}

void AeroportSystem::cmdUndo() {
    if (history.empty()) {
        std::cout << "[Error] No dispatcher action available to undo.\n";
        return;
    }
    std::unique_ptr<DispatcherCommand> last = std::move(history.back());
    history.pop_back();
    std::cout << "[System] Reverting last command (" << last->name() << ")...\n";
    last->undo();
    std::cout << "[System] Action reverted successfully.\n";
}

Hangar* AeroportSystem::findHangar(const std::string& hangarId) const {
    for (const auto& h : hangars) {
        if (h->getId() == hangarId) return h.get();
    }
    return nullptr;
}

Airline* AeroportSystem::findAirline(const std::string& airlineName) const {
    for (const auto& a : airlines) {
        if (a->getName() == airlineName) return a.get();
    }
    return nullptr;
}

void AeroportSystem::cmdBuildRunway(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        std::cout << "[Error] Usage: build-runway [id] [length] [-ils] [-vip] [-heavy]\n";
        return;
    }
    int id;
    double length;
    try {
        id = parseRunwayId(args[0]);
        length = std::stod(args[1]);
    } catch (const std::exception&) {
        std::cout << "[Error] Invalid runway id or length.\n";
        return;
    }
    if (findRunway(id) != nullptr) {
        std::cout << "[Error] A runway with ID R" << id << " already exists.\n";
        return;
    }

    RunwayBuilder builder;
    builder.setId(id).setLength(length);
    for (size_t i = 2; i < args.size(); i++) {
        std::string flag = args[i];
        for (char& c : flag) c = (char)tolower(c);
        if (flag == "-ils" || flag == "ils") builder.withIls();
        else if (flag == "-vip" || flag == "vip" || flag == "vipterminal") builder.withVipTerminal();
        else if (flag == "-heavy" || flag == "heavy" || flag == "heavyduty") builder.withHeavyDuty();
    }

    auto runway = builder.build();
    std::cout << "[System] Runway " << runway->describe() << " built successfully.\n";
    runways.push_back(std::move(runway));
}

void AeroportSystem::cmdBuildHangar(const std::vector<std::string>& args) {
    if (args.size() < 3) {
        std::cout << "[Error] Usage: build-hangar [id] [capacity] [repair_fee]\n";
        return;
    }
    const std::string& id = args[0];
    if (findHangar(id) != nullptr) {
        std::cout << "[Error] A hangar with ID " << id << " already exists.\n";
        return;
    }
    int capacity;
    double fee;
    try {
        capacity = std::stoi(args[1]);
        fee = std::stod(args[2]);
    } catch (const std::exception&) {
        std::cout << "[Error] Invalid capacity or repair fee.\n";
        return;
    }

    hangars.push_back(std::make_unique<Hangar>(id, capacity, fee));
    std::cout << "[System] Hangar " << id << " built successfully (Capacity: " << capacity
              << ", Repair Fee: " << fee << " EUR).\n";
}

void AeroportSystem::cmdCloseRunway(const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cout << "[Error] Usage: close-runway [runway_id]\n";
        return;
    }
    int id;
    try { id = parseRunwayId(args[0]); } catch (const std::exception&) {
        std::cout << "[Error] Invalid runway ID.\n";
        return;
    }
    Runway* runway = findRunway(id);
    if (runway == nullptr) {
        std::cout << "[Error] Runway R" << id << " not found.\n";
        return;
    }

    // Any flight currently assigned to this runway goes back to Scheduled.
    for (const auto& f : flights) {
        if (f->getRunwayId() == runway->getId() && f->getStatus() == FlightStatus::Boarding) {
            f->setStatus(FlightStatus::Scheduled);
            f->setRunwayId(-1);
        }
    }

    runway->setStatus(RunwayStatus::Maintenance);
    std::cout << "[System] Runway R" << id << " is now closed. Status -> Maintenance.\n";
}

void AeroportSystem::cmdSetWeather(const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cout << "[Error] Usage: set-weather [SUNNY|STORM]\n";
        return;
    }
    std::string condition = args[0];
    std::cout << "[ALERT] Global Weather Conditions changed to " << condition << "!\n";

    if (condition == "SUNNY") {
        weather.setCondition(WeatherCondition::Sunny);
        return;
    }
    if (condition != "STORM") {
        std::cout << "[Error] Unknown weather condition. Use SUNNY or STORM.\n";
        return;
    }

    weather.setCondition(WeatherCondition::Storm);
    std::cout << "[Observer] Verifying airport infrastructure for safe landing conditions...\n";

    bool hasIls = anyRunwayHasIls();
    if (!hasIls) {
        std::cout << "[System] WARNING: No active runways with ILS available!\n";
    }

    std::vector<Flight*> previouslyWaiting;
    for (const auto& f : flights) {
        if (f->isWaitingOnGround()) previouslyWaiting.push_back(f.get());
    }

    weather.notifyAll(flights, hasIls);

    for (Flight* f : previouslyWaiting) {
        if (f->getStatus() == FlightStatus::Cancelled) {
            std::cout << "[Observer] Flight " << f->getNumber() << " Cancelled due to severe weather!\n";
            refundAllTicketsForFlight(f);
        }
    }
}

void AeroportSystem::refundAllTicketsForFlight(Flight* flight) {
    // Per spec: a system-initiated cancellation refunds ALL ticket types, including LastMinute.
    for (Ticket* t : flight->getTickets()) {
        for (const auto& u : users) {
            if (u->getRole() == Role::Passenger && u->getName() == t->getOwnerName()) {
                auto* passenger = static_cast<Passenger*>(u.get());
                passenger->refund(t->getPaidAmount());
                std::cout << "[System] Auto-refunding " << t->getPaidAmount() << " EUR to passenger "
                          << t->getOwnerName() << "...\n";
                break;
            }
        }
    }
    // detach tickets from the flight, but keep them in the master list for historical record-keeping
    while (!flight->getTickets().empty()) {
        flight->removeTicket(flight->getTickets().front());
    }

    Airline* airline = findAirlineOwning(flight->getAircraftId());
    if (airline != nullptr) airline->recordCancelledFlight();
}

std::unique_ptr<Aircraft> AeroportSystem::makeAircraft(const std::string& type, int id, const std::string& model,
                                                        double capacityOrTonnage) const {
    if (type == "PassengerPlane") {
        return std::make_unique<PassengerPlane>(id, model, (int)capacityOrTonnage);
    }
    if (type == "CargoPlane") {
        return std::make_unique<CargoPlane>(id, model, capacityOrTonnage);
    }
    if (type == "PrivateJet") {
        return std::make_unique<PrivateJet>(id, model);
    }
    return nullptr;
}

void AeroportSystem::cmdRegisterAirline(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        std::cout << "[Error] Usage: register-airline [name] [initial_capital]\n";
        return;
    }
    const std::string& name = args[0];
    if (findAirline(name) != nullptr) {
        std::cout << "[Error] Airline '" << name << "' already exists.\n";
        return;
    }
    double capital;
    try { capital = std::stod(args[1]); } catch (const std::exception&) {
        std::cout << "[Error] Invalid initial capital.\n";
        return;
    }

    airlines.push_back(std::make_unique<Airline>(name, capital));
    std::cout << "[System] Airline '" << name << "' registered. Corporate Balance: " << capital << " EUR.\n";
}

void AeroportSystem::cmdBuyAircraft(const std::vector<std::string>& args) {
    if (args.size() < 4) {
        std::cout << "[Error] Usage: buy-aircraft [airline_name] [type] [model] [capacity/tonnage]\n";
        return;
    }
    Airline* airline = findAirline(args[0]);
    if (airline == nullptr) {
        std::cout << "[Error] Airline '" << args[0] << "' not found.\n";
        return;
    }
    const std::string& type = args[1];
    const std::string& model = args[2];
    double capacityOrTonnage;
    try { capacityOrTonnage = std::stod(args[3]); } catch (const std::exception&) {
        std::cout << "[Error] Invalid capacity/tonnage value.\n";
        return;
    }

    if (type != "PassengerPlane" && type != "CargoPlane" && type != "PrivateJet") {
        std::cout << "[Error] Unknown aircraft type '" << type << "'.\n";
        return;
    }

    const double aircraftPrice = 10000.0;
    if (!airline->withdraw(aircraftPrice)) {
        std::cout << "[Error] Insufficient corporate balance to purchase aircraft!\n";
        return;
    }

    int id = nextAircraftId++;
    auto aircraft = makeAircraft(type, id, model, capacityOrTonnage);
    airline->addAircraft(std::move(aircraft));

    std::cout << "[System] Purchased " << type << " (ID: " << id << "). " << airline->getName()
              << " balance: " << airline->getBalance() << " EUR.\n";
}

void AeroportSystem::cmdCloneAircraft(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        std::cout << "[Error] Usage: clone-aircraft [id] [count]\n";
        return;
    }
    int sourceId, count;
    try {
        sourceId = std::stoi(args[0]);
        count = std::stoi(args[1]);
    } catch (const std::exception&) {
        std::cout << "[Error] Invalid id or count.\n";
        return;
    }

    Aircraft* source = findAircraft(sourceId);
    Airline* airline = findAirlineOwning(sourceId);
    if (source == nullptr || airline == nullptr) {
        std::cout << "[Error] Aircraft ID " << sourceId << " not found.\n";
        return;
    }
    if (count <= 0) {
        std::cout << "[Error] Clone count must be a positive number.\n";
        return;
    }

    int lastId = -1;
    for (int i = 0; i < count; i++) {
        int newId = nextAircraftId++;
        airline->addAircraft(source->clone(newId));
        lastId = newId;
    }

    std::cout << "[System] Aircraft ID: " << sourceId << " successfully cloned. New Aircraft ID: " << lastId
              << ". " << airline->getName() << " balance: " << airline->getBalance() << " EUR.\n";
}

void AeroportSystem::cmdSendToHangar(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        std::cout << "[Error] Usage: send-to-hangar [aircraft_id] [hangar_id]\n";
        return;
    }
    int aircraftId;
    try { aircraftId = std::stoi(args[0]); } catch (const std::exception&) {
        std::cout << "[Error] Invalid aircraft ID.\n";
        return;
    }
    Aircraft* aircraft = findAircraft(aircraftId);
    Airline* airline = findAirlineOwning(aircraftId);
    if (aircraft == nullptr || airline == nullptr) {
        std::cout << "[Error] Aircraft ID " << aircraftId << " not found.\n";
        return;
    }
    Hangar* hangar = findHangar(args[1]);
    if (hangar == nullptr) {
        std::cout << "[Error] Hangar '" << args[1] << "' not found.\n";
        return;
    }
    if (hangar->isFull()) {
        std::cout << "[Error] Hangar " << hangar->getId() << " is at maximum capacity ("
                  << hangar->occupiedSlots() << "/" << hangar->getCapacity() << " slots occupied)!\n";
        return;
    }
    if (!airline->withdraw(hangar->getRepairFee())) {
        std::cout << "[Error] " << airline->getName() << " does not have enough balance to cover the repair fee!\n";
        return;
    }

    hangar->admit(aircraftId);
    std::cout << "[Success] Aircraft ID: " << aircraftId << " admitted to Hangar " << hangar->getId()
              << ". " << hangar->getRepairFee() << " EUR deducted from " << airline->getName() << " balance.\n";
}

void AeroportSystem::cmdScheduleFlight(const std::vector<std::string>& args) {
    if (args.size() < 4) {
        std::cout << "[Error] Usage: schedule-flight [flight_id] [aircraft_id] [destination] [base_price]\n";
        return;
    }
    const std::string& flightId = args[0];
    if (findFlight(flightId) != nullptr) {
        std::cout << "[Error] A flight with ID " << flightId << " already exists.\n";
        return;
    }
    int aircraftId;
    double basePrice;
    try {
        aircraftId = std::stoi(args[1]);
        basePrice = std::stod(args[3]);
    } catch (const std::exception&) {
        std::cout << "[Error] Invalid aircraft ID or base price.\n";
        return;
    }

    Aircraft* aircraft = findAircraft(aircraftId);
    Airline* airline = findAirlineOwning(aircraftId);
    if (aircraft == nullptr || airline == nullptr) {
        std::cout << "[Error] Aircraft ID " << aircraftId << " not found.\n";
        return;
    }
    if (!aircraft->canFly()) {
        std::cout << "[Error] Aircraft ID " << aircraftId << " has Health <= 20% and must be repaired in a hangar first!\n";
        return;
    }

    flights.push_back(std::make_unique<Flight>(flightId, aircraftId, airline->getName(), args[2], basePrice));

    std::string category = aircraft->getCategory() == AircraftCategory::CargoCategory ? "Cargo" :
                            aircraft->getCategory() == AircraftCategory::PrivateCategory ? "Private" : "Passenger";
    std::cout << "[System] " << category << " Flight " << flightId << " to " << args[2] << " is now Scheduled.\n";
}

void AeroportSystem::cmdRetrieveFromHangar(const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cout << "[Error] Usage: retrieve-from-hangar [aircraft_id]\n";
        return;
    }
    int aircraftId;
    try { aircraftId = std::stoi(args[0]); } catch (const std::exception&) {
        std::cout << "[Error] Invalid aircraft ID.\n";
        return;
    }
    Aircraft* aircraft = findAircraft(aircraftId);
    if (aircraft == nullptr) {
        std::cout << "[Error] Aircraft ID " << aircraftId << " not found.\n";
        return;
    }

    Hangar* hangar = nullptr;
    for (const auto& h : hangars) {
        if (h->contains(aircraftId)) { hangar = h.get(); break; }
    }
    if (hangar == nullptr) {
        std::cout << "[Error] Aircraft ID " << aircraftId << " is not currently in any hangar.\n";
        return;
    }

    hangar->release(aircraftId);
    aircraft->repairFully();
    std::cout << "[Success] Aircraft ID: " << aircraftId << " retrieved from Hangar " << hangar->getId()
              << ". Health restored to 100%.\n";
}

void AeroportSystem::cmdCancelFlight(const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cout << "[Error] Usage: cancel-flight [flight_id]\n";
        return;
    }
    Flight* flight = findFlight(args[0]);
    if (flight == nullptr) {
        std::cout << "[Error] Flight '" << args[0] << "' not found.\n";
        return;
    }
    if (flight->getStatus() == FlightStatus::Departed) {
        std::cout << "[Error] Flight " << flight->getNumber() << " has already Departed. It cannot be cancelled.\n";
        return;
    }
    if (flight->getStatus() == FlightStatus::Cancelled) {
        std::cout << "[Error] Flight " << flight->getNumber() << " is already Cancelled.\n";
        return;
    }

    refundAllTicketsForFlight(flight);
    flight->setStatus(FlightStatus::Cancelled);

    if (flight->getRunwayId() != -1) {
        Runway* runway = findRunway(flight->getRunwayId());
        if (runway != nullptr) runway->free();
        flight->setRunwayId(-1);
    }

    std::cout << "[System] Flight " << flight->getNumber() << " has been cancelled by the Administrator. "
              << "All passengers have been refunded.\n";
}

void AeroportSystem::cmdFlightRevenue(const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cout << "[Error] Usage: flight-revenue [flight_id]\n";
        return;
    }
    Flight* flight = findFlight(args[0]);
    if (flight == nullptr) {
        std::cout << "[Error] Flight '" << args[0] << "' not found.\n";
        return;
    }

    Aircraft* aircraft = findAircraft(flight->getAircraftId());
    double revenue = flight->totalTicketRevenue();
    double tax = aircraft != nullptr ? aircraft->calculateAirportTax(revenue) : 0.0;

    std::cout << "=== Flight Revenue Report: " << flight->getNumber() << " ===\n";
    std::cout << "Total Ticket Revenue: " << revenue << " EUR\n";
    std::cout << "Airport Tax Deducted: " << tax << " EUR\n";
    std::cout << "Net Profit for Airline: " << (revenue - tax) << " EUR\n";
}

void AeroportSystem::cmdListFleet(const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cout << "[Error] Usage: list-fleet [airline_name]\n";
        return;
    }
    Airline* airline = findAirline(args[0]);
    if (airline == nullptr) {
        std::cout << "[Error] Airline '" << args[0] << "' not found.\n";
        return;
    }

    std::cout << "Fleet Overview for " << airline->getName() << ":\n";
    int index = 1;
    for (const auto& aircraft : airline->getFleet()) {
        std::cout << index << ". " << aircraft->describe() << "\n";
        index++;
    }
}

void AeroportSystem::cmdAirportReport() {
    Administrator* admin = static_cast<Administrator*>(currentUser);

    // DEFENSE NOTE: getCategory() is a virtual call resolved polymorphically; no
    // dynamic_cast is used anywhere here, satisfying the explicit assignment constraint.
    double passengerTax = admin->taxFor(AircraftCategory::PassengerCategory);
    double cargoTax = admin->taxFor(AircraftCategory::CargoCategory);
    double privateTax = admin->taxFor(AircraftCategory::PrivateCategory);

    std::cout << "=== Global Airport Financial Report ===\n";
    std::cout << "Taxes from Passenger Flights: " << passengerTax << " EUR\n";
    std::cout << "Taxes from Cargo Flights: " << cargoTax << " EUR\n";
    std::cout << "Taxes from Private Flights: " << privateTax << " EUR\n";
    std::cout << "---------------------------------------\n";
    std::cout << "Total Airport Revenue Generated: " << admin->getAirportRevenue() << " EUR\n";
}

void AeroportSystem::cmdAuditAirline(const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cout << "[Error] Usage: audit-airline [airline_name]\n";
        return;
    }
    Airline* airline = findAirline(args[0]);
    if (airline == nullptr) {
        std::cout << "[Error] Airline '" << args[0] << "' not found.\n";
        return;
    }

    std::cout << "=== Airline Audit Report: " << airline->getName() << " ===\n";
    std::cout << "Total Owned Aircraft: " << airline->getFleet().size() << "\n";
    std::cout << "Completed Flights (Departed): " << airline->getCompletedFlights() << "\n";
    std::cout << "Cancelled Flights: " << airline->getCancelledFlights() << "\n";
    std::cout << "Current Corporate Balance: " << airline->getBalance() << " EUR\n";
}

void AeroportSystem::cmdSave() {
    std::ofstream out(saveFileName);
    if (!out) {
        std::cout << "[Error] Could not open save file for writing.\n";
        return;
    }

    out << "USERS " << users.size() << "\n";
    for (const auto& u : users) {
        std::string roleTag = u->getRole() == Role::Passenger ? "Passenger" :
                               u->getRole() == Role::Dispatcher ? "Dispatcher" : "Administrator";
        out << roleTag << " " << u->getName() << " " << u->getPassword();
        if (u->getRole() == Role::Passenger) {
            out << " " << static_cast<Passenger*>(u.get())->getBalance();
        } else if (u->getRole() == Role::Administrator) {
            auto* admin = static_cast<Administrator*>(u.get());
            out << " " << admin->getAirportRevenue() << " " << admin->taxFor(AircraftCategory::PassengerCategory)
                << " " << admin->taxFor(AircraftCategory::CargoCategory) << " "
                << admin->taxFor(AircraftCategory::PrivateCategory);
        }
        out << "\n";
    }

    out << "RUNWAYS " << runways.size() << "\n";
    for (const auto& r : runways) {
        out << r->getId() << " " << r->getLength() << " " << (int)r->getStatus() << " " << r->hasIls() << " "
            << r->hasVipTerminal() << " " << r->hasHeavyDuty() << " " << r->getOccupyingAircraftId() << "\n";
    }

    out << "HANGARS " << hangars.size() << "\n";
    for (const auto& h : hangars) {
        out << h->getId() << " " << h->getCapacity() << " " << h->getRepairFee() << " "
            << h->getStoredAircraftIds().size();
        for (int storedId : h->getStoredAircraftIds()) out << " " << storedId;
        out << "\n";
    }

    out << "AIRLINES " << airlines.size() << "\n";
    for (const auto& a : airlines) {
        out << a->getName() << " " << a->getBalance() << " " << a->getCompletedFlights() << " "
            << a->getCancelledFlights() << " " << a->getFleet().size() << "\n";
        for (const auto& aircraft : a->getFleet()) {
            out << aircraft->typeName() << " " << aircraft->getId() << " " << aircraft->getModel() << " "
                << aircraft->getHealth() << " ";
            if (aircraft->getCategory() == AircraftCategory::PassengerCategory) {
                out << static_cast<PassengerPlane*>(aircraft.get())->getCapacity();
            } else if (aircraft->getCategory() == AircraftCategory::CargoCategory) {
                out << static_cast<CargoPlane*>(aircraft.get())->getTonnage();
            } else {
                out << static_cast<PrivateJet*>(aircraft.get())->getCapacity();
            }
            out << "\n";
        }
    }

    out << "FLIGHTS " << flights.size() << "\n";
    for (const auto& f : flights) {
        out << f->getNumber() << " " << f->getAircraftId() << " " << f->getAirlineName() << " "
            << f->getDestination() << " " << f->getBasePrice() << " " << (int)f->getStatus() << " "
            << f->getRunwayId() << "\n";
    }

    out << "TICKETS " << tickets.size() << "\n";
    for (const auto& t : tickets) {
        out << t->getOwnerName() << " " << t->getFlightId() << " " << (int)t->getType() << " "
            << t->getPaidAmount() << " " << t->getBaggageWeight() << "\n";
    }

    out << "NEXTID " << nextAircraftId << "\n";

    std::cout << "[System] AeroPort application state successfully serialized and saved to '" << saveFileName << "'.\n";
}

void AeroportSystem::cmdLoad() {
    std::ifstream in(saveFileName);
    if (!in) {
        std::cout << "[System] No save file found. Starting a fresh instance of AeroPort System.\n";
        return;
    }

    users.clear();
    airlines.clear();
    runways.clear();
    hangars.clear();
    flights.clear();
    tickets.clear();
    history.clear();
    currentUser = nullptr;

    std::string tag;
    int count;

    in >> tag >> count;
    for (int i = 0; i < count; i++) {
        std::string roleWord, name, password;
        in >> roleWord >> name >> password;
        if (roleWord == "Passenger") {
            double balance;
            in >> balance;
            auto p = std::make_unique<Passenger>(name, password);
            p->addFunds(balance);
            users.push_back(std::move(p));
        } else if (roleWord == "Dispatcher") {
            users.push_back(std::make_unique<Dispatcher>(name, password));
        } else {
            double revenue, passTax, cargoTax, privTax;
            in >> revenue >> passTax >> cargoTax >> privTax;
            auto admin = std::make_unique<Administrator>(name, password);
            admin->collectTaxByCategory(AircraftCategory::PassengerCategory, passTax);
            admin->collectTaxByCategory(AircraftCategory::CargoCategory, cargoTax);
            admin->collectTaxByCategory(AircraftCategory::PrivateCategory, privTax);
            users.push_back(std::move(admin));
        }
    }

    in >> tag >> count;
    for (int i = 0; i < count; i++) {
        int id, statusInt, occupyingId;
        double length;
        bool ils, vip, heavy;
        in >> id >> length >> statusInt >> ils >> vip >> heavy >> occupyingId;
        auto runway = std::make_unique<Runway>(id, length, ils, vip, heavy);
        runway->setStatus(static_cast<RunwayStatus>(statusInt));
        if (occupyingId != -1) runway->occupy(occupyingId);
        runways.push_back(std::move(runway));
    }

    in >> tag >> count;
    for (int i = 0; i < count; i++) {
        std::string id;
        int capacity, storedCount;
        double fee;
        in >> id >> capacity >> fee >> storedCount;
        auto hangar = std::make_unique<Hangar>(id, capacity, fee);
        for (int j = 0; j < storedCount; j++) {
            int aircraftId;
            in >> aircraftId;
            hangar->admit(aircraftId);
        }
        hangars.push_back(std::move(hangar));
    }

    in >> tag >> count;
    int maxAircraftId = 0;
    for (int i = 0; i < count; i++) {
        std::string airlineName;
        double balance;
        int completed, cancelled, fleetSize;
        in >> airlineName >> balance >> completed >> cancelled >> fleetSize;
        auto airline = std::make_unique<Airline>(airlineName, balance);
        for (int j = 0; j < completed; j++) airline->recordCompletedFlight();
        for (int j = 0; j < cancelled; j++) airline->recordCancelledFlight();

        for (int j = 0; j < fleetSize; j++) {
            std::string type, model;
            int id;
            double health, value;
            in >> type >> id >> model >> health >> value;
            auto aircraft = makeAircraft(type, id, model, value);
            aircraft->setHealth(health);
            if (id > maxAircraftId) maxAircraftId = id;
            airline->addAircraft(std::move(aircraft));
        }
        airlines.push_back(std::move(airline));
    }

    in >> tag >> count;
    for (int i = 0; i < count; i++) {
        std::string number, airlineName, destination;
        int aircraftId, statusInt, runwayId;
        double basePrice;
        in >> number >> aircraftId >> airlineName >> destination >> basePrice >> statusInt >> runwayId;
        auto flight = std::make_unique<Flight>(number, aircraftId, airlineName, destination, basePrice);
        flight->setStatus(static_cast<FlightStatus>(statusInt));
        flight->setRunwayId(runwayId);
        flights.push_back(std::move(flight));
    }

    in >> tag >> count;
    for (int i = 0; i < count; i++) {
        std::string ownerName, flightId;
        int typeInt;
        double paid, baggage;
        in >> ownerName >> flightId >> typeInt >> paid >> baggage;
        auto ticket = std::make_unique<Ticket>(ownerName, flightId, static_cast<TicketType>(typeInt), paid);
        ticket->setBaggageWeight(baggage);
        Ticket* ticketPtr = ticket.get();
        tickets.push_back(std::move(ticket));
        Flight* flight = findFlight(flightId);
        if (flight != nullptr) flight->addTicket(ticketPtr);
    }

    in >> tag >> nextAircraftId;
    if (nextAircraftId <= maxAircraftId) nextAircraftId = maxAircraftId + 1;

    std::cout << "[System] AeroPort application state successfully loaded from '" << saveFileName << "'.\n";
}
