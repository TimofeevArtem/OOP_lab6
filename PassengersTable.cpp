#include "PassengersTable.h"
#include "Passenger.h"
#include <algorithm>
#include <utility>

PassengersTable::PassengersTable(){}

PassengersTable::PassengersTable(PassengersTable&& passengersTable) noexcept{
    passengers_ = std::move(passengersTable.passengers_);
}

PassengersTable& PassengersTable::operator=(PassengersTable&& passengersTable) noexcept{
    if (this != &passengersTable){
        passengers_ = std::move(passengersTable.passengers_);
    }
    return *this;
}

PassengersTable::~PassengersTable() = default;

bool PassengersTable::add(const std::shared_ptr<Passenger>& passenger){
    if (!passenger){
        return false;
    }

    if (findPassenger(passenger) != -1){
        return false;
    }

    passengers_.push_back(passenger);
    return true;
}

bool PassengersTable::remove(std::size_t index){
    if (index >= passengers_.size()){
        return false;
    }

    passengers_.erase(passengers_.begin() + index);
    return true;
}

int PassengersTable::findPassenger(const std::shared_ptr<Passenger>& passenger) const{
    for(std::size_t i = 0; i < passengers_.size(); i++){
        if (passengers_[i] == passenger){
            return i;
        }
    }

    return -1;
}

std::weak_ptr<Passenger> PassengersTable::get(std::size_t index) const{
    if (index >= passengers_.size()) {
        return {};
    }
    return passengers_[index];
}

std::size_t PassengersTable::size() const{
    return passengers_.size();
}

std::ostream& operator<<(std::ostream& os, const PassengersTable& passengers){
    for(std::size_t i = 0; i < passengers.passengers_.size(); i++){
        os << i << ": " << *passengers.passengers_[i] << '\n';
    }

    return os;
}