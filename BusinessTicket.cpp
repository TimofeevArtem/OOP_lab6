#include "BusinessTicket.h"
#include <utility>
#include <string>
#include <cstddef>
#include <memory>

BusinessTicket::BusinessTicket(std::string ticketNumber, const std::shared_ptr<Flight>& flight, const std::shared_ptr<Passenger>& passenger, bool reserved){
    ticketNumber_ = ticketNumber;
    flight_ = flight;
    passenger_ = passenger;
    reserved_ = reserved;
}

BusinessTicket::~BusinessTicket() = default;

std::size_t BusinessTicket::getClass() const{
    return 1;
}