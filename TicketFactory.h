#pragma once
#include "Ticket.h"
#include <memory>
#include <string>

// DEFENSE NOTE: Factory Method pattern (assignment explicitly asks for a Design
// Pattern on book-ticket). Centralizes price calculation per ticket type so
// Passenger doesn't need to know pricing rules itself.
class TicketFactory {
public:
    static std::unique_ptr<Ticket> createTicket(TicketType type, const std::string& ownerName,
                                                  const std::string& flightId, double basePrice);

    static double priceFor(TicketType type, double basePrice);
};
