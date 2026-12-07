#include "TrafficReport.h"
#include <sstream>
#include "TrafficTypes.h"

namespace endsem {

TrafficReport::TrafficReport(int count, int waiting)
    : vehicleCount(count),
      totalWaitingTime(waiting),
      vehiclesCrossed(0),
      vehiclesWaiting(count),
      vehiclesCrossing(0),
      maxQueueLength(0),
      emergencyVehicleCount(0),
      emergencyCrossedCount(0) {}

TrafficReport::TrafficReport(int totalCreated,
                             int waitingTimeSum,
                             int crossed,
                             int waiting,
                             int crossing,
                             int maxQueue,
                             int emergencyTotal,
                             int emergencyCrossed,
                             const std::map<std::string, int>& byType,
                             const std::map<std::string, int>& byDir,
                             const std::map<std::string, int>& crossedDir,
                             const std::map<std::string, int>& greenSteps)
    : vehicleCount(totalCreated),
      totalWaitingTime(waitingTimeSum),
      vehiclesCrossed(crossed),
      vehiclesWaiting(waiting),
      vehiclesCrossing(crossing),
      maxQueueLength(maxQueue),
      emergencyVehicleCount(emergencyTotal),
      emergencyCrossedCount(emergencyCrossed),
      countsByType(byType),
      countsByDirection(byDir),
      crossedByDirection(crossedDir),
      signalGreenSteps(greenSteps) {}

int TrafficReport::getVehicleCount() const noexcept { return vehicleCount; }
int TrafficReport::getTotalWaitingTime() const noexcept { return totalWaitingTime; }
int TrafficReport::getVehiclesCrossed() const noexcept { return vehiclesCrossed; }
int TrafficReport::getVehiclesWaiting() const noexcept { return vehiclesWaiting; }
int TrafficReport::getVehiclesCrossing() const noexcept { return vehiclesCrossing; }
int TrafficReport::getMaxQueueLength() const noexcept { return maxQueueLength; }
int TrafficReport::getEmergencyVehicleCount() const noexcept { return emergencyVehicleCount; }
int TrafficReport::getEmergencyCrossedCount() const noexcept { return emergencyCrossedCount; }

double TrafficReport::getAverageWaitingTime() const noexcept {
    if (vehicleCount <= 0) {
        return 0.0;
    }
    return static_cast<double>(totalWaitingTime) / static_cast<double>(vehicleCount);
}

const std::map<std::string, int>& TrafficReport::getCountsByType() const noexcept { return countsByType; }
const std::map<std::string, int>& TrafficReport::getCountsByDirection() const noexcept { return countsByDirection; }
const std::map<std::string, int>& TrafficReport::getCrossedByDirection() const noexcept { return crossedByDirection; }
const std::map<std::string, int>& TrafficReport::getSignalGreenSteps() const noexcept { return signalGreenSteps; }

namespace {

void mergeCountMaps(std::map<std::string, int>& dest, const std::map<std::string, int>& src) {
    for (std::map<std::string, int>::const_iterator it = src.begin(); it != src.end(); ++it) {
        dest[it->first] += it->second;
    }
}

std::string mapToJsonObject(const std::map<std::string, int>& m) {
    std::ostringstream oss;
    oss << "{";
    bool first = true;
    for (std::map<std::string, int>::const_iterator it = m.begin(); it != m.end(); ++it) {
        if (!first) oss << ",";
        first = false;
        oss << "\"" << escapeJsonString(it->first) << "\":" << it->second;
    }
    oss << "}";
    return oss.str();
}

} // namespace

TrafficReport TrafficReport::operator+(const TrafficReport& other) const {
    std::map<std::string, int> mergedTypes = countsByType;
    mergeCountMaps(mergedTypes, other.countsByType);

    std::map<std::string, int> mergedDirs = countsByDirection;
    mergeCountMaps(mergedDirs, other.countsByDirection);

    std::map<std::string, int> mergedCrossedDir = crossedByDirection;
    mergeCountMaps(mergedCrossedDir, other.crossedByDirection);

    std::map<std::string, int> mergedGreen = signalGreenSteps;
    mergeCountMaps(mergedGreen, other.signalGreenSteps);

    int combinedMaxQueue = (maxQueueLength > other.maxQueueLength)
                               ? maxQueueLength
                               : other.maxQueueLength;

    return TrafficReport(
        vehicleCount + other.vehicleCount,
        totalWaitingTime + other.totalWaitingTime,
        vehiclesCrossed + other.vehiclesCrossed,
        vehiclesWaiting + other.vehiclesWaiting,
        vehiclesCrossing + other.vehiclesCrossing,
        combinedMaxQueue,
        emergencyVehicleCount + other.emergencyVehicleCount,
        emergencyCrossedCount + other.emergencyCrossedCount,
        mergedTypes,
        mergedDirs,
        mergedCrossedDir,
        mergedGreen);
}

std::ostream& operator<<(std::ostream& output, const TrafficReport& report) {
    output << "Vehicles: " << report.vehicleCount
           << " | total waiting time: " << report.totalWaitingTime << " min"
           << " | crossed: " << report.vehiclesCrossed
           << " | waiting: " << report.vehiclesWaiting
           << " | max queue: " << report.maxQueueLength
           << " | emergency: " << report.emergencyVehicleCount;
    return output;
}

std::string TrafficReport::toJson() const {
    std::ostringstream oss;
    oss << "{"
        << "\"totalVehiclesCreated\":" << vehicleCount
        << ",\"totalWaitingTime\":" << totalWaitingTime
        << ",\"averageWaitingTime\":" << formatDecimal(getAverageWaitingTime())
        << ",\"totalVehiclesCrossed\":" << vehiclesCrossed
        << ",\"vehiclesWaiting\":" << vehiclesWaiting
        << ",\"vehiclesCrossing\":" << vehiclesCrossing
        << ",\"maxQueueLength\":" << maxQueueLength
        << ",\"emergencyVehicleCount\":" << emergencyVehicleCount
        << ",\"emergencyCrossedCount\":" << emergencyCrossedCount
        << ",\"countsByType\":" << mapToJsonObject(countsByType)
        << ",\"countsByDirection\":" << mapToJsonObject(countsByDirection)
        << ",\"crossedByDirection\":" << mapToJsonObject(crossedByDirection)
        << ",\"signalGreenSteps\":" << mapToJsonObject(signalGreenSteps)
        << "}";
    return oss.str();
}

} // namespace endsem
