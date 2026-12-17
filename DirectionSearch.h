#pragma once
#include "Search.h"
#include <string>

class Flight;

class DirectionSearch : public Search{
public:
    DirectionSearch(std::string from, std::string to);
    std::vector<std::weak_ptr<Flight>> find(const FlightsTable& flightsTable) const;
private:
    std::string from_;
    std::string to_;
};