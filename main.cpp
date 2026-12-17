#include <iostream>
#include <memory>
#include <utility>
#include <vector>

#include "Passenger.h"
#include "Flight.h"
#include "Ticket.h"
#include "EconomyTicket.h"
#include "BusinessTicket.h"
#include "Booking.h"

#include "PassengersTable.h"
#include "FlightsTable.h"
#include "BookingsTable.h"

#include "NameSearch.h"
#include "DirectionSearch.h"

int main(){
    std::cout << "========== PASSENGERS ==========\n";

    Passenger pas1("Ivan Ivanov", "P001");
    Passenger pas2("Petr Petrov", "P002");
    Passenger pas3("Alex Smirnov", "P003");

    std::cout << "1: " << pas1 << '\n';
    std::cout << "2: " << pas2 << '\n';
    std::cout << "3: " << pas3 << '\n';

    Passenger pas4(pas1);
    std::cout << "4 (copy): " << pas4 << '\n';

    Passenger pas5(std::move(pas3));
    std::cout << "5 (move): " << pas5 << '\n';

    std::cout << "1 == 2: " << (pas1 == pas2) << '\n';
    std::cout << "1 == 4: " << (pas1 == pas4) << '\n';

    std::cout << "========== FLIGHTS ==========\n";

    Flight flight1("Aeroflot", "SU100", "10:30", "Moscow", "London", 180);
    Flight flight2("British Airways", "BA200", "14:00", "London", "Paris", 150);
    Flight flight3("Lufthansa", "LH300", "18:45", "Berlin", "Moscow", 200);

    std::cout << "1: " << flight1 << '\n';
    std::cout << "2: " << flight2 << '\n';
    std::cout << "3: " << flight3 << '\n';

    Flight flight4(flight1);
    std::cout << "4 (copy): " << flight4 << '\n';

    Flight flight5(std::move(flight2));
    std::cout << "5 (move): " << flight5 << '\n';

    std::cout << "1 == 3: " << (flight1 == flight3) << '\n';
    std::cout << "1 == 4: " << (flight1 == flight4) << '\n';

    std::cout << "========== TABLES ==========\n";

    PassengersTable passengersTable;
    FlightsTable flightsTable;
    BookingsTable bookingsTable;

    passengersTable.add(std::make_shared<Passenger>(pas1));
    passengersTable.add(std::make_shared<Passenger>(pas4));
    passengersTable.add(std::make_shared<Passenger>(pas5));
    flightsTable.add(std::make_shared<Flight>(flight1));
    flightsTable.add(std::make_shared<Flight>(flight3));
    flightsTable.add(std::make_shared<Flight>(flight4));

    std::cout << "Passengers:\n" << passengersTable;
    std::cout << "Flights:\n" << flightsTable;

    std::cout << "Passengers size: " << passengersTable.size() << '\n';

    std::cout << "Flights size: " << flightsTable.size() << '\n';

    std::cout << "========== GET POINTERS ==========\n";

    std::shared_ptr<Passenger> pasPtr1 = passengersTable.get(0).lock();
    std::shared_ptr<Passenger> pasPtr2 = passengersTable.get(1).lock();
    std::shared_ptr<Passenger> pasPtr3 = passengersTable.get(2).lock();
    std::shared_ptr<Flight> flightPtr1 = flightsTable.get(0).lock();
    std::shared_ptr<Flight> flightPtr2 = flightsTable.get(1).lock();
    std::shared_ptr<Flight> flightPtr3 = flightsTable.get(2).lock();

    std::cout << "========== TICKETS ==========\n";

    EconomyTicket ticket1{"T001", flightPtr1, pasPtr1, 1};
    BusinessTicket ticket2{"T002", flightPtr2, pasPtr2, 1};
    EconomyTicket ticket3{"T003", flightPtr1, pasPtr3, 0};
    BusinessTicket ticket4{"T004", flightPtr3, pasPtr1, 0};

    std::cout << "Ticket 1: " << ticket1.getTicketNumber() << '\n';
    std::cout << "Class: " << ticket1.getClass() << '\n';
    std::cout << "Reserved: " << ticket1.isReserved() << '\n';
    std::cout << "From: " << ticket1.getFrom() << '\n';
    std::cout << "To: " << ticket1.getTo() << '\n';
    std::cout << "Ticket 2: " << ticket2.getTicketNumber() << '\n';
    std::cout << "Class: " << ticket2.getClass() << '\n';

    std::cout << "========== BOOKINGS ==========\n";

    try{
        Booking booking1(std::make_unique<EconomyTicket>("T001", flightPtr1, pasPtr1, true));
        std::cout << "Booking 1 created\n";
        bookingsTable.add(std::make_shared<Booking>(std::move(booking1)));
    }
    catch (const std::invalid_argument& error){
        std::cout << "Booking 1: " << error.what() << '\n';
    }

    try{
        Booking booking2(std::make_unique<BusinessTicket>("T002", flightPtr2, pasPtr2, true));
        std::cout << "Booking 2 created\n";
        bookingsTable.add(std::make_shared<Booking>(std::move(booking2)));
    }
    catch (const std::invalid_argument& error){
        std::cout << "Booking 2: " << error.what() << '\n';
    }

    try{
        Booking booking3(std::make_unique<EconomyTicket>("T003", flightPtr1, pasPtr3, false));
        bookingsTable.add(std::make_shared<Booking>(std::move(booking3)));
    }
    catch (const std::invalid_argument& error){
        std::cout << "Booking 3: " << error.what() << '\n';
    }

    try{
        Booking booking4(std::make_unique<BusinessTicket>("T004", flightPtr3, pasPtr1, false));
        bookingsTable.add(std::make_shared<Booking>(std::move(booking4)));
    }
    catch (const std::invalid_argument& error){
        std::cout << "Booking 4: " << error.what() << '\n';
    }

    std::cout << "Bookings:\n" << bookingsTable;
    std::cout << "Bookings size: " << bookingsTable.size() << '\n';

    std::cout << "========== TABLE OPERATIONS ==========\n";

    std::cout << "Add existing passenger: " << passengersTable.add(pasPtr1) << '\n';
    std::cout << "Find passenger: " << passengersTable.findPassenger(pasPtr1) << '\n';
    std::cout << "Find flight: " << flightsTable.findFlight(flightPtr1) << '\n';
    std::cout << "Find booking: " << bookingsTable.findBooking(bookingsTable.get(0).lock()) << '\n';

    std::cout << "========== NAME SEARCH ==========\n";

    NameSearch nameSearch("Ivan Ivanov");

    std::vector<std::weak_ptr<Flight>> nameResults = nameSearch.find(flightsTable, bookingsTable);

    for(std::size_t i = 0; i < nameResults.size(); ++i){
        std::shared_ptr<Flight> flight = nameResults[i].lock();
        if (flight){
            std::cout << i + 1 << ": " << *flight << '\n';
        }
    }

    std::cout << "========== DIRECTION SEARCH ==========\n";

    DirectionSearch directionSearch("Moscow", "London");

    std::vector<std::weak_ptr<Flight>> directionResults = directionSearch.find(flightsTable);

    for(std::size_t i = 0; i < directionResults.size(); ++i){
        std::shared_ptr<Flight> flight = directionResults[i].lock();

        if (flight){
            std::cout << i + 1 << ": " << *flight << '\n';
        }
    }

    return 0;
}
