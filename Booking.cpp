#include "Booking.h"
#include <utility>
#include <string>
#include <cstddef>
#include <memory>

Booking::Booking(std::unique_ptr<Ticket> ticket){
    ticket_ = std::move(ticket);
}

Booking::Booking(Booking&& booking) noexcept{
    ticket_ = std::move(booking.ticket_);
}

Booking& Booking::operator=(Booking&& booking) noexcept{
    if (this != &booking){
        ticket_ = std::move(booking.ticket_);
    }
    return *this;
}

Booking::~Booking() = default;

std::weak_ptr<Flight> Booking::getFlight() const{
    return ticket_->getFlight();
}

std::weak_ptr<Passenger> Booking::getOwner() const{
    return ticket_->getOwner();
}

std::string Booking::getTicketNumber() const{
    return ticket_->getTicketNumber();
}

Ticket* Booking::getTicket(){
    return ticket_.get();
}

std::ostream& operator<<(std::ostream& os, const Booking& booking){
    os << "__________________\n";
    os << "Booking:\n";
    os << "Flight: " << booking.ticket_->getFlight() << '\n'
    os << "From: " << booking.ticket_->getFrom() << '\n';
    os << "To: " << booking.ticket_->getTo() << '\n';
    os << "Owner: " << booking.ticket_->getOwner() << '\n';
    os << "Ticket: " << booking.getTicketNumber() << '\n';
    os << "__________________\n";
    return os;
}