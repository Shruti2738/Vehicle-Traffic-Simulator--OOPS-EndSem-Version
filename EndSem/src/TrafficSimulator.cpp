#include "TrafficSimulator.h"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <sstream>
#include "SimulationException.h"
#include "StreamUtils.h"
#include "TrafficAlgorithms.h"

namespace endsem {

namespace {

// Minimal, safe flat-JSON object parser for the --bridge protocol.
// Extracts string/number/boolean fields into a map<string, string>.
std::map<std::string, std::string> parseFlatJsonObject(const std::string& json) {
    std::map<std::string, std::string> fields;
    std::size_t i = 0;
    const std::size_t n = json.size();

    auto skipWs = [&]() {
        while (i < n && std::isspace(static_cast<unsigned char>(json[i]))) {
            ++i;
        }
    };

    auto parseQuoted = [&]() -> std::string {
        if (i >= n || json[i] != '\"') {
            throw SimulationException("Expected quoted string in JSON payload.", "INVALID_JSON");
        }
        ++i;
        std::string out;
        while (i < n) {
            char c = json[i++];
            if (c == '\\' && i < n) {
                char esc = json[i++];
                switch (esc) {
                    case '\"': out.push_back('\"'); break;
                    case '\\': out.push_back('\\'); break;
                    case 'n':  out.push_back('\n'); break;
                    case 'r':  out.push_back('\r'); break;
                    case 't':  out.push_back('\t'); break;
                    default:   out.push_back(esc); break;
                }
            } else if (c == '\"') {
                return out;
            } else {
                out.push_back(c);
            }
        }
        throw SimulationException("Unterminated JSON string.", "INVALID_JSON");
    };

    skipWs();
    if (i >= n || json[i] != '{') {
        throw SimulationException("Expected JSON object starting with '{'.", "INVALID_JSON");
    }
    ++i;
    skipWs();
    if (i < n && json[i] == '}') {
        return fields;
    }

    while (i < n) {
        skipWs();
        std::string key = parseQuoted();
        skipWs();
        if (i >= n || json[i] != ':') {
            throw SimulationException("Expected ':' after JSON key '" + key + "'.", "INVALID_JSON");
        }
        ++i;
        skipWs();
        if (i >= n) {
            throw SimulationException("Unexpected end of JSON after key '" + key + "'.", "INVALID_JSON");
        }
        std::string val;
        if (json[i] == '\"') {
            val = parseQuoted();
        } else {
            std::size_t start = i;
            while (i < n && json[i] != ',' && json[i] != '}' &&
                   !std::isspace(static_cast<unsigned char>(json[i]))) {
                ++i;
            }
            val = json.substr(start, i - start);
            if (val.empty()) {
                throw SimulationException("Empty value for JSON key '" + key + "'.", "INVALID_JSON");
            }
        }
        fields[key] = val;
        skipWs();
        if (i < n && json[i] == ',') {
            ++i;
            continue;
        }
        if (i < n && json[i] == '}') {
            break;
        }
        throw SimulationException("Malformed JSON separator near key '" + key + "'.", "INVALID_JSON");
    }
    return fields;
}

bool hasField(const std::map<std::string, std::string>& m, const std::string& key) {
    return m.find(key) != m.end();
}

int parseIntField(const std::map<std::string, std::string>& m, const std::string& key, int fallback) {
    std::map<std::string, std::string>::const_iterator it = m.find(key);
    if (it == m.end() || it->second.empty() || it->second == "null") {
        return fallback;
    }
    char* endPtr = nullptr;
    long val = std::strtol(it->second.c_str(), &endPtr, 10);
    if (endPtr == it->second.c_str() || *endPtr != '\0') {
        throw SimulationException("Invalid integer for field '" + key + "': " + it->second, "INVALID_INPUT");
    }
    return static_cast<int>(val);
}

double parseDoubleField(const std::map<std::string, std::string>& m, const std::string& key, double fallback) {
    std::map<std::string, std::string>::const_iterator it = m.find(key);
    if (it == m.end() || it->second.empty() || it->second == "null") {
        return fallback;
    }
    char* endPtr = nullptr;
    double val = std::strtod(it->second.c_str(), &endPtr);
    if (endPtr == it->second.c_str() || *endPtr != '\0') {
        throw SimulationException("Invalid number for field '" + key + "': " + it->second, "INVALID_INPUT");
    }
    return val;
}

bool parseBoolField(const std::map<std::string, std::string>& m, const std::string& key, bool fallback) {
    std::map<std::string, std::string>::const_iterator it = m.find(key);
    if (it == m.end() || it->second.empty() || it->second == "null") {
        return fallback;
    }
    std::string norm = toUpperTrimmed(it->second);
    if (norm == "TRUE" || norm == "1" || norm == "YES") return true;
    if (norm == "FALSE" || norm == "0" || norm == "NO") return false;
    throw SimulationException("Invalid boolean for field '" + key + "': " + it->second, "INVALID_INPUT");
}

} // namespace

// Friend class TrafficAnalyticsInspector implementations
std::string TrafficAnalyticsInspector::inspectInternalSummary(const TrafficSimulator& sim) {
    std::ostringstream oss;
    oss << "OwnedPtrs=" << sim.ownedVehicles.size()
        << ", Step=" << sim.stepCount
        << ", TotalCrossed=" << sim.totalCrossedAllTime
        << ", AuditEntries=" << sim.fleetAudit.getAuditEntryCount()
        << ", Hardware=" << const_cast<IntersectionDiagnosticMonitor&>(sim.diagnosticMonitor).collectExtendedTelemetry();
    return oss.str();
}

int TrafficAnalyticsInspector::getOwnedPointerCount(const TrafficSimulator& sim) noexcept {
    return static_cast<int>(sim.ownedVehicles.size());
}

double TrafficAnalyticsInspector::getHighestWaitAmongActive(const TrafficSimulator& sim) {
    if (sim.ownedVehicles.empty()) {
        return 0.0;
    }
    std::vector<Vehicle*>::const_iterator maxIt = std::max_element(
        sim.ownedVehicles.begin(),
        sim.ownedVehicles.end(),
        [](const Vehicle* a, const Vehicle* b) {
            return a->getWaitingTime() < b->getWaitingTime();
        });
    return static_cast<double>((*maxIt)->getWaitingTime());
}

TrafficSimulator::TrafficSimulator()
    : eventLogger(80),
      signalLogger(60),
      fleetAudit(100),
      stepCount(0),
      running(false),
      speedMultiplier(1),
      totalCrossedAllTime(0) {
    eventLogger.log(SimulationEvent(0, "SYSTEM", "Traffic simulator initialized (4-way intersection ready)."));
    fleetAudit.recordAuditEvent("Simulator initialized");
}

TrafficSimulator::~TrafficSimulator() noexcept {
    cleanupVehicles();
}

void TrafficSimulator::cleanupVehicles() noexcept {
    for (std::size_t i = 0; i < ownedVehicles.size(); ++i) {
        delete ownedVehicles[i];
        ownedVehicles[i] = nullptr;
    }
    ownedVehicles.clear();
    vehicleById.clear();
}

void TrafficSimulator::recordThroughputSample(int crossedInStep) {
    if (recentThroughputPerStep.size() >= 15) {
        recentThroughputPerStep.pop();
    }
    recentThroughputPerStep.push(crossedInStep);
}

void TrafficSimulator::start() {
    if (!running) {
        running = true;
        eventLogger.log(SimulationEvent(stepCount, "SYSTEM", "Simulation started."));
    }
}

void TrafficSimulator::pause() {
    if (running) {
        running = false;
        eventLogger.log(SimulationEvent(stepCount, "SYSTEM", "Simulation paused."));
    }
}

void TrafficSimulator::resume() {
    if (!running) {
        running = true;
        eventLogger.log(SimulationEvent(stepCount, "SYSTEM", "Simulation resumed."));
    }
}

void TrafficSimulator::reset() {
    cleanupVehicles();
    intersection.reset();
    eventLogger.clear();
    signalLogger.clear();
    while (!recentThroughputPerStep.empty()) {
        recentThroughputPerStep.pop();
    }
    stepCount = 0;
    running = false;
    speedMultiplier = 1;
    totalCrossedAllTime = 0;
    eventLogger.log(SimulationEvent(0, "SYSTEM", "Simulation reset to initial state."));
    fleetAudit.recordAuditEvent("Simulation reset");
}

void TrafficSimulator::setSpeedMultiplier(int multiplier) {
    if (multiplier != 1 && multiplier != 2 && multiplier != 4) {
        throw SimulationException("Speed multiplier must be 1, 2, or 4.", "INVALID_SPEED");
    }
    speedMultiplier = multiplier;
    eventLogger.log(SimulationEvent(stepCount, "SYSTEM",
                                    "Simulation speed set to " + std::to_string(multiplier) + "x."));
}

int TrafficSimulator::getSpeedMultiplier() const noexcept { return speedMultiplier; }
bool TrafficSimulator::isRunning() const noexcept { return running; }
int TrafficSimulator::getStepCount() const noexcept { return stepCount; }

Vehicle* TrafficSimulator::addVehicle(const VehicleCreationParams& params) {
    Vehicle* created = VehicleFactory::createVehicle(params);
    try {
        ownedVehicles.push_back(created);
        vehicleById[created->getId()] = created;
        intersection.enqueueVehicle(created);
    } catch (...) {
        // Ensure no memory leak if enqueue fails
        vehicleById.erase(created->getId());
        if (!ownedVehicles.empty() && ownedVehicles.back() == created) {
            ownedVehicles.pop_back();
        }
        delete created;
        throw;
    }

    std::string dirName = directionToString(created->getDirection());
    eventLogger.log(SimulationEvent(
        stepCount,
        created->isEmergency() ? "EMERGENCY" : "VEHICLE",
        created->getType() + " #" + std::to_string(created->getId()) +
        " added to " + dirName + " queue (" + created->getSpecificSummary() + ")."));
    fleetAudit.recordAuditEvent("Added " + created->getType() + " #" + std::to_string(created->getId()));
    return created;
}

const Vehicle* TrafficSimulator::findVehicleById(int id) const {
    std::unordered_map<int, Vehicle*>::const_iterator it = vehicleById.find(id);
    if (it == vehicleById.end()) {
        throw InvalidVehicleException("Vehicle with ID #" + std::to_string(id) + " not found.");
    }
    return it->second;
}

std::vector<const Vehicle*> TrafficSimulator::getAllVehicles() const {
    std::vector<const Vehicle*> result;
    result.reserve(ownedVehicles.size());
    std::for_each(ownedVehicles.begin(), ownedVehicles.end(), [&](const Vehicle* v) {
        result.push_back(v);
    });
    return result;
}

std::vector<const Vehicle*> TrafficSimulator::getSortedVehiclesByPriority() const {
    std::vector<const Vehicle*> result = getAllVehicles();
    std::sort(result.begin(), result.end(), [](const Vehicle* a, const Vehicle* b) {
        return compareVehiclesByPriority(*a, *b);
    });
    return result;
}

void TrafficSimulator::changeSignal() {
    intersection.changeSignal();
}

std::string TrafficSimulator::getSignal() const {
    return intersection.getSignal();
}

void TrafficSimulator::setManualMode(bool manual) {
    intersection.setManualMode(manual);
    eventLogger.log(SimulationEvent(
        stepCount, "SIGNAL",
        manual ? "Manual signal control mode enabled." : "Automatic signal cycling mode enabled."));
}

bool TrafficSimulator::isManualMode() const noexcept {
    return intersection.isManualMode();
}

void TrafficSimulator::controlSignal(Direction dir, SignalState state) {
    intersection.setDirectionSignal(dir, state, stepCount, signalLogger, eventLogger);
}

void TrafficSimulator::switchAxisGreen(bool northSouthAxis) {
    intersection.setAxisGreenSafe(northSouthAxis, stepCount, signalLogger, eventLogger);
}

void TrafficSimulator::configureSignalDurations(Direction dir, int greenDur, int yellowDur, int redDur) {
    intersection.setSignalDurations(dir, greenDur, yellowDur, redDur);
    eventLogger.log(SimulationEvent(
        stepCount, "SIGNAL",
        "Updated " + directionToString(dir) + " signal durations (G=" +
        std::to_string(greenDur) + ", Y=" + std::to_string(yellowDur) +
        ", R=" + std::to_string(redDur) + ")."));
}

void TrafficSimulator::step() {
    ++stepCount;
    std::vector<Vehicle*> newlyCrossed = intersection.processStep(stepCount, signalLogger, eventLogger);
    totalCrossedAllTime += static_cast<int>(newlyCrossed.size());
    recordThroughputSample(static_cast<int>(newlyCrossed.size()));
    diagnosticMonitor.runSelfCheck();
}

void TrafficSimulator::operator()() {
    step();
}

void TrafficSimulator::operator()(Vehicle& vehicle) {
    if (intersection.getSignalFor(vehicle.getDirection()).allowsVehicles()) {
        vehicle.move();
    } else {
        vehicle.waitOneMinute();
    }
}

TrafficReport TrafficSimulator::generateReport() const {
    int totalCreated = static_cast<int>(ownedVehicles.size());
    int waitingTimeSum = 0;
    int waitingCount = 0;
    int crossingCount = 0;
    int crossedCount = 0;
    int emergencyTotal = 0;
    int emergencyCrossed = 0;

    std::map<std::string, int> byType;
    std::map<std::string, int> byDir;
    std::map<std::string, int> crossedDir;
    std::map<std::string, int> greenSteps;

    // Seed zero keys for clean charts
    byType["Car"] = 0;
    byType["Bike"] = 0;
    byType["Bus"] = 0;
    byType["Truck"] = 0;
    byType["EmergencyVehicle"] = 0;

    std::vector<Direction> dirs = allDirections();
    for (std::size_t i = 0; i < dirs.size(); ++i) {
        std::string dStr = directionToString(dirs[i]);
        byDir[dStr] = 0;
        crossedDir[dStr] = intersection.getCrossedCount(dirs[i]);
        greenSteps[dStr] = intersection.getSignalFor(dirs[i]).getTotalGreenSteps();
    }

    std::for_each(ownedVehicles.begin(), ownedVehicles.end(), [&](const Vehicle* v) {
        waitingTimeSum += v->getWaitingTime();
        ++byType[v->getType()];
        ++byDir[directionToString(v->getDirection())];
        if (v->getStatus() == VehicleStatus::WAITING) ++waitingCount;
        else if (v->getStatus() == VehicleStatus::CROSSING) ++crossingCount;
        else if (v->getStatus() == VehicleStatus::CROSSED) ++crossedCount;

        if (v->isEmergency()) {
            ++emergencyTotal;
            if (v->getStatus() == VehicleStatus::CROSSED) {
                ++emergencyCrossed;
            }
        }
    });

    return TrafficReport(
        totalCreated,
        waitingTimeSum,
        crossedCount,
        waitingCount,
        crossingCount,
        static_cast<int>(intersection.getMaxQueueLength()),
        emergencyTotal,
        emergencyCrossed,
        byType,
        byDir,
        crossedDir,
        greenSteps);
}

const Intersection& TrafficSimulator::getIntersection() const noexcept {
    return intersection;
}

std::vector<SimulationEvent> TrafficSimulator::getRecentEvents(std::size_t count) const {
    return eventLogger.getRecent(count);
}

std::vector<SignalLogEntry> TrafficSimulator::getRecentSignalLogs(std::size_t count) const {
    return signalLogger.getRecent(count);
}

std::vector<int> TrafficSimulator::getThroughputHistory() const {
    std::queue<int> copy = recentThroughputPerStep;
    std::vector<int> out;
    while (!copy.empty()) {
        out.push_back(copy.front());
        copy.pop();
    }
    return out;
}

std::string TrafficSimulator::signalsToJson() const {
    std::ostringstream oss;
    oss << "[";
    std::vector<Direction> dirs = allDirections();
    for (std::size_t i = 0; i < dirs.size(); ++i) {
        if (i > 0) oss << ",";
        oss << intersection.getSignalFor(dirs[i]).toJson(intersection.getQueueLength(dirs[i]));
    }
    oss << "]";
    return oss.str();
}

std::string TrafficSimulator::vehiclesToJson() const {
    std::ostringstream oss;
    oss << "[";
    for (std::size_t i = 0; i < ownedVehicles.size(); ++i) {
        if (i > 0) oss << ",";
        oss << ownedVehicles[i]->toJson();
    }
    oss << "]";
    return oss.str();
}

std::string TrafficSimulator::statisticsToJson() const {
    TrafficReport report = generateReport();
    std::vector<int> throughput = getThroughputHistory();

    // Compute average crossing time using TrafficAlgorithms template
    std::vector<double> waitTimes;
    waitTimes.reserve(ownedVehicles.size());
    for (std::size_t i = 0; i < ownedVehicles.size(); ++i) {
        waitTimes.push_back(static_cast<double>(ownedVehicles[i]->getWaitingTime()));
    }
    double avgWait = calculateAverage(waitTimes);
    double maxWait = waitTimes.empty() ? 0.0 : findMaxValue(waitTimes);

    int activeEmergencyWaiting = countMatching(ownedVehicles, [](const Vehicle* v) {
        return v->isEmergency() && v->getStatus() != VehicleStatus::CROSSED;
    });

    std::ostringstream oss;
    oss << "{"
        << "\"stepCount\":" << stepCount
        << ",\"running\":" << (running ? "true" : "false")
        << ",\"speedMultiplier\":" << speedMultiplier
        << ",\"manualMode\":" << (intersection.isManualMode() ? "true" : "false")
        << ",\"emergencyPreemptionActive\":" << (intersection.isEmergencyPreemptionActive() ? "true" : "false")
        << ",\"emergencyPreemptionDirection\":\"" << escapeJsonString(intersection.getEmergencyPreemptionDirection()) << "\""
        << ",\"averageWaitingTime\":" << formatDecimal(avgWait)
        << ",\"maxWaitingTime\":" << formatDecimal(maxWait)
        << ",\"activeEmergencyCount\":" << activeEmergencyWaiting
        << ",\"report\":" << report.toJson()
        << ",\"throughputHistory\":[";
    for (std::size_t i = 0; i < throughput.size(); ++i) {
        if (i > 0) oss << ",";
        oss << throughput[i];
    }
    oss << "]}";
    return oss.str();
}

std::string TrafficSimulator::stateToJson() const {
    std::vector<SimulationEvent> events = getRecentEvents(25);
    std::ostringstream oss;
    oss << "{"
        << "\"stepCount\":" << stepCount
        << ",\"running\":" << (running ? "true" : "false")
        << ",\"speedMultiplier\":" << speedMultiplier
        << ",\"manualMode\":" << (intersection.isManualMode() ? "true" : "false")
        << ",\"currentPhase\":" << intersection.getCurrentPhase()
        << ",\"emergencyPreemptionActive\":" << (intersection.isEmergencyPreemptionActive() ? "true" : "false")
        << ",\"emergencyPreemptionDirection\":\"" << escapeJsonString(intersection.getEmergencyPreemptionDirection()) << "\""
        << ",\"activeSignalSummary\":\"" << escapeJsonString(intersection.getSignal()) << "\""
        << ",\"signals\":" << signalsToJson()
        << ",\"vehicles\":" << vehiclesToJson()
        << ",\"statistics\":" << statisticsToJson()
        << ",\"events\":[";
    for (std::size_t i = 0; i < events.size(); ++i) {
        if (i > 0) oss << ",";
        oss << "{\"step\":" << events[i].step
            << ",\"category\":\"" << escapeJsonString(events[i].category) << "\""
            << ",\"message\":\"" << escapeJsonString(events[i].message) << "\"}";
    }
    oss << "]}";
    return oss.str();
}

std::string TrafficSimulator::handleBridgeCommand(const std::string& jsonLine) {
    try {
        std::map<std::string, std::string> req = parseFlatJsonObject(jsonLine);
        if (!hasField(req, "cmd")) {
            throw SimulationException("Missing 'cmd' field in bridge request.", "MISSING_CMD");
        }
        std::string cmd = toUpperTrimmed(req["cmd"]);

        if (cmd == "GET_STATE") {
            return "{\"ok\":true,\"data\":" + stateToJson() + "}";
        }
        if (cmd == "GET_STATISTICS") {
            return "{\"ok\":true,\"data\":" + statisticsToJson() + "}";
        }
        if (cmd == "GET_VEHICLES") {
            return "{\"ok\":true,\"data\":{\"vehicles\":" + vehiclesToJson() + "}}";
        }
        if (cmd == "GET_VEHICLE") {
            int id = parseIntField(req, "id", -1);
            const Vehicle* v = findVehicleById(id);
            return "{\"ok\":true,\"data\":{\"vehicle\":" + v->toJson() + "}}";
        }
        if (cmd == "ADD_VEHICLE") {
            VehicleCreationParams p;
            if (!hasField(req, "type")) {
                throw InvalidVehicleException("Vehicle 'type' is required.");
            }
            p.type = req["type"];
            p.direction = hasField(req, "direction") ? stringToDirection(req["direction"]) : Direction::NORTH;
            p.speed = parseDoubleField(req, "speed", p.speed);
            p.fuel = parseDoubleField(req, "fuel", p.fuel);
            p.numPassengers = parseIntField(req, "numPassengers", p.numPassengers);
            if (hasField(req, "fuelType") && !req["fuelType"].empty()) {
                p.fuelType = req["fuelType"];
            }
            p.engineCapacityCC = parseIntField(req, "engineCapacityCC", p.engineCapacityCC);
            p.passengerCapacity = parseIntField(req, "passengerCapacity", p.passengerCapacity);
            p.loadCapacityTons = parseDoubleField(req, "loadCapacityTons", p.loadCapacityTons);
            if (hasField(req, "emergencyType") && !req["emergencyType"].empty()) {
                p.emergencyType = req["emergencyType"];
            }
            p.emergencyPriorityLevel = parseIntField(req, "emergencyPriorityLevel", p.emergencyPriorityLevel);
            p.emergencyActive = parseBoolField(req, "emergencyActive", p.emergencyActive);

            Vehicle* added = addVehicle(p);
            return "{\"ok\":true,\"data\":{\"vehicle\":" + added->toJson() + ",\"state\":" + stateToJson() + "}}";
        }
        if (cmd == "GET_SIGNALS") {
            std::ostringstream oss;
            oss << "{\"ok\":true,\"data\":{\"manualMode\":"
                << (intersection.isManualMode() ? "true" : "false")
                << ",\"signals\":" << signalsToJson() << "}}";
            return oss.str();
        }
        if (cmd == "CONTROL_SIGNAL") {
            if (hasField(req, "manualMode")) {
                setManualMode(parseBoolField(req, "manualMode", false));
            }
            if (hasField(req, "axis")) {
                std::string axis = toUpperTrimmed(req["axis"]);
                if (axis == "NS") {
                    switchAxisGreen(true);
                } else if (axis == "EW") {
                    switchAxisGreen(false);
                } else {
                    throw InvalidSignalException("Invalid axis '" + req["axis"] + "'. Expected NS or EW.");
                }
            }
            if (hasField(req, "direction") && hasField(req, "state")) {
                Direction d = stringToDirection(req["direction"]);
                SignalState s = stringToSignalState(req["state"]);
                controlSignal(d, s);
            }
            if (hasField(req, "direction") &&
                (hasField(req, "greenDuration") || hasField(req, "yellowDuration") || hasField(req, "redDuration"))) {
                Direction d = stringToDirection(req["direction"]);
                const TrafficSignal& sig = intersection.getSignalFor(d);
                int g = parseIntField(req, "greenDuration", sig.getGreenDuration());
                int y = parseIntField(req, "yellowDuration", sig.getYellowDuration());
                int r = parseIntField(req, "redDuration", sig.getRedDuration());
                configureSignalDurations(d, g, y, r);
            }
            return "{\"ok\":true,\"data\":" + stateToJson() + "}";
        }
        if (cmd == "START") {
            start();
            return "{\"ok\":true,\"data\":" + stateToJson() + "}";
        }
        if (cmd == "PAUSE") {
            pause();
            return "{\"ok\":true,\"data\":" + stateToJson() + "}";
        }
        if (cmd == "RESUME") {
            resume();
            return "{\"ok\":true,\"data\":" + stateToJson() + "}";
        }
        if (cmd == "RESET") {
            reset();
            return "{\"ok\":true,\"data\":" + stateToJson() + "}";
        }
        if (cmd == "STEP") {
            step();
            return "{\"ok\":true,\"data\":" + stateToJson() + "}";
        }
        if (cmd == "SET_SPEED") {
            int mult = parseIntField(req, "speedMultiplier", 1);
            setSpeedMultiplier(mult);
            return "{\"ok\":true,\"data\":" + stateToJson() + "}";
        }
        if (cmd == "GET_REPORT") {
            return "{\"ok\":true,\"data\":{\"report\":" + generateReport().toJson() +
                   ",\"inspectorSummary\":\"" +
                   escapeJsonString(TrafficAnalyticsInspector::inspectInternalSummary(*this)) + "\"}}";
        }

        throw SimulationException("Unknown bridge command: " + cmd, "UNKNOWN_CMD");
    } catch (const InvalidVehicleException& ex) {
        return "{\"ok\":false,\"error\":{\"code\":\"" + escapeJsonString(ex.getErrorCode()) +
               "\",\"message\":\"" + escapeJsonString(ex.what()) + "\"}}";
    } catch (const InvalidSignalException& ex) {
        return "{\"ok\":false,\"error\":{\"code\":\"" + escapeJsonString(ex.getErrorCode()) +
               "\",\"message\":\"" + escapeJsonString(ex.what()) + "\"}}";
    } catch (const InvalidDirectionException& ex) {
        return "{\"ok\":false,\"error\":{\"code\":\"" + escapeJsonString(ex.getErrorCode()) +
               "\",\"message\":\"" + escapeJsonString(ex.what()) + "\"}}";
    } catch (const EmptyQueueException& ex) {
        return "{\"ok\":false,\"error\":{\"code\":\"" + escapeJsonString(ex.getErrorCode()) +
               "\",\"message\":\"" + escapeJsonString(ex.what()) + "\"}}";
    } catch (const SimulationException& ex) {
        return "{\"ok\":false,\"error\":{\"code\":\"" + escapeJsonString(ex.getErrorCode()) +
               "\",\"message\":\"" + escapeJsonString(ex.what()) + "\"}}";
    } catch (const std::exception& ex) {
        return "{\"ok\":false,\"error\":{\"code\":\"STD_EXCEPTION\",\"message\":\"" +
               escapeJsonString(ex.what()) + "\"}}";
    }
}

void TrafficSimulator::runInteractiveCli(std::istream& in, std::ostream& out, std::ostream& err) {
    Vehicle::setLifecycleLogStream(&out);
    out << "=== VEHICLE TRAFFIC SIMULATOR (ENDSEM CLI) ===\n";
    out << "Commands: [1] Add Vehicle  [2] Step  [3] Status  [4] Report  [0] Exit\n";

    while (true) {
        int choice = -1;
        if (!StreamUtils::readIntInRange(in, err, "Select option (0-4): ", 0, 4, choice, &out)) {
            if (in.eof()) {
                out << "End of input stream reached. Exiting CLI.\n";
                break;
            }
            continue;
        }
        if (choice == 0) {
            out << "Exiting simulator.\n";
            break;
        }
        try {
            if (choice == 1) {
                std::string vType;
                std::string dirStr;
                double speed = 0.0;
                double fuel = 0.0;
                if (!StreamUtils::readNonEmptyWord(in, err, "Type (Car/Bike/Bus/Truck/EmergencyVehicle): ", vType, &out)) break;
                if (!StreamUtils::readNonEmptyWord(in, err, "Direction (NORTH/SOUTH/EAST/WEST): ", dirStr, &out)) break;
                if (!StreamUtils::readPositiveDouble(in, err, "Speed (km/h): ", speed, &out)) break;
                if (!StreamUtils::readPositiveDouble(in, err, "Fuel: ", fuel, &out)) break;

                VehicleCreationParams p;
                p.type = vType;
                p.direction = stringToDirection(dirStr);
                p.speed = speed;
                p.fuel = fuel;
                Vehicle* v = addVehicle(p);
                out << "Added: " << *v << "\n";
            } else if (choice == 2) {
                (*this)();
                out << "Advanced to step " << stepCount << ".\n";
            } else if (choice == 3) {
                std::vector<const Vehicle*> list = getSortedVehiclesByPriority();
                out << "Step " << stepCount << " | North=" << intersection.getSignalFor(Direction::NORTH).getLight()
                    << " | East=" << intersection.getSignalFor(Direction::EAST).getLight() << "\n";
                for (std::size_t i = 0; i < list.size(); ++i) {
                    out << "  " << *list[i] << "\n";
                }
            } else if (choice == 4) {
                out << generateReport() << "\n";
            }
        } catch (const InvalidVehicleException& ex) {
            err << "[Vehicle Error] " << ex.what() << "\n";
        } catch (const InvalidDirectionException& ex) {
            err << "[Direction Error] " << ex.what() << "\n";
        } catch (const SimulationException& ex) {
            err << "[Simulation Error] " << ex.what() << "\n";
        }
    }
    Vehicle::setLifecycleLogStream(nullptr);
}

} // namespace endsem
