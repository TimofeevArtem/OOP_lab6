#pragma once
#include "Entity.h"
#include <utility>
#include <string>
#include <cstddef>
#include <memory>

class Ticket;
class Flight;
class Passenger;

class Booking : public Entity{
public:
    Booking(std::unique_ptr<Ticket> ticket);
    Booking(Booking&& booking) noexcept;
    Booking& operator=(Booking&& booking) noexcept;
    ~Booking() override;

    std::weak_ptr<Flight> getFlight() const;
    std::weak_ptr<Passenger> getOwner() const;
    std::string getTicketNumber() const;
    Ticket* getTicket();

    friend std::ostream& operator<<(std::ostream& os, const Booking& booking);
private:
    std::unique_ptr<Ticket> ticket_;
};
