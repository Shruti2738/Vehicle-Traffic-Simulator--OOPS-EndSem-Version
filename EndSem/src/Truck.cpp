#include "Truck.h"
#include <sstream>
#include "SimulationException.h"

namespace endsem {

Truck::Truck(double speed, double fuel, Direction dir, double loadTons)
    : Vehicle("Truck", speed, fuel, dir, 2),
      loadCapacityTons(loadTons) {
    if (this->loadCapacityTons <= 0.0 || this->loadCapacityTons > 80.0) {
        throw InvalidVehicleException("Truck load capacity must be between 0 and 80 tons.");
    }
    logLifecycle("Truck constructed");
}

Truck::~Truck() noexcept {
    logLifecycle("Truck::~Truck destroyed");
}

double Truck::getLoadCapacityTons() const noexcept { return this->loadCapacityTons; }

std::string Truck::getStaticBindingLabel() const {
    return "StaticDerived:Truck";
}

void Truck::displayDetails(std::ostream& out) const {
    Vehicle::displayDetails(out);
    out << " | load=" << formatDecimal(this->loadCapacityTons) << "t";
}

int Truck::getPriority() const {
    return this->priority;
}

double Truck::calculateCrossingTime() const {
    return (this->loadCapacityTons >= 15.0) ? 4.0 : 3.0;
}

void Truck::move() {
    if (this->fuel > 0.0) {
        this->position += this->speed * 0.75;
        this->fuel = (this->fuel >= 2.5) ? (this->fuel - 2.5) : 0.0;
    } else {
        this->position += this->speed * 0.35;
    }
}

std::string Truck::getSpecificSummary() const {
    std::ostringstream oss;
    oss << formatDecimal(this->loadCapacityTons) << "t freight load";
    return oss.str();
}

std::string Truck::toJson() const {
    std::ostringstream oss;
    oss << "{" << buildBaseJsonFields()
        << ",\"details\":{\"loadCapacityTons\":" << formatDecimal(this->loadCapacityTons) << "}}";
    return oss.str();
}

} // namespace endsem
