#ifndef ENDSEM_BIKE_H
#define ENDSEM_BIKE_H

#include <string>
#include "Vehicle.h"

namespace endsem {

class Bike : public Vehicle {
private:
    int engineCapacityCC;

public:
    Bike(double speed = 55.0,
         double fuel = 12.0,
         Direction dir = Direction::NORTH,
         int engineCC = 250);

    virtual ~Bike() noexcept;

    int getEngineCapacityCC() const noexcept;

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
