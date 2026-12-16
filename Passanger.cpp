#include <iostream>
#include "Passenger.h"
#include <utility>
#include <string>
#include <cstddef>
#include <memory>

Passenger::Passenger(std::string name, std::string id){
    name_ = name;
    id_ = id;
}

Passenger::Passenger(const Passenger& passenger){
    name_ = passenger.name_;
    id_ = passenger.id_;
}

Passenger::Passenger(Passenger&& passenger) noexcept{
    name_ = std::move(passenger.name_);
    id_ = std::move(passenger.id_);
}

Passenger& Passenger::operator=(const Passenger& passenger){
    if (this == &passenger){
        return *this;
    }

    name_ = passenger.name_;
    id_ = passenger.id_;

    return *this;
}

Passenger& Passenger::operator=(Passenger&& passenger) noexcept{
    if (this == &passenger){
        return *this;
    }

    name_ = std::move(passenger.name_);
    id_ = std::move(passenger.id_);

    return *this;
}

Passenger::~Passenger() = default;

std::string Passenger::get_name() const{
    return name_;
}

std::string Passenger::get_id() const{
    return id_;
}

bool Passenger::operator==(const Passenger& passenger) const{
    return (name_ == passenger.name_ && id_ == passenger.id_);
}

std::ostream& operator<<(std::ostream& os, const Passenger& passenger){
    os << "__________________\n";
    os << "Passenger:\n";
    os << "Name: " << passenger.name_ << '\n';
    os << "ID: " << passenger.id_ << '\n';
    os << "__________________\n";
    return os;
}