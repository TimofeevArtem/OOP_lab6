cmake_minimum_required(VERSION 3.16)
project(OOP_lab6 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(GTest REQUIRED)

enable_testing()

add_executable(main main.cpp Entity.cpp Passenger.cpp Flight.cpp Ticket.cpp EconomyTicket.cpp BusinessTicket.cpp Booking.cpp Table.cpp PassengersTable.cpp FlightsTable.cpp BookingsTable.cpp Search.cpp NameSearch.cpp DirectionSearch.cpp)
target_compile_options(main PRIVATE -Wall -Wextra -Wpedantic)

add_executable(airport_tests gtests.cpp Entity.cpp Passenger.cpp Flight.cpp Ticket.cpp EconomyTicket.cpp BusinessTicket.cpp Booking.cpp Table.cpp PassengersTable.cpp FlightsTable.cpp BookingsTable.cpp Search.cpp NameSearch.cpp DirectionSearch.cpp)

target_link_libraries(airport_tests PRIVATE GTest::gtest_main)

target_compile_options(airport_tests PRIVATE -Wall -Wextra -Wpedantic)

add_test(NAME airport_tests COMMAND airport_tests)
