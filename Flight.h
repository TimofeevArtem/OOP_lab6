#pragma once
#include "Entity.h"
#include <iostream>
#include <utility>
#include <string>
#include <cstddef>
#include <memory>

class Flight : public Entity{
public:
    Flight(std::string airline, std::string number, std::string time, std::string from, std::string to, int seats);
    Flight(const Flight& flight);
    Flight(Flight&& flight) noexcept;
    Flight& operator=(const Flight& flight);
    Flight& operator=(Flight&& flight) noexcept;
    ~Flight() override;

    std::string getAirline() const;
    std::string getNumber() const;
    std::string getTime() const;
    std::string getFrom() const;
    std::string getTo() const;
    int getSeats() const;

    bool operator==(const Flight& flight) const;

    friend std::ostream& operator<<(std::ostream& os, const Flight& flight);

private:
    std::string airline_;
    std::string number_;
    std::string time_;
    std::string from_;
    std::string to_;
    int seats_;
};
