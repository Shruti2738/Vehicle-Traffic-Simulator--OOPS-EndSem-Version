#include "Vehicle.h"
#include <sstream>
#include "SimulationException.h"

namespace endsem {

int Vehicle::nextId = 1;
int Vehicle::totalCreated = 0;
int Vehicle::activeCount = 0;
std::ostream* Vehicle::lifecycleLogStream = nullptr;

Vehicle::Vehicle(const std::string& vehicleType,
                 double initialSpeed,
                 double initialFuel,
                 Direction dir,
                 int basePriority)
    : id(nextId++),
      type(vehicleType),
      speed(initialSpeed),
      position(0.0),
      fuel(initialFuel),
      priority(basePriority),
      waitingTime(0),
      direction(dir),
      status(VehicleStatus::WAITING),
      crossingProgress(0.0) {
    if (this->type.empty()) {
        --nextId;
        throw InvalidVehicleException("Vehicle type cannot be empty.");
    }
    if (this->speed <= 0.0 || this->speed > 250.0) {
        --nextId;
        throw InvalidVehicleException("Vehicle speed must be between 0 and 250 km/h.");
    }
    if (this->fuel < 0.0) {
        --nextId;
        throw InvalidVehicleException("Vehicle fuel cannot be negative.");
    }
    ++totalCreated;
    ++activeCount;
    logLifecycle("constructed");
}

Vehicle::~Vehicle() noexcept {
    --activeCount;
    logLifecycle("Vehicle::~Vehicle destroyed");
}

void Vehicle::logLifecycle(const std::string& action) const {
    if (lifecycleLogStream != nullptr) {
        (*lifecycleLogStream) << "[Lifecycle] #" << id << " (" << type << "): " << action << "\n";
    }
}

int Vehicle::getId() const noexcept { return this->id; }
const std::string& Vehicle::getType() const noexcept { return this->type; }
double Vehicle::getSpeed() const noexcept { return this->speed; }
double Vehicle::getPosition() const noexcept { return this->position; }
double Vehicle::getFuel() const noexcept { return this->fuel; }
int Vehicle::getWaitingTime() const noexcept { return this->waitingTime; }
Direction Vehicle::getDirection() const noexcept { return this->direction; }
VehicleStatus Vehicle::getStatus() const noexcept { return this->status; }
double Vehicle::getCrossingProgress() const noexcept { return this->crossingProgress; }

Vehicle& Vehicle::setDirection(Direction dir) {
    this->direction = dir;
    return *this;
}

Vehicle& Vehicle::setStatus(VehicleStatus newStatus) {
    this->status = newStatus;
    return *this;
}

void Vehicle::waitOneMinute() {
    ++(this->waitingTime);
}

void Vehicle::resetCrossingProgress() noexcept {
    this->crossingProgress = 0.0;
}

void Vehicle::enterIntersection() {
    this->status = VehicleStatus::CROSSING;
    this->crossingProgress = 0.0;
    this->move();
    double dur = this->calculateCrossingTime();
    if (dur <= 1.0) {
        this->crossingProgress = 0.5;
    } else {
        this->crossingProgress = 1.0 / (dur + 1.0);
    }
}

bool Vehicle::advanceCrossingStep() {
    double duration = calculateCrossingTime();
    if (duration <= 0.0) {
        duration = 1.0;
    }
    this->move();
    this->crossingProgress += (1.0 / duration);
    if (this->crossingProgress >= 0.999) {
        this->crossingProgress = 1.0;
        this->status = VehicleStatus::CROSSED;
        return true;
    }
    return false;
}

std::string Vehicle::getStaticBindingLabel() const {
    return "StaticBase:Vehicle";
}

void Vehicle::displayDetails(std::ostream& out) const {
    out << "Vehicle #" << this->id << " [" << this->type << "]"
        << " | dir=" << directionToString(this->direction)
        << " | speed=" << this->speed
        << " | priority=" << this->getPriority()
        << " | status=" << vehicleStatusToString(this->status)
        << " | waiting=" << this->waitingTime << " min";
}

int Vehicle::getPriority() const {
    return this->priority;
}

double Vehicle::calculateCrossingTime() const {
    return 2.0;
}

void Vehicle::move() {
    if (this->fuel > 0.0) {
        this->position += this->speed;
        this->fuel = (this->fuel >= 1.0) ? (this->fuel - 1.0) : 0.0;
    }
}

bool Vehicle::isEmergency() const noexcept {
    return false;
}

std::string Vehicle::getSpecificSummary() const {
    return "Standard vehicle";
}

std::string Vehicle::buildBaseJsonFields() const {
    std::ostringstream oss;
    oss << "\"id\":" << this->id
        << ",\"type\":\"" << escapeJsonString(this->type) << "\""
        << ",\"speed\":" << formatDecimal(this->speed)
        << ",\"position\":" << formatDecimal(this->position)
        << ",\"fuel\":" << formatDecimal(this->fuel)
        << ",\"priority\":" << this->getPriority()
        << ",\"waitingTime\":" << this->waitingTime
        << ",\"direction\":\"" << directionToString(this->direction) << "\""
        << ",\"status\":\"" << vehicleStatusToString(this->status) << "\""
        << ",\"crossingProgress\":" << formatDecimal(this->crossingProgress)
        << ",\"crossingTime\":" << formatDecimal(this->calculateCrossingTime())
        << ",\"isEmergency\":" << (this->isEmergency() ? "true" : "false")
        << ",\"summary\":\"" << escapeJsonString(this->getSpecificSummary()) << "\"";
    return oss.str();
}

std::string Vehicle::toJson() const {
    return "{" + buildBaseJsonFields() + "}";
}

bool Vehicle::operator==(const Vehicle& other) const noexcept {
    if (this == &other) {
        return true;
    }
    return this->id == other.id;
}

bool Vehicle::operator<(const Vehicle& other) const noexcept {
    if (this->getPriority() != other.getPriority()) {
        return this->getPriority() < other.getPriority();
    }
    return this->waitingTime < other.waitingTime;
}

int Vehicle::getTotalCreated() noexcept { return totalCreated; }
int Vehicle::getActiveCount() noexcept { return activeCount; }

void Vehicle::resetCountersForTesting() noexcept {
    nextId = 1;
    totalCreated = 0;
}

void Vehicle::setLifecycleLogStream(std::ostream* stream) noexcept {
    lifecycleLogStream = stream;
}

std::ostream& operator<<(std::ostream& output, const Vehicle& vehicle) {
    vehicle.displayDetails(output);
    return output;
}

void printTrafficReport(const Vehicle& vehicle) {
    std::cout << "Report for vehicle #" << vehicle.id
              << " (" << vehicle.type << ")"
              << ": speed=" << vehicle.speed
              << ", position=" << vehicle.position
              << ", waiting=" << vehicle.waitingTime << " min"
              << ", priority=" << vehicle.getPriority() << "\n";
}

bool compareVehiclesByPriority(const Vehicle& a, const Vehicle& b) {
    if (a.getPriority() != b.getPriority()) {
        return a.getPriority() > b.getPriority();
    }
    return a.waitingTime > b.waitingTime;
}

} // namespace endsem
