#include "Ticket.h"
#include <stdexcept>

std::string ticketTypeToString(TicketType type) {
    switch (type) {
        case TicketType::Standard: return "Standard";
        case TicketType::LastMinute: return "LastMinute";
        case TicketType::VIP: return "VIP";
    }
    return "Unknown";
}

TicketType ticketTypeFromString(const std::string& text) {
    if (text == "Standard") return TicketType::Standard;
    if (text == "LastMinute") return TicketType::LastMinute;
    if (text == "VIP") return TicketType::VIP;
    throw std::invalid_argument("Unknown ticket type: " + text);
}

Ticket::Ticket(std::string ownerName, std::string flightId, TicketType type, double paidAmount)
    : ownerName(std::move(ownerName)), flightId(std::move(flightId)), type(type), paidAmount(paidAmount) {
    if (type == TicketType::VIP) {
        baggageWeight = 20.0;
    }
}

double Ticket::refundAmount() const {
    if (!isRefundable()) return 0.0;
    return paidAmount;
}
