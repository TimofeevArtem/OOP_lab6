#include "DirectionSearch.h"
#include "FlightsTable.h"
#include "Flight.h"

DirectionSearch::DirectionSearch(std::string from, std::string to){
    from_ = from;
    to_ = to;
}

std::vector<std::weak_ptr<Flight>> DirectionSearch::find(const FlightsTable& flightsTable) const{
    std::vector<std::weak_ptr<Flight>> result;
    for(std::size_t i = 0; i < flightsTable.size(); i++){
        std::shared_ptr<Flight> flight = flightsTable.get(i).lock();

        if (flight && flight->getFrom() == from_ && flight->getTo() == to_){
            result.push_back(flight);
        }
    }
    return result;
}