#include "Ticket.h"
#include "EconomyTicket.h"
#include <utility>
#include <string>
#include <cstddef>
#include <memory>

EconomyTicket::EconomyTicket(std::string ticketNumber, const std::shared_ptr<Flight>& flight, const std::shared_ptr<Passenger>& passenger, bool reserved){
    ticketNumber_ = ticketNumber;
    flight_ = flight;
    passenger_ = passenger;
    reserved_ = reserved;
}

EconomyTicket::~EconomyTicket() = default;

std::size_t EconomyTicket::getClass() const{
    return 0;
}