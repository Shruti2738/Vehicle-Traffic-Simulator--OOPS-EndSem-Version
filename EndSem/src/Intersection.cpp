#include "Intersection.h"
#include "SimulationException.h"

namespace endsem {

namespace {

struct IsActiveEmergencyPredicate {
    bool operator()(const Vehicle* v) const {
        return v != nullptr && v->isEmergency();
    }
};

} // namespace

Intersection::Intersection()
    : currentPhase(0),
      manualMode(false),
      emergencyPreemptionActive(false),
      emergencyPreemptionDirection("") {
    reset();
}

void Intersection::reset() {
    std::vector<Direction> dirs = allDirections();
    for (std::size_t i = 0; i < dirs.size(); ++i) {
        Direction d = dirs[i];
        SignalState init = (d == Direction::NORTH || d == Direction::SOUTH)
                               ? SignalState::GREEN
                               : SignalState::RED;
        signals[d] = TrafficSignal(d, init, 4, 1, 5);
        queues[d].clear();
        crossingLanes[d].clear();
        crossedCountByDirection[d] = 0;
    }
    currentPhase = 0;
    manualMode = false;
    emergencyPreemptionActive = false;
    emergencyPreemptionDirection.clear();
}

void Intersection::enqueueVehicle(Vehicle* vehicle) {
    if (vehicle == nullptr) {
        throw InvalidVehicleException("Cannot enqueue a null vehicle pointer.");
    }
    Direction dir = vehicle->getDirection();
    vehicle->setStatus(VehicleStatus::WAITING);
    if (vehicle->isEmergency()) {
        queues[dir].enqueueFront(vehicle);
    } else {
        queues[dir].enqueue(vehicle);
    }
}

void Intersection::validateSafetyInvariant(Direction targetDir, SignalState targetState) const {
    if (targetState == SignalState::RED) {
        return;
    }
    std::vector<Direction> dirs = allDirections();
    for (std::size_t i = 0; i < dirs.size(); ++i) {
        Direction other = dirs[i];
        if (areDirectionsPerpendicular(targetDir, other)) {
            std::map<Direction, TrafficSignal>::const_iterator it = signals.find(other);
            if (it != signals.end() && it->second.getState() != SignalState::RED) {
                throw InvalidSignalException(
                    "Safety conflict: cannot set " + directionToString(targetDir) + " to " +
                    signalStateToString(targetState) + " while perpendicular " +
                    directionToString(other) + " is " +
                    signalStateToString(it->second.getState()) + ".");
            }
        }
    }
}

void Intersection::applyPhase(int phase,
                              int stepNumber,
                              TrafficLogger<SignalLogEntry>& signalLogger,
                              TrafficLogger<SimulationEvent>& eventLogger) {
    currentPhase = phase;
    SignalState nsState = SignalState::RED;
    SignalState ewState = SignalState::RED;
    if (phase == 0) nsState = SignalState::GREEN;
    else if (phase == 1) nsState = SignalState::YELLOW;
    else if (phase == 2) ewState = SignalState::GREEN;
    else if (phase == 3) ewState = SignalState::YELLOW;

    std::vector<Direction> dirs = allDirections();
    for (std::size_t i = 0; i < dirs.size(); ++i) {
        Direction d = dirs[i];
        SignalState nextState = (d == Direction::NORTH || d == Direction::SOUTH) ? nsState : ewState;
        SignalState prevState = signals[d].getState();
        if (prevState != nextState) {
            signals[d].setState(nextState);
            signalLogger.log(SignalLogEntry(stepNumber,
                                            directionToString(d),
                                            signalStateToString(prevState),
                                            signalStateToString(nextState)));
        }
    }

    if (phase == 0) {
        eventLogger.log(SimulationEvent(stepNumber, "SIGNAL", "North & South signals turned GREEN."));
    } else if (phase == 1) {
        eventLogger.log(SimulationEvent(stepNumber, "SIGNAL", "North & South signals switched to YELLOW."));
    } else if (phase == 2) {
        eventLogger.log(SimulationEvent(stepNumber, "SIGNAL", "East & West signals turned GREEN."));
    } else if (phase == 3) {
        eventLogger.log(SimulationEvent(stepNumber, "SIGNAL", "East & West signals switched to YELLOW."));
    }
}

bool Intersection::hasActiveCrossingOnAxis(bool northSouthAxis) const {
    if (northSouthAxis) {
        std::map<Direction, std::vector<Vehicle*> >::const_iterator nIt = crossingLanes.find(Direction::NORTH);
        std::map<Direction, std::vector<Vehicle*> >::const_iterator sIt = crossingLanes.find(Direction::SOUTH);
        bool nBusy = (nIt != crossingLanes.end() && !nIt->second.empty());
        bool sBusy = (sIt != crossingLanes.end() && !sIt->second.empty());
        return nBusy || sBusy;
    }
    std::map<Direction, std::vector<Vehicle*> >::const_iterator eIt = crossingLanes.find(Direction::EAST);
    std::map<Direction, std::vector<Vehicle*> >::const_iterator wIt = crossingLanes.find(Direction::WEST);
    bool eBusy = (eIt != crossingLanes.end() && !eIt->second.empty());
    bool wBusy = (wIt != crossingLanes.end() && !wIt->second.empty());
    return eBusy || wBusy;
}

bool Intersection::detectEmergencyWaitingDirection(Direction& outDir) const {
    int bestPriority = -1;
    bool found = false;
    std::vector<Direction> dirs = allDirections();
    for (std::size_t i = 0; i < dirs.size(); ++i) {
        Direction d = dirs[i];
        std::map<Direction, TrafficQueue<Vehicle*> >::const_iterator qIt = queues.find(d);
        if (qIt == queues.end()) continue;
        std::vector<Vehicle*> waiting = qIt->second.toVector();
        for (std::size_t j = 0; j < waiting.size(); ++j) {
            Vehicle* v = waiting[j];
            if (v != nullptr && v->isEmergency() && v->getPriority() > bestPriority) {
                bestPriority = v->getPriority();
                outDir = d;
                found = true;
            }
        }
    }
    return found;
}

void Intersection::changeSignal() {
    TrafficLogger<SignalLogEntry> dummySig;
    TrafficLogger<SimulationEvent> dummyEv;
    bool currentlyNS = (signals[Direction::NORTH].allowsVehicles() ||
                        signals[Direction::SOUTH].allowsVehicles());
    applyPhase(currentlyNS ? 2 : 0, 0, dummySig, dummyEv);
}

bool Intersection::isGreen() const noexcept {
    std::map<Direction, TrafficSignal>::const_iterator it = signals.find(Direction::NORTH);
    return it != signals.end() && it->second.allowsVehicles();
}

std::string Intersection::getSignal() const {
    return getSignalFor(Direction::NORTH).getLight();
}

const TrafficSignal& Intersection::getSignalFor(Direction dir) const {
    std::map<Direction, TrafficSignal>::const_iterator it = signals.find(dir);
    if (it == signals.end()) {
        throw InvalidDirectionException("No signal configured for direction.");
    }
    return it->second;
}

TrafficSignal& Intersection::getSignalFor(Direction dir) {
    std::map<Direction, TrafficSignal>::iterator it = signals.find(dir);
    if (it == signals.end()) {
        throw InvalidDirectionException("No signal configured for direction.");
    }
    return it->second;
}

std::vector<Vehicle*> Intersection::getWaitingVehicles(Direction dir) const {
    std::map<Direction, TrafficQueue<Vehicle*> >::const_iterator it = queues.find(dir);
    if (it == queues.end()) {
        throw InvalidDirectionException("Unknown direction.");
    }
    return it->second.toVector();
}

std::vector<Vehicle*> Intersection::getAllWaitingVehicles() const {
    std::vector<Vehicle*> result;
    std::vector<Direction> dirs = allDirections();
    for (std::size_t i = 0; i < dirs.size(); ++i) {
        std::vector<Vehicle*> lane = getWaitingVehicles(dirs[i]);
        result.insert(result.end(), lane.begin(), lane.end());
    }
    return result;
}

std::vector<Vehicle*> Intersection::getCrossingVehicles() const {
    std::vector<Vehicle*> result;
    std::vector<Direction> dirs = allDirections();
    for (std::size_t i = 0; i < dirs.size(); ++i) {
        std::map<Direction, std::vector<Vehicle*> >::const_iterator it = crossingLanes.find(dirs[i]);
        if (it != crossingLanes.end()) {
            result.insert(result.end(), it->second.begin(), it->second.end());
        }
    }
    return result;
}

std::size_t Intersection::getQueueLength(Direction dir) const {
    std::map<Direction, TrafficQueue<Vehicle*> >::const_iterator it = queues.find(dir);
    if (it == queues.end()) {
        throw InvalidDirectionException("Unknown direction.");
    }
    return it->second.size();
}

std::size_t Intersection::getMaxQueueLength() const {
    std::size_t maxLen = 0;
    std::vector<Direction> dirs = allDirections();
    for (std::size_t i = 0; i < dirs.size(); ++i) {
        std::map<Direction, TrafficQueue<Vehicle*> >::const_iterator it = queues.find(dirs[i]);
        if (it != queues.end() && it->second.getMaxObservedSize() > maxLen) {
            maxLen = it->second.getMaxObservedSize();
        }
    }
    return maxLen;
}

int Intersection::getCrossedCount(Direction dir) const {
    std::map<Direction, int>::const_iterator it = crossedCountByDirection.find(dir);
    return (it != crossedCountByDirection.end()) ? it->second : 0;
}

const std::map<Direction, int>& Intersection::getCrossedCountsMap() const noexcept {
    return crossedCountByDirection;
}

bool Intersection::isManualMode() const noexcept { return manualMode; }
void Intersection::setManualMode(bool manual) noexcept { manualMode = manual; }
bool Intersection::isEmergencyPreemptionActive() const noexcept { return emergencyPreemptionActive; }
const std::string& Intersection::getEmergencyPreemptionDirection() const noexcept {
    return emergencyPreemptionDirection;
}
int Intersection::getCurrentPhase() const noexcept { return currentPhase; }

void Intersection::setDirectionSignal(Direction dir,
                                      SignalState newState,
                                      int stepNumber,
                                      TrafficLogger<SignalLogEntry>& signalLogger,
                                      TrafficLogger<SimulationEvent>& eventLogger) {
    if (!manualMode) {
        throw InvalidSignalException("Manual signal control is only allowed when Manual Mode is enabled.");
    }
    try {
        validateSafetyInvariant(dir, newState);
    } catch (const InvalidSignalException&) {
        // Demonstrate exception rethrowing after logging diagnostic context
        eventLogger.log(SimulationEvent(stepNumber, "ERROR",
                                        "Blocked unsafe signal change on " + directionToString(dir)));
        throw;
    }

    SignalState prev = signals[dir].getState();
    signals[dir].setState(newState);
    if (prev != newState) {
        signalLogger.log(SignalLogEntry(stepNumber,
                                        directionToString(dir),
                                        signalStateToString(prev),
                                        signalStateToString(newState)));
        eventLogger.log(SimulationEvent(stepNumber, "SIGNAL",
                                        "Manual control: " + directionToString(dir) + " set to " +
                                        signalStateToString(newState) + "."));
    }
}

void Intersection::setAxisGreenSafe(bool northSouthAxis,
                                    int stepNumber,
                                    TrafficLogger<SignalLogEntry>& signalLogger,
                                    TrafficLogger<SimulationEvent>& eventLogger) {
    applyPhase(northSouthAxis ? 0 : 2, stepNumber, signalLogger, eventLogger);
}

void Intersection::setSignalDurations(Direction dir, int greenDur, int yellowDur, int redDur) {
    signals[dir].setDurations(greenDur, yellowDur, redDur);
}

std::vector<Vehicle*> Intersection::processStep(int stepNumber,
                                                TrafficLogger<SignalLogEntry>& signalLogger,
                                                TrafficLogger<SimulationEvent>& eventLogger) {
    std::vector<Vehicle*> newlyCrossed;
    std::vector<Direction> dirs = allDirections();

    // 1. Advance vehicles already inside the intersection first so yellow clearance works safely.
    for (std::size_t i = 0; i < dirs.size(); ++i) {
        Direction d = dirs[i];
        std::vector<Vehicle*>& active = crossingLanes[d];
        std::vector<Vehicle*> stillCrossing;
        for (std::size_t j = 0; j < active.size(); ++j) {
            Vehicle* v = active[j];
            if (v->advanceCrossingStep()) {
                ++crossedCountByDirection[d];
                newlyCrossed.push_back(v);
                eventLogger.log(SimulationEvent(
                    stepNumber,
                    v->isEmergency() ? "EMERGENCY" : "CROSSED",
                    v->getType() + " #" + std::to_string(v->getId()) +
                    " crossed intersection from " + directionToString(d) + "."));
            } else {
                stillCrossing.push_back(v);
            }
        }
        active = stillCrossing;
    }

    // 2. Check for Emergency Vehicle Preemption or Automatic Signal Cycling.
    Direction emergDir = Direction::NORTH;
    bool hasEmergencyWaiting = detectEmergencyWaitingDirection(emergDir);

    if (hasEmergencyWaiting && !signals[emergDir].allowsVehicles()) {
        bool emergNS = (emergDir == Direction::NORTH || emergDir == Direction::SOUTH);
        emergencyPreemptionActive = true;
        emergencyPreemptionDirection = directionToString(emergDir);

        if (!manualMode) {
            bool oppositeAxisGreen = emergNS
                                         ? (signals[Direction::EAST].allowsVehicles() || signals[Direction::WEST].allowsVehicles())
                                         : (signals[Direction::NORTH].allowsVehicles() || signals[Direction::SOUTH].allowsVehicles());
            bool oppositeAxisYellow = emergNS
                                          ? (signals[Direction::EAST].isYellow() || signals[Direction::WEST].isYellow())
                                          : (signals[Direction::NORTH].isYellow() || signals[Direction::SOUTH].isYellow());

            if (oppositeAxisGreen) {
                // Safe preemption: switch active axis to YELLOW first for clearance.
                applyPhase(emergNS ? 3 : 1, stepNumber, signalLogger, eventLogger);
                eventLogger.log(SimulationEvent(
                    stepNumber, "EMERGENCY",
                    "Emergency preemption initiated for " + directionToString(emergDir) +
                    "; clearing perpendicular axis via YELLOW."));
            } else if (oppositeAxisYellow && hasActiveCrossingOnAxis(!emergNS)) {
                // Wait one more step while crossing vehicles clear on YELLOW.
                eventLogger.log(SimulationEvent(
                    stepNumber, "EMERGENCY",
                    "Holding clearance on YELLOW before granting GREEN to " +
                    directionToString(emergDir) + "."));
            } else {
                // Safe to grant GREEN to emergency direction's axis!
                applyPhase(emergNS ? 0 : 2, stepNumber, signalLogger, eventLogger);
                eventLogger.log(SimulationEvent(
                    stepNumber, "EMERGENCY",
                    "Emergency vehicle received GREEN priority on " +
                    directionToString(emergDir) + "."));
            }
        } else {
            eventLogger.log(SimulationEvent(
                stepNumber, "EMERGENCY",
                "Emergency vehicle waiting on " + directionToString(emergDir) +
                " (Manual Mode active: switch signal manually or switch back to Auto Cycle)."));
        }
    } else {
        emergencyPreemptionActive = false;
        emergencyPreemptionDirection.clear();

        if (!manualMode) {
            // Normal automatic phase cycling based on signal duration.
            Direction refDir = (currentPhase == 0 || currentPhase == 1)
                                   ? Direction::NORTH
                                   : Direction::EAST;
            if (signals[refDir].getElapsedInState() >= signals[refDir].getCurrentDuration()) {
                int nextPhase = (currentPhase + 1) % 4;
                applyPhase(nextPhase, stepNumber, signalLogger, eventLogger);
            }
        }
    }

    // 3. Tick all traffic signals.
    for (std::size_t i = 0; i < dirs.size(); ++i) {
        signals[dirs[i]].tick();
    }

    // 4. Admit waiting vehicles from GREEN lanes into the intersection, and increment waiting time for others.
    for (std::size_t i = 0; i < dirs.size(); ++i) {
        Direction d = dirs[i];
        TrafficQueue<Vehicle*>& q = queues[d];

        if (signals[d].allowsVehicles() && !q.isEmpty() && crossingLanes[d].size() < 2) {
            // Promote any emergency vehicle waiting in this green lane.
            if (q.promoteFirstMatching(IsActiveEmergencyPredicate())) {
                Vehicle* frontCheck = q.front();
                if (frontCheck != nullptr && frontCheck->isEmergency()) {
                    eventLogger.log(SimulationEvent(
                        stepNumber, "EMERGENCY",
                        "Emergency vehicle #" + std::to_string(frontCheck->getId()) +
                        " prioritized in " + directionToString(d) + " queue."));
                }
            }
            Vehicle* entering = q.dequeue();
            entering->enterIntersection();
            crossingLanes[d].push_back(entering);
            eventLogger.log(SimulationEvent(
                stepNumber,
                entering->isEmergency() ? "EMERGENCY" : "FLOW",
                entering->getType() + " #" + std::to_string(entering->getId()) +
                " entered intersection from " + directionToString(d) + "."));
        }

        // Remaining waiting vehicles in this direction increment waiting time.
        std::vector<Vehicle*> remainingWaiting = q.toVector();
        for (std::size_t j = 0; j < remainingWaiting.size(); ++j) {
            if (remainingWaiting[j] != nullptr) {
                remainingWaiting[j]->waitOneMinute();
            }
        }
    }

    return newlyCrossed;
}

} // namespace endsem
