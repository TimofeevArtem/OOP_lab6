#pragma once
#include "Ticket.h"
#include <utility>
#include <string>
#include <cstddef>
#include <memory>

class EconomyTicket : public Ticket{
public:
    EconomyTicket(std::string ticketNumber, const std::shared_ptr<Flight>& flight, const std::shared_ptr<Passenger>& passenger, bool reserved);
    ~EconomyTicket() override;

    std::size_t getClass() const override;
};