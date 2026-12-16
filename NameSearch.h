#pragma once
#include "Search.h"
#include <string>

class BookingsTable;
class FlightsTable;

class NameSearch : public SearchService{
public:
    NameSearch(const std::string& name);
    std::vector<std::shared_ptr<Flight>> find(const FlightsTable& flightsTable, const BookingsTable& bookingsTable) const override;
private:
    std::string name_;
};