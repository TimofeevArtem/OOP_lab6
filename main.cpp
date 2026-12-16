#include <iostream>
#include <vector>
#include <utility>
#include <string>
#include <cstddef>
#include <memory>
#include "Flight.h"

int main(){
    Flight flight1{"Aeroflot", "SU123", "10:30", "Moscow", "Paris", 200};

    Flight flight2{"Lufthansa", "LH456","14:00", "Berlin", "London", 180};

    Flight flight3{"Air France", "AF789", "18:45", "Paris", "Rome", 150};

    std::cout << "FLIGHTS" << std::endl;

    std::cout << "1: " << flight1 << std::endl;
    std::cout << "2: " << flight2 << std::endl;
    std::cout << "3: " << flight3 << std::endl;

    Flight flight4 = flight1;

    std::cout << "\nCOPY" << std::endl;
    std::cout << "4: " << flight4 << std::endl;

    std::cout << "1 == 4: " << (flight1 == flight4) << std::endl;

    Flight flight5 = std::move(flight2);

    std::cout << "\nMOVE" << std::endl;
    std::cout << "5: " << flight5 << std::endl;

    std::cout << "\nCOMPARISON" << std::endl;

    std::cout << "1 == 3: " << (flight1 == flight3) << std::endl;

    std::cout << "\nFLIGHT LOAD" << std::endl;
}