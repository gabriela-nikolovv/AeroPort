#pragma once
#include <string>

enum class TicketType { Standard, LastMinute, VIP };

std::string ticketTypeToString(TicketType type);
TicketType ticketTypeFromString(const std::string& text);

// A Ticket is generated on a successful purchase. For Cargo flights, one Ticket
// represents a reservation of 1 ton of cargo space (the "passenger" is a business client).
class Ticket {
public:
    Ticket(std::string ownerName, std::string flightId, TicketType type, double paidAmount);

    const std::string& getOwnerName() const { return ownerName; }
    const std::string& getFlightId() const { return flightId; }
    TicketType getType() const { return type; }
    double getPaidAmount() const { return paidAmount; }
    double getBaggageWeight() const { return baggageWeight; }

    void setType(TicketType newType) { type = newType; }
    void setPaidAmount(double amount) { paidAmount = amount; }
    void addBaggage(double kg) { baggageWeight += kg; }
    void setBaggageWeight(double kg) { baggageWeight = kg; }

    bool isRefundable() const { return type != TicketType::LastMinute; }
    double refundAmount() const;

private:
    std::string ownerName;
    std::string flightId;
    TicketType type;
    double paidAmount;
    double baggageWeight = 0.0;
};
