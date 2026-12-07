#include "Car.h"
#include <sstream>
#include "SimulationException.h"

namespace endsem {

Car::Car(double speed, double fuel, Direction dir, int passengers, const std::string& fuelKind)
    : Vehicle("Car", speed, fuel, dir, 2),
      numPassengers(passengers),
      fuelType(fuelKind) {
    if (this->numPassengers < 1 || this->numPassengers > 8) {
        throw InvalidVehicleException("Car passenger count must be between 1 and 8.");
    }
    if (this->fuelType.empty()) {
        throw InvalidVehicleException("Car fuel type cannot be empty.");
    }
    logLifecycle("Car constructed");
}

Car::~Car() noexcept {
    logLifecycle("Car::~Car destroyed");
}

int Car::getNumPassengers() const noexcept { return this->numPassengers; }
const std::string& Car::getFuelType() const noexcept { return this->fuelType; }

std::string Car::getStaticBindingLabel() const {
    return "StaticDerived:Car";
}

void Car::displayDetails(std::ostream& out) const {
    Vehicle::displayDetails(out);
    out << " | passengers=" << this->numPassengers
        << " | fuelType=" << this->fuelType;
}

int Car::getPriority() const {
    return this->priority;
}

double Car::calculateCrossingTime() const {
    return (this->speed >= 60.0) ? 1.5 : 2.0;
}

void Car::move() {
    double consumption = (this->fuelType == "Electric") ? 0.5 : 1.0;
    if (this->fuel > 0.0) {
        this->position += this->speed;
        this->fuel = (this->fuel >= consumption) ? (this->fuel - consumption) : 0.0;
    } else {
        this->position += this->speed * 0.5;
    }
}

std::string Car::getSpecificSummary() const {
    std::ostringstream oss;
    oss << this->numPassengers << " passengers, " << this->fuelType;
    return oss.str();
}

std::string Car::toJson() const {
    std::ostringstream oss;
    oss << "{" << buildBaseJsonFields()
        << ",\"details\":{\"numPassengers\":" << this->numPassengers
        << ",\"fuelType\":\"" << escapeJsonString(this->fuelType) << "\"}}";
    return oss.str();
}

} // namespace endsem
