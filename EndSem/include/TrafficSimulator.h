#ifndef ENDSEM_TRAFFIC_SIMULATOR_H
#define ENDSEM_TRAFFIC_SIMULATOR_H

#include <iostream>
#include <map>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>
#include "InheritanceDemos.h"
#include "Intersection.h"
#include "TrafficLogger.h"
#include "TrafficReport.h"
#include "Vehicle.h"
#include "VehicleFactory.h"

namespace endsem {

class TrafficSimulator;

// Friend class that accesses private internal simulator state for diagnostics & analytics.
class TrafficAnalyticsInspector {
public:
    static std::string inspectInternalSummary(const TrafficSimulator& sim);
    static int getOwnedPointerCount(const TrafficSimulator& sim) noexcept;
    static double getHighestWaitAmongActive(const TrafficSimulator& sim);
};

// Coordinates the Intersection, owns dynamically allocated Vehicle* instances,
// logs in-memory events, and provides simulation stepping, reporting, and JSON bridge.
class TrafficSimulator {
private:
    Intersection intersection;
    std::vector<Vehicle*> ownedVehicles;
    std::unordered_map<int, Vehicle*> vehicleById;
    TrafficLogger<SimulationEvent> eventLogger;
    TrafficLogger<SignalLogEntry> signalLogger;
    std::queue<int> recentThroughputPerStep;
    MonitoredFleetAudit fleetAudit;
    IntersectionDiagnosticMonitor diagnosticMonitor;

    int stepCount;
    bool running;
    int speedMultiplier;
    int totalCrossedAllTime;

    void cleanupVehicles() noexcept;
    void recordThroughputSample(int crossedInStep);

public:
    TrafficSimulator();
    ~TrafficSimulator() noexcept;

    TrafficSimulator(const TrafficSimulator&) = delete;
    TrafficSimulator& operator=(const TrafficSimulator&) = delete;

    // Friend class declaration
    friend class TrafficAnalyticsInspector;

    // Lifecycle & control
    void start();
    void pause();
    void resume();
    void reset();
    void setSpeedMultiplier(int multiplier);
    int getSpeedMultiplier() const noexcept;
    bool isRunning() const noexcept;
    int getStepCount() const noexcept;

    // Vehicle management (creates derived object dynamically and takes ownership)
    Vehicle* addVehicle(const VehicleCreationParams& params);
    const Vehicle* findVehicleById(int id) const;
    std::vector<const Vehicle*> getAllVehicles() const;
    std::vector<const Vehicle*> getSortedVehiclesByPriority() const;

    // Signal management
    void changeSignal();
    std::string getSignal() const;
    void setManualMode(bool manual);
    bool isManualMode() const noexcept;
    void controlSignal(Direction dir, SignalState state);
    void switchAxisGreen(bool northSouthAxis);
    void configureSignalDurations(Direction dir, int greenDur, int yellowDur, int redDur);

    // Simulation execution & overloaded operator()
    void step();
    void operator()();
    void operator()(Vehicle& vehicle);

    // Statistics & reports
    TrafficReport generateReport() const;
    const Intersection& getIntersection() const noexcept;
    std::vector<SimulationEvent> getRecentEvents(std::size_t count = 30) const;
    std::vector<SignalLogEntry> getRecentSignalLogs(std::size_t count = 20) const;
    std::vector<int> getThroughputHistory() const;

    // JSON serialization for backend bridge
    std::string stateToJson() const;
    std::string statisticsToJson() const;
    std::string vehiclesToJson() const;
    std::string signalsToJson() const;

    // Executes a JSON line command and returns a JSON response line (never throws out)
    std::string handleBridgeCommand(const std::string& jsonLine);

    // Interactive console mode demonstrating cin/cout/cerr and stream state checks
    void runInteractiveCli(std::istream& in, std::ostream& out, std::ostream& err);
};

} // namespace endsem

#endif
