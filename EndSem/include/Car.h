#ifndef ENDSEM_CAR_H
#define ENDSEM_CAR_H

#include <string>
#include "Vehicle.h"

namespace endsem {

class Car : public Vehicle {
private:
    int numPassengers;
    std::string fuelType;

public:
    Car(double speed = 45.0,
        double fuel = 40.0,
        Direction dir = Direction::NORTH,
        int passengers = 2,
        const std::string& fuelKind = "Petrol");

    virtual ~Car() noexcept;

    int getNumPassengers() const noexcept;
    const std::string& getFuelType() const noexcept;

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
