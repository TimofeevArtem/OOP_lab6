#pragma once

#include "Table.h"
#include <memory>
#include <vector>
#include <iostream>
#include <cstddef>

class Booking;

class BookingsTable : public Table{
public:
    BookingsTable();
    BookingsTable(BookingsTable&& bookingsTable) noexcept;
    BookingsTable& operator=(BookingsTable&& bookingsTable) noexcept;
    ~BookingsTable() override;

    bool add(const std::shared_ptr<Booking>& booking);
    bool remove(std::size_t index);
    int findBooking(const std::shared_ptr<Booking>& booking) const;

    std::weak_ptr<Booking> get(std::size_t index) const;
    std::size_t size() const;

    friend std::ostream& operator<<(std::ostream& os, const BookingsTable& bookingsTable);

private:
    std::vector<std::shared_ptr<Booking>> bookings_;
};