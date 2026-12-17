#include "BookingsTable.h"
#include "Booking.h"
#include <utility>

BookingsTable::BookingsTable(){}

BookingsTable::BookingsTable(BookingsTable&& bookingsTable) noexcept{
    bookings_ = std::move(bookingsTable.bookings_);
}

BookingsTable& BookingsTable::operator=(BookingsTable&& bookingsTable) noexcept{
    if (this != &bookingsTable){
        bookings_ = std::move(bookingsTable.bookings_);
    }
    return *this;
}

BookingsTable::~BookingsTable() = default;

bool BookingsTable::add(const std::shared_ptr<Booking>& booking){
    if (findBooking(booking) != -1){
        return false;
    }

    bookings_.push_back(booking);
    return true;
}

bool BookingsTable::remove(std::size_t index){
    if (index >= bookings_.size()){
        return false;
    }

    bookings_.erase(bookings_.begin() + index);
    return true;
}

std::size_t BookingsTable::findBooking(const std::shared_ptr<Booking>& booking) const{
    for(std::size_t i = 0; i < bookings_.size(); i++){
        if (bookings_[i] == booking){
            return i;
        }
    }
    return -1;
}

std::weak_ptr<Booking> BookingsTable::get(std::size_t index) const{
    if (index >= bookings_.size()){
        return nullptr;
    }
    return bookings_[index];
}

std::size_t BookingsTable::size() const{
    return bookings_.size();
}

std::ostream& operator<<(std::ostream& os, const BookingsTable& bookingsTable){
    for(std::size_t i = 0; i < bookingsTable.bookings_.size(); i++){
        os << i << ": " << *bookingsTable.bookings_[i] << '\n';
    }
    return os;
}