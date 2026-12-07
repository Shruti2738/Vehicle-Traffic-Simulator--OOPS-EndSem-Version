#include "EmergencyVehicle.h"
#include <sstream>
#include "SimulationException.h"

namespace endsem {

EmergencyVehicle::EmergencyVehicle(double speed,
                                   double fuel,
                                   Direction dir,
                                   const std::string& emergType,
                                   int priorityLevel,
                                   bool active)
    : Vehicle("EmergencyVehicle", speed, fuel, dir, 10 + priorityLevel),
      emergencyType(emergType),
      emergencyPriorityLevel(priorityLevel),
      emergencyActive(active) {
    if (this->emergencyType.empty()) {
        throw InvalidVehicleException("Emergency type cannot be empty.");
    }
    if (this->emergencyPriorityLevel < 1 || this->emergencyPriorityLevel > 5) {
        throw InvalidVehicleException("Emergency priority level must be between 1 and 5.");
    }
    logLifecycle("EmergencyVehicle constructed");
}

EmergencyVehicle::~EmergencyVehicle() noexcept {
    logLifecycle("EmergencyVehicle::~EmergencyVehicle destroyed");
}

const std::string& EmergencyVehicle::getEmergencyType() const noexcept { return this->emergencyType; }
int EmergencyVehicle::getEmergencyPriorityLevel() const noexcept { return this->emergencyPriorityLevel; }
bool EmergencyVehicle::isEmergencyActive() const noexcept { return this->emergencyActive; }

void EmergencyVehicle::setEmergencyActive(bool active) noexcept {
    this->emergencyActive = active;
}

std::string EmergencyVehicle::getStaticBindingLabel() const {
    return "StaticDerived:EmergencyVehicle";
}

void EmergencyVehicle::displayDetails(std::ostream& out) const {
    Vehicle::displayDetails(out);
    out << " | emergency=" << this->emergencyType
        << " | level=" << this->emergencyPriorityLevel
        << " | siren=" << (this->emergencyActive ? "ACTIVE" : "STANDBY");
}

int EmergencyVehicle::getPriority() const {
    return this->emergencyActive ? (10 + this->emergencyPriorityLevel) : 4;
}

double EmergencyVehicle::calculateCrossingTime() const {
    return this->emergencyActive ? 1.0 : 2.0;
}

void EmergencyVehicle::move() {
    double boost = this->emergencyActive ? 1.35 : 1.0;
    if (this->fuel > 0.0) {
        this->position += this->speed * boost;
        this->fuel = (this->fuel >= 1.2) ? (this->fuel - 1.2) : 0.0;
    } else {
        this->position += this->speed;
    }
}

bool EmergencyVehicle::isEmergency() const noexcept {
    return this->emergencyActive;
}

std::string EmergencyVehicle::getSpecificSummary() const {
    std::ostringstream oss;
    oss << this->emergencyType << " (L" << this->emergencyPriorityLevel
        << (this->emergencyActive ? ", Siren ON" : ", Standby") << ")";
    return oss.str();
}

std::string EmergencyVehicle::toJson() const {
    std::ostringstream oss;
    oss << "{" << buildBaseJsonFields()
        << ",\"details\":{\"emergencyType\":\"" << escapeJsonString(this->emergencyType)
        << "\",\"emergencyPriorityLevel\":" << this->emergencyPriorityLevel
        << ",\"emergencyActive\":" << (this->emergencyActive ? "true" : "false") << "}}";
    return oss.str();
}

} // namespace endsem
