#include "Booking.h"
#include "Ticket.h"
#include "Flight.h"
#include "Passenger.h"
#include <iostream>

Booking::Booking(std::unique_ptr<Ticket> ticket){
    if (!ticket || !ticket->isReserved()){
        throw std::invalid_argument("Ticket is not reserved");
    }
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
    std::shared_ptr<Flight> flight = booking.ticket_->getFlight().lock();
    std::shared_ptr<Passenger> passenger = booking.ticket_->getOwner().lock();
    os << "__________________\n";
    os << "Booking:\n";
    if (flight){
        os << "Flight: " << flight->getNumber() << '\n';
    }
    else{
        os << "Flight: unknown\n";
    }
    os << "From: " << booking.ticket_->getFrom() << '\n';
    os << "To: " << booking.ticket_->getTo() << '\n';
    if (passenger){
        os << "Owner: " << passenger->getName() << '\n';
    }
    else{
        os << "Owner: unknown\n";
    }
    os << "Ticket: " << booking.getTicketNumber() << '\n';
    os << "__________________\n";
    return os;
}