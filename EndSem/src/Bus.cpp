#include "Bus.h"
#include <sstream>
#include "SimulationException.h"

namespace endsem {

Bus::Bus(double speed, double fuel, Direction dir, int capacity)
    : Vehicle("Bus", speed, fuel, dir, 3),
      passengerCapacity(capacity) {
    if (this->passengerCapacity < 10 || this->passengerCapacity > 120) {
        throw InvalidVehicleException("Bus passenger capacity must be between 10 and 120.");
    }
    logLifecycle("Bus constructed");
}

Bus::~Bus() noexcept {
    logLifecycle("Bus::~Bus destroyed");
}

int Bus::getPassengerCapacity() const noexcept { return this->passengerCapacity; }

std::string Bus::getStaticBindingLabel() const {
    return "StaticDerived:Bus";
}

void Bus::displayDetails(std::ostream& out) const {
    Vehicle::displayDetails(out);
    out << " | capacity=" << this->passengerCapacity << " seats";
}

int Bus::getPriority() const {
    // Public transit receives slightly higher priority than single cars.
    return this->priority;
}

double Bus::calculateCrossingTime() const {
    return 3.0;
}

void Bus::move() {
    if (this->fuel > 0.0) {
        this->position += this->speed * 0.85;
        this->fuel = (this->fuel >= 2.0) ? (this->fuel - 2.0) : 0.0;
    } else {
        this->position += this->speed * 0.4;
    }
}

std::string Bus::getSpecificSummary() const {
    std::ostringstream oss;
    oss << "Transit capacity " << this->passengerCapacity << " seats";
    return oss.str();
}

std::string Bus::toJson() const {
    std::ostringstream oss;
    oss << "{" << buildBaseJsonFields()
        << ",\"details\":{\"passengerCapacity\":" << this->passengerCapacity << "}}";
    return oss.str();
}

} // namespace endsem
