#pragma once
#include <utility>
#include <string>
#include <cstddef>
#include <memory>

class Passenger;
class Flight;
class Booking;

class Ticket{
public:
    virtual ~Ticket();

    virtual std::weak_ptr<Flight> getFlight() const;
    virtual std::size_t getClass() const = 0;
    virtual std::weak_ptr<Passenger> getOwner() const;
    virtual std::string getFrom() const;
    virtual std::string getTo() const;
    virtual std::string getTicketNumber() const;

    virtual bool isReserved() const;

protected:
    std::string ticketNumber_;
    std::weak_ptr<Flight> flight_;
    std::weak_ptr<Passenger> passenger_;
    bool reserved_;
};