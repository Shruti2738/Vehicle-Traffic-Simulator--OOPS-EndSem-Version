#ifndef ENDSEM_TRUCK_H
#define ENDSEM_TRUCK_H

#include <string>
#include "Vehicle.h"

namespace endsem {

class Truck : public Vehicle {
private:
    double loadCapacityTons;

public:
    Truck(double speed = 28.0,
          double fuel = 120.0,
          Direction dir = Direction::NORTH,
          double loadTons = 8.5);

    virtual ~Truck() noexcept;

    double getLoadCapacityTons() const noexcept;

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
