#include "Flight.h"
#include <iostream>
#include <utility>
#include <string>
#include <cstddef>
#include <memory>


Flight::Flight(std::string airline, std::string number, std::string time, std::string from, std::string to, int seats){
    airline_ = airline;
    number_ = number;
    time_ = time;
    from_ = from;
    to_ = to;
    seats_ = seats;
    free_seats_ = seats;
}

Flight::Flight(const Flight& flight){
    airline_ = flight.airline_;
    number_ = flight.number_;
    time_ = flight.time_;
    from_ = flight.from_;
    to_ = flight.to_;
    seats_ = flight.seats_;
    free_seats_ = flight.free_seats_;
}

Flight::Flight(Flight&& flight) noexcept{
    airline_ = std::move(flight.airline_);
    number_ = std::move(flight.number_);
    time_ = std::move(flight.time_);
    from_ = std::move(flight.from_);
    to_ = std::move(flight.to_);
    seats_ = std::move(flight.seats_);
    free_seats_ = std::move(flight.free_seats_);
}

Flight& Flight::operator=(const Flight& flight){
    if (this == &flight){
        return *this;
    }

    airline_ = flight.airline_;
    number_ = flight.number_;
    time_ = flight.time_;
    from_ = flight.from_;
    to_ = flight.to_;
    seats_ = flight.seats_;
    free_seats_ = flight.free_seats_;

    return *this;
}

Flight& Flight::operator=(Flight&& flight) noexcept{
    if (this == &flight){
        return *this;
    }

    airline_ = std::move(flight.airline_);
    number_ = std::move(flight.number_);
    time_ = std::move(flight.time_);
    from_ = std::move(flight.from_);
    to_ = std::move(flight.to_);
    seats_ = std::move(flight.seats_);
    free_seats_ = std::move(flight.free_seats_);

    return *this;
}

Flight::~Flight() = default;

std::string Flight::getAirline() const{
    return airline_;
}

std::string Flight::getNumber() const{
    return number_;
}

std::string Flight::getTime() const{
    return time_;
}

std::string Flight::getFrom() const{
    return from_;
}

std::string Flight::getTo() const{
    return to_;
}

int Flight::getSeats() const{
    return seats_;
}

bool Flight::operator==(const Flight& flight) const{
    return (airline_ == flight.airline_ && number_ == flight.number_);
}

std::ostream& operator<<(std::ostream& os, const Flight& flight){
    os << "__________________\n";
    os << "Flight:\n";
    os << "Airline: " << flight.airline_ << '\n';
    os << "Number: " << flight.number_ << '\n';
    os << "Time: " << flight.time_ << '\n';
    os << "From: " << flight.from_ '\n';
    os << "To: " << flight.to_ << '\n';
    os << "Total seats: " << flight.seats_ << '\n';
    os <<  "__________________\n";
    return os;
}