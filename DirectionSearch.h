#pragma once
#include "Search.h"
#include <string>

class DirectionSearch : public Search{
public:
    DirectionSearch(std::string from, std::string to);
    std::vector<std::shared_ptr<Flight>> find(const FlightsTable& flightsTable) const override;
private:
    std::string from_;
    std::string to_;
};