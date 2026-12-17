#include "NameSearch.h"
#include "FlightsTable.h"
#include "BookingsTable.h"
#include "Booking.h"
#include "Ticket.h"
#include "Passenger.h"
#include "Flight.h"

NameSearch::NameSearch(const std::string& name){
    name_ = name;
}

std::vector<std::weak_ptr<Flight>> NameSearch::find(const FlightsTable& flightsTable, const BookingsTable& bookingsTable) const{
    std::vector<std::weak_ptr<Flight>> result;

    for(std::size_t i = 0; i < bookingsTable.size(); i++){
        std::shared_ptr<Booking> booking = bookingsTable.get(i).lock();
        if (!booking || !booking->getTicket()){
            continue;
        }

        std::shared_ptr<Passenger> passenger = booking->getOwner().lock();
        if (!passenger || passenger->getName() != name_){
            continue;
        }

        std::shared_ptr<Flight> flight = booking->getFlight().lock();
        if (!flight){
            continue;
        }

        int alreadyExists = 0;

        for(std::size_t j = 0; j < result.size(); j++){
            std::shared_ptr<Flight> existing = result[j].lock();
            if (existing == flight){
                alreadyExists = 1;
                break;
            }
        }
        if (alreadyExists){
            continue;
        }

        for(std::size_t j = 0; j < flightsTable.size(); j++){
            std::shared_ptr<Flight> tableFlight = flightsTable.get(j).lock();

            if (tableFlight == flight){
                result.push_back(flight);
                break;
            }
        }
    }

    return result;
}