#pragma once
#include "Search.h"
#include <string>

class Flight;
class BookingsTable;
class FlightsTable;

class NameSearch : public Search{
public:
    NameSearch(const std::string& name);
    std::vector<std::weak_ptr<Flight>> find(const FlightsTable& flightsTable, const BookingsTable& bookingsTable) const;
private:
    std::string name_;
};