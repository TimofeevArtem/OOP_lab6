#pragma once
#include "Entity.h"
#include <iostream>
#include <utility>
#include <string>
#include <cstddef>
#include <memory>

class Passenger : public Entity{
public:
    Passenger(std::string name, std::string id);
    Passenger(const Passenger& passenger);
    Passenger(Passenger&& passenger) noexcept;
    Passenger& operator=(const Passenger& passenger);
    Passenger& operator=(Passenger&& passenger) noexcept;
    ~Passenger() override;

    std::string get_name() const;
    std::string get_id() const;

    bool operator==(const Passenger& passenger) const;

    friend std::ostream& operator<<(std::ostream& os, const Passenger& passenger);

private:
    std::string name_;
    std::string id_;
}