#ifndef ENDSEM_BUS_H
#define ENDSEM_BUS_H

#include <string>
#include "Vehicle.h"

namespace endsem {

class Bus : public Vehicle {
private:
    int passengerCapacity;

public:
    Bus(double speed = 32.0,
        double fuel = 90.0,
        Direction dir = Direction::NORTH,
        int capacity = 45);

    virtual ~Bus() noexcept;

    int getPassengerCapacity() const noexcept;

    std::string getStaticBindingLabel() const;

    virtual void displayDetails(std::ostream& out) const override;
    virtual int getPriority() const override;
    virtual double calculateCrossingTime() const override;
    virtual void move() override;
    virtual std::string getSpecificSummary() const override;
    virtual std::string toJson() const override;
};

} // namespace endsem

#endif
