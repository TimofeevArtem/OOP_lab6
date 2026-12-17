
#include <gtest/gtest.h>

#include <memory>
#include <utility>
#include <stdexcept>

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

// ==================== PASSENGER ====================

TEST(PassengerTest, Constructor)
{
    Passenger passenger("Ivan Ivanov", "P001");

    EXPECT_EQ(passenger.getName(), "Ivan Ivanov");
    EXPECT_EQ(passenger.getId(), "P001");
}

TEST(PassengerTest, CopyConstructor)
{
    Passenger passenger1("Ivan Ivanov", "P001");
    Passenger passenger2(passenger1);

    EXPECT_TRUE(passenger1 == passenger2);
}

TEST(PassengerTest, CopyAssignment)
{
    Passenger passenger1("Ivan Ivanov", "P001");
    Passenger passenger2("Petr Petrov", "P002");

    passenger2 = passenger1;

    EXPECT_TRUE(passenger1 == passenger2);
}

TEST(PassengerTest, Equality)
{
    Passenger passenger1("Ivan Ivanov", "P001");
    Passenger passenger2("Ivan Ivanov", "P001");
    Passenger passenger3("Petr Petrov", "P002");

    EXPECT_TRUE(passenger1 == passenger2);
    EXPECT_FALSE(passenger1 == passenger3);
}

// ==================== FLIGHT ====================

TEST(FlightTest, Constructor)
{
    Flight flight("Aeroflot", "SU100", "10:30",
                  "Moscow", "London", 180);

    EXPECT_EQ(flight.getAirline(), "Aeroflot");
    EXPECT_EQ(flight.getNumber(), "SU100");
    EXPECT_EQ(flight.getTime(), "10:30");
    EXPECT_EQ(flight.getFrom(), "Moscow");
    EXPECT_EQ(flight.getTo(), "London");
    EXPECT_EQ(flight.getSeats(), 180);
}

TEST(FlightTest, CopyConstructor)
{
    Flight flight1("Aeroflot", "SU100", "10:30",
                   "Moscow", "London", 180);

    Flight flight2(flight1);

    EXPECT_TRUE(flight1 == flight2);
}

TEST(FlightTest, Equality)
{
    Flight flight1("Aeroflot", "SU100", "10:30",
                   "Moscow", "London", 180);

    Flight flight2("Aeroflot", "SU100", "10:30",
                   "Moscow", "London", 180);

    Flight flight3("Lufthansa", "LH300", "18:45",
                   "Berlin", "Moscow", 200);

    EXPECT_TRUE(flight1 == flight2);
    EXPECT_FALSE(flight1 == flight3);
}

// ==================== TICKETS ====================

TEST(TicketTest, EconomyTicketClass)
{
    std::shared_ptr<Passenger> passenger =
        std::make_shared<Passenger>("Ivan Ivanov", "P001");

    std::shared_ptr<Flight> flight =
        std::make_shared<Flight>("Aeroflot", "SU100", "10:30",
                                 "Moscow", "London", 180);

    EconomyTicket ticket("T001", flight, passenger, true);

    EXPECT_EQ(ticket.getClass(), 0);
}

TEST(TicketTest, BusinessTicketClass)
{
    std::shared_ptr<Passenger> passenger =
        std::make_shared<Passenger>("Ivan Ivanov", "P001");

    std::shared_ptr<Flight> flight =
        std::make_shared<Flight>("Aeroflot", "SU100", "10:30",
                                 "Moscow", "London", 180);

    BusinessTicket ticket("T002", flight, passenger, true);

    EXPECT_EQ(ticket.getClass(), 1);
}

TEST(TicketTest, TicketInformation)
{
    std::shared_ptr<Passenger> passenger =
        std::make_shared<Passenger>("Ivan Ivanov", "P001");

    std::shared_ptr<Flight> flight =
        std::make_shared<Flight>("Aeroflot", "SU100", "10:30",
                                 "Moscow", "London", 180);

    EconomyTicket ticket("T001", flight, passenger, true);

    EXPECT_EQ(ticket.getTicketNumber(), "T001");
    EXPECT_EQ(ticket.getFrom(), "Moscow");
    EXPECT_EQ(ticket.getTo(), "London");
    EXPECT_TRUE(ticket.isReserved());
}

TEST(TicketTest, WeakPointers)
{
    std::shared_ptr<Passenger> passenger =
        std::make_shared<Passenger>("Ivan Ivanov", "P001");

    std::shared_ptr<Flight> flight =
        std::make_shared<Flight>("Aeroflot", "SU100", "10:30",
                                 "Moscow", "London", 180);

    EconomyTicket ticket("T001", flight, passenger, true);

    EXPECT_FALSE(ticket.getFlight().expired());
    EXPECT_FALSE(ticket.getOwner().expired());
}

// ==================== BOOKING ====================

TEST(BookingTest, Constructor)
{
    std::shared_ptr<Passenger> passenger =
        std::make_shared<Passenger>("Ivan Ivanov", "P001");

    std::shared_ptr<Flight> flight =
        std::make_shared<Flight>("Aeroflot", "SU100", "10:30",
                                 "Moscow", "London", 180);

    Booking booking(
        std::make_unique<EconomyTicket>(
            "T001", flight, passenger, true
        )
    );

    EXPECT_NE(booking.getTicket(), nullptr);
    EXPECT_EQ(booking.getTicketNumber(), "T001");
}

TEST(BookingTest, UnreservedTicketThrows)
{
    std::shared_ptr<Passenger> passenger =
        std::make_shared<Passenger>("Ivan Ivanov", "P001");

    std::shared_ptr<Flight> flight =
        std::make_shared<Flight>("Aeroflot", "SU100", "10:30",
                                 "Moscow", "London", 180);

    EXPECT_THROW(
        Booking(
            std::make_unique<EconomyTicket>(
                "T002", flight, passenger, false
            )
        ),
        std::invalid_argument
    );
}

TEST(BookingTest, MoveConstructor)
{
    std::shared_ptr<Passenger> passenger =
        std::make_shared<Passenger>("Ivan Ivanov", "P001");

    std::shared_ptr<Flight> flight =
        std::make_shared<Flight>("Aeroflot", "SU100", "10:30",
                                 "Moscow", "London", 180);

    Booking booking1(
        std::make_unique<EconomyTicket>(
            "T001", flight, passenger, true
        )
    );

    Booking booking2(std::move(booking1));

    EXPECT_NE(booking2.getTicket(), nullptr);
    EXPECT_EQ(booking2.getTicketNumber(), "T001");
    EXPECT_EQ(booking1.getTicket(), nullptr);
}

// ==================== PASSENGERS TABLE ====================

TEST(PassengersTableTest, AddPassenger)
{
    PassengersTable table;

    std::shared_ptr<Passenger> passenger =
        std::make_shared<Passenger>("Ivan Ivanov", "P001");

    EXPECT_TRUE(table.add(passenger));
    EXPECT_EQ(table.size(), 1);
}

TEST(PassengersTableTest, FindPassenger)
{
    PassengersTable table;

    std::shared_ptr<Passenger> passenger =
        std::make_shared<Passenger>("Ivan Ivanov", "P001");

    table.add(passenger);

    EXPECT_EQ(table.findPassenger(passenger), 0);
}

TEST(PassengersTableTest, GetPassenger)
{
    PassengersTable table;

    std::shared_ptr<Passenger> passenger =
        std::make_shared<Passenger>("Ivan Ivanov", "P001");

    table.add(passenger);

    EXPECT_EQ(table.get(0).lock(), passenger);
    EXPECT_TRUE(table.get(1).expired());
}

TEST(PassengersTableTest, RemovePassenger)
{
    PassengersTable table;

    std::shared_ptr<Passenger> passenger =
        std::make_shared<Passenger>("Ivan Ivanov", "P001");

    table.add(passenger);

    EXPECT_TRUE(table.remove(0));
    EXPECT_EQ(table.size(), 0);
    EXPECT_FALSE(table.remove(0));
}

// ==================== FLIGHTS TABLE ====================

TEST(FlightsTableTest, AddFlight)
{
    FlightsTable table;

    std::shared_ptr<Flight> flight =
        std::make_shared<Flight>("Aeroflot", "SU100", "10:30",
                                 "Moscow", "London", 180);

    EXPECT_TRUE(table.add(flight));
    EXPECT_EQ(table.size(), 1);
}

TEST(FlightsTableTest, FindFlight)
{
    FlightsTable table;

    std::shared_ptr<Flight> flight =
        std::make_shared<Flight>("Aeroflot", "SU100", "10:30",
                                 "Moscow", "London", 180);

    table.add(flight);

    EXPECT_EQ(table.findFlight(flight), 0);
}

TEST(FlightsTableTest, GetFlight)
{
    FlightsTable table;

    std::shared_ptr<Flight> flight =
        std::make_shared<Flight>("Aeroflot", "SU100", "10:30",
                                 "Moscow", "London", 180);

    table.add(flight);

    EXPECT_EQ(table.get(0).lock(), flight);
    EXPECT_TRUE(table.get(1).expired());
}

