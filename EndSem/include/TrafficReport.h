#ifndef ENDSEM_TRAFFIC_REPORT_H
#define ENDSEM_TRAFFIC_REPORT_H

#include <iostream>
#include <map>
#include <string>

namespace endsem {

class TrafficReport {
private:
    int vehicleCount;
    int totalWaitingTime;
    int vehiclesCrossed;
    int vehiclesWaiting;
    int vehiclesCrossing;
    int maxQueueLength;
    int emergencyVehicleCount;
    int emergencyCrossedCount;
    std::map<std::string, int> countsByType;
    std::map<std::string, int> countsByDirection;
    std::map<std::string, int> crossedByDirection;
    std::map<std::string, int> signalGreenSteps;

public:
    // MidSem-compatible constructor
    TrafficReport(int count = 0, int waiting = 0);

    TrafficReport(int totalCreated,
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
                  const std::map<std::string, int>& greenSteps);

    int getVehicleCount() const noexcept;
    int getTotalWaitingTime() const noexcept;
    int getVehiclesCrossed() const noexcept;
    int getVehiclesWaiting() const noexcept;
    int getVehiclesCrossing() const noexcept;
    int getMaxQueueLength() const noexcept;
    int getEmergencyVehicleCount() const noexcept;
    int getEmergencyCrossedCount() const noexcept;
    double getAverageWaitingTime() const noexcept;

    const std::map<std::string, int>& getCountsByType() const noexcept;
    const std::map<std::string, int>& getCountsByDirection() const noexcept;
    const std::map<std::string, int>& getCrossedByDirection() const noexcept;
    const std::map<std::string, int>& getSignalGreenSteps() const noexcept;

    TrafficReport operator+(const TrafficReport& other) const;
    friend std::ostream& operator<<(std::ostream& output, const TrafficReport& report);

    std::string toJson() const;
};

} // namespace endsem

#endif
