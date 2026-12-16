#pragma once

#include <vector>
#include <memory>

class FlightsTable;
class BookingsTable;
class PassengersTable;

class SearchService {
public:
    virtual ~SearchService();
    virtual std::vector<std::weak_ptr<Flight>> find(const FlightsTable& flightsTable, const BookingsTable& bookingsTable const PassengersTable& passengersTable) const = 0;
};