#include "Ticket.h"
#include "Flight.h"
#include <utility>
#include <string>
#include <cstddef>
#include <memory>


Ticket::~Ticket() = default;

std::weak_ptr<Flight> Ticket::getFlight() const{
    return flight_;
}

std::weak_ptr<Passenger> Ticket::getOwner() const{
    return passenger_;
}

std::string Ticket::getFrom() const{
    return flight_.lock()->getFrom();
}

std::string Ticket::getTo() const{
    return flight_.lock()->getTo();
}

std::string Ticket::getTicketNumber() const{
    return ticketNumber_;
}

bool Ticket::isReserved() const{
    return reserved_;
}