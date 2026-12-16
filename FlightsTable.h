#pragma once
#include "Table.h"
#include <memory>
#include <vector>
#include <iostream>
#include <cstddef>

class Flight;

class FlightsTable : public Table{
public:
    FlightsTable();
    FlightsTable(FlightsTable&& flightsTable) noexcept;
    FlightsTable& operator=(FlightsTable&& flightsTable) noexcept;
    ~FlightsTable() override;

    bool add(const std::shared_ptr<Flight>& flight);
    bool remove(std::size_t index);
    int findFlight(const std::shared_ptr<Flight>& flight) const;

    std::weak_ptr<Flight> get(std::size_t index) const;
    std::size_t size() const;

    friend std::ostream& operator<<(std::ostream& os, const FlightsTable& flightsTable);

private:
    std::vector<std::shared_ptr<Flight>> flights_;
};