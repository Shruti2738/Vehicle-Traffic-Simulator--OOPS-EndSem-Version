#ifndef ENDSEM_INTERSECTION_H
#define ENDSEM_INTERSECTION_H

#include <map>
#include <string>
#include <vector>
#include "TrafficLogger.h"
#include "TrafficQueue.h"
#include "TrafficSignal.h"
#include "Vehicle.h"

namespace endsem {

// Composition: Intersection manages 4 TrafficSignals and 4 TrafficQueue<Vehicle*> lanes.
// Enforces intersection safety (conflicting perpendicular directions cannot be green/yellow together)
// and handles emergency preemption cleanly.
class Intersection {
private:
    std::map<Direction, TrafficSignal> signals;
    std::map<Direction, TrafficQueue<Vehicle*> > queues;
    std::map<Direction, std::vector<Vehicle*> > crossingLanes;
    std::map<Direction, int> crossedCountByDirection;

    // 0: N/S GREEN, 1: N/S YELLOW, 2: E/W GREEN, 3: E/W YELLOW
    int currentPhase;
    bool manualMode;
    bool emergencyPreemptionActive;
    std::string emergencyPreemptionDirection;

    void validateSafetyInvariant(Direction targetDir, SignalState targetState) const;
    void applyPhase(int phase, int stepNumber, TrafficLogger<SignalLogEntry>& signalLogger,
                    TrafficLogger<SimulationEvent>& eventLogger);
    bool hasActiveCrossingOnAxis(bool northSouthAxis) const;
    bool detectEmergencyWaitingDirection(Direction& outDir) const;

public:
    Intersection();

    // Non-copyable composition owner
    Intersection(const Intersection&) = delete;
    Intersection& operator=(const Intersection&) = delete;

    void reset();
    void enqueueVehicle(Vehicle* vehicle);

    // MidSem-compatible convenience accessors (default North signal)
    void changeSignal();
    bool isGreen() const noexcept;
    std::string getSignal() const;

    // 4-way signal inspection & control
    const TrafficSignal& getSignalFor(Direction dir) const;
    TrafficSignal& getSignalFor(Direction dir);
    std::vector<Vehicle*> getWaitingVehicles(Direction dir) const;
    std::vector<Vehicle*> getAllWaitingVehicles() const;
    std::vector<Vehicle*> getCrossingVehicles() const;
    std::size_t getQueueLength(Direction dir) const;
    std::size_t getMaxQueueLength() const;
    int getCrossedCount(Direction dir) const;
    const std::map<Direction, int>& getCrossedCountsMap() const noexcept;

    bool isManualMode() const noexcept;
    void setManualMode(bool manual) noexcept;
    bool isEmergencyPreemptionActive() const noexcept;
    const std::string& getEmergencyPreemptionDirection() const noexcept;
    int getCurrentPhase() const noexcept;

    void setDirectionSignal(Direction dir,
                            SignalState newState,
                            int stepNumber,
                            TrafficLogger<SignalLogEntry>& signalLogger,
                            TrafficLogger<SimulationEvent>& eventLogger);

    void setAxisGreenSafe(bool northSouthAxis,
                          int stepNumber,
                          TrafficLogger<SignalLogEntry>& signalLogger,
                          TrafficLogger<SimulationEvent>& eventLogger);

    void setSignalDurations(Direction dir, int greenDur, int yellowDur, int redDur);

    // Advances one simulation step for signals, crossing vehicles, and waiting queues.
    std::vector<Vehicle*> processStep(int stepNumber,
                                      TrafficLogger<SignalLogEntry>& signalLogger,
                                      TrafficLogger<SimulationEvent>& eventLogger);
};

} // namespace endsem

#endif
