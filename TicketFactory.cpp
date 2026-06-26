#include "TicketFactory.h"

double TicketFactory::priceFor(TicketType type, double basePrice) {
    switch (type) {
        case TicketType::Standard: return basePrice;
        case TicketType::LastMinute: return basePrice * 0.5;
        case TicketType::VIP: return basePrice * 2.0;
    }
    return basePrice;
}

std::unique_ptr<Ticket> TicketFactory::createTicket(TicketType type, const std::string& ownerName,
                                                     const std::string& flightId, double basePrice) {
    double price = priceFor(type, basePrice);
    return std::make_unique<Ticket>(ownerName, flightId, type, price);
}