TEST(FlightsTableTest, RemoveFlight)
{
    FlightsTable table;

    std::shared_ptr<Flight> flight =
        std::make_shared<Flight>("Aeroflot", "SU100", "10:30",
                                 "Moscow", "London", 180);

    table.add(flight);

    EXPECT_TRUE(table.remove(0));
    EXPECT_EQ(table.size(), 0);
    EXPECT_FALSE(table.remove(0));
}

// ==================== BOOKINGS TABLE ====================

TEST(BookingsTableTest, AddBooking)
{
    BookingsTable table;

    std::shared_ptr<Passenger> passenger =
        std::make_shared<Passenger>("Ivan Ivanov", "P001");

    std::shared_ptr<Flight> flight =
        std::make_shared<Flight>("Aeroflot", "SU100", "10:30",
                                 "Moscow", "London", 180);

    std::shared_ptr<Booking> booking =
        std::make_shared<Booking>(
            std::make_unique<EconomyTicket>(
                "T001", flight, passenger, true
            )
        );

    EXPECT_TRUE(table.add(booking));
    EXPECT_EQ(table.size(), 1);
}

TEST(BookingsTableTest, FindBooking)
{
    BookingsTable table;

    std::shared_ptr<Passenger> passenger =
        std::make_shared<Passenger>("Ivan Ivanov", "P001");

    std::shared_ptr<Flight> flight =
        std::make_shared<Flight>("Aeroflot", "SU100", "10:30",
                                 "Moscow", "London", 180);

    std::shared_ptr<Booking> booking =
        std::make_shared<Booking>(
            std::make_unique<EconomyTicket>(
                "T001", flight, passenger, true
            )
        );

    table.add(booking);

    EXPECT_EQ(table.findBooking(booking), 0);
}

TEST(BookingsTableTest, GetBooking)
{
    BookingsTable table;

    std::shared_ptr<Passenger> passenger =
        std::make_shared<Passenger>("Ivan Ivanov", "P001");

    std::shared_ptr<Flight> flight =
        std::make_shared<Flight>("Aeroflot", "SU100", "10:30",
                                 "Moscow", "London", 180);

    std::shared_ptr<Booking> booking =
        std::make_shared<Booking>(
            std::make_unique<EconomyTicket>(
                "T001", flight, passenger, true
            )
        );

    table.add(booking);

    EXPECT_EQ(table.get(0).lock(), booking);
    EXPECT_TRUE(table.get(1).expired());
}

TEST(BookingsTableTest, RemoveBooking)
{
    BookingsTable table;

    std::shared_ptr<Passenger> passenger =
        std::make_shared<Passenger>("Ivan Ivanov", "P001");

    std::shared_ptr<Flight> flight =
        std::make_shared<Flight>("Aeroflot", "SU100", "10:30",
                                 "Moscow", "London", 180);

    std::shared_ptr<Booking> booking =
        std::make_shared<Booking>(
            std::make_unique<EconomyTicket>(
                "T001", flight, passenger, true
            )
        );

    table.add(booking);

    EXPECT_TRUE(table.remove(0));
    EXPECT_EQ(table.size(), 0);
    EXPECT_FALSE(table.remove(0));
}

// ==================== SEARCH ====================

TEST(DirectionSearchTest, FindByDirection)
{
    FlightsTable flightsTable;

    std::shared_ptr<Flight> flight1 =
        std::make_shared<Flight>("Aeroflot", "SU100", "10:30",
                                 "Moscow", "London", 180);

    std::shared_ptr<Flight> flight2 =
        std::make_shared<Flight>("Lufthansa", "LH300", "18:45",
                                 "Berlin", "Moscow", 200);

    flightsTable.add(flight1);
    flightsTable.add(flight2);

    DirectionSearch search("Moscow", "London");

    std::vector<std::weak_ptr<Flight>> result =
        search.find(flightsTable);

    ASSERT_EQ(result.size(), 1);
    EXPECT_EQ(result[0].lock(), flight1);
}

TEST(NameSearchTest, FindByPassengerName)
{
    FlightsTable flightsTable;
    BookingsTable bookingsTable;

    std::shared_ptr<Passenger> passenger =
        std::make_shared<Passenger>("Ivan Ivanov", "P001");

    std::shared_ptr<Flight> flight =
        std::make_shared<Flight>("Aeroflot", "SU100", "10:30",
                                 "Moscow", "London", 180);

    flightsTable.add(flight);

    std::shared_ptr<Booking> booking =
        std::make_shared<Booking>(
            std::make_unique<EconomyTicket>(
                "T001", flight, passenger, true
            )
        );

    bookingsTable.add(booking);

    NameSearch search("Ivan Ivanov");

    std::vector<std::weak_ptr<Flight>> result =
        search.find(flightsTable, bookingsTable);

    ASSERT_EQ(result.size(), 1);
    EXPECT_EQ(result[0].lock(), flight);
}
