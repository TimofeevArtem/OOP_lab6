#pragma once
#include "Ticket.h"
#include <utility>
#include <string>
#include <cstddef>
#include <memory>

class BusinessTicket : public Ticket{
public:
    BusinessTicket(std::string ticketNumber, const std::shared_ptr<Flight>& flight, const std::shared_ptr<Passenger>& passenger, bool reserved);
    ~BusinessTicket() override;

    std::size_t getClass() const override;
};