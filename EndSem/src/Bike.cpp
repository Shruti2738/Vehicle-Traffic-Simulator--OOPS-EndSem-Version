#include "Bike.h"
#include <sstream>
#include "SimulationException.h"

namespace endsem {

Bike::Bike(double speed, double fuel, Direction dir, int engineCC)
    : Vehicle("Bike", speed, fuel, dir, 1),
      engineCapacityCC(engineCC) {
    if (this->engineCapacityCC < 50 || this->engineCapacityCC > 2500) {
        throw InvalidVehicleException("Bike engine capacity must be between 50cc and 2500cc.");
    }
    logLifecycle("Bike constructed");
}

Bike::~Bike() noexcept {
    logLifecycle("Bike::~Bike destroyed");
}

int Bike::getEngineCapacityCC() const noexcept { return this->engineCapacityCC; }

std::string Bike::getStaticBindingLabel() const {
    return "StaticDerived:Bike";
}

void Bike::displayDetails(std::ostream& out) const {
    Vehicle::displayDetails(out);
    out << " | engine=" << this->engineCapacityCC << "cc";
}

int Bike::getPriority() const {
    return this->priority;
}

double Bike::calculateCrossingTime() const {
    return 1.0;
}

void Bike::move() {
    if (this->fuel > 0.0) {
        this->position += this->speed * 1.15;
        this->fuel = (this->fuel >= 0.4) ? (this->fuel - 0.4) : 0.0;
    } else {
        this->position += this->speed * 0.6;
    }
}

std::string Bike::getSpecificSummary() const {
    std::ostringstream oss;
    oss << this->engineCapacityCC << "cc two-wheeler";
    return oss.str();
}

std::string Bike::toJson() const {
    std::ostringstream oss;
    oss << "{" << buildBaseJsonFields()
        << ",\"details\":{\"engineCapacityCC\":" << this->engineCapacityCC << "}}";
    return oss.str();
}

} // namespace endsem
