#include "Table.h"
#include "memory"
#include <utility>
#include <string>
#include <cstddef>

class Passenger;

class PassengersTable : public Table{
public:
    PassengersTable();
    PassengersTable(PassengersTable&& passengersTable) noexcept;
    PassengersTable& operator=(PassengersTable&& passengersTable) noexcept;
    ~PassengersTable() override;

    bool add(const std::shared_ptr<Passenger>& passenger);
    bool remove(std::size_t index);
    bool findPassenger(const std::shared_ptr<Passenger>& passenger) const;

    std::weak_ptr<Passenger> get(std::size_t index) const;
    std::size_t size() const;

    friend std::ostream& operator<<(std::ostream& os, const PassengersTable& passengers);

private:
    std::vector<std::shared_ptr<Passenger>> passengers_;
};