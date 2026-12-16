#include "FlightsTable.h"
#include "Flight.h"
#include <utility>

FlightsTable::FlightsTable(){}

FlightsTable::FlightsTable(FlightsTable&& flightsTable) noexcept{
    flights_ = std::move(flightsTable.flights_);
}

FlightsTable& FlightsTable::operator=(FlightsTable&& flightsTable) noexcept{
    if (this != &flightsTable){
        flights_ = std::move(flightsTable.flights_);
    }
    return *this;
}

FlightsTable::~FlightsTable() = default;

bool FlightsTable::add(const std::shared_ptr<Flight>& flight){
    if (findFlight(flight) != -1){
        return false;
    }

    flights_.push_back(flight);
    return true;
}

bool FlightsTable::remove(std::size_t index){
    if (index >= flights_.size()){
        return false;
    }

    flights_.erase(flights_.begin() + index);
    return true;
}

int FlightsTable::findFlight(const std::shared_ptr<Flight>& flight) const{
    for(std::size_t i = 0; i < flights_.size(); i++){
        if (flights_[i] == flight){
            return i;
        }
    }
    return -1;
}

std::weak_ptr<Flight> FlightsTable::get(std::size_t index) const{
    if (index >= flights_.size()){
        return nullptr;
    }
    return flights_[index];
}

std::size_t FlightsTable::size() const{
    return flights_.size();
}

std::ostream& operator<<(std::ostream& os, const FlightsTable& flightsTable){
    for(std::size_t i = 0; i < flightsTable.flights_.size(); i++){
        os << i << ": " << *flightsTable.flights_[i] << '\n';
    }
    return os;
}