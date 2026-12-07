#include "TrafficSignal.h"
#include <sstream>
#include "SimulationException.h"

namespace endsem {

TrafficSignal::TrafficSignal(Direction dir,
                             SignalState initialState,
                             int greenDur,
                             int yellowDur,
                             int redDur)
    : direction(dir),
      currentState(initialState),
      greenDuration(greenDur),
      yellowDuration(yellowDur),
      redDuration(redDur),
      elapsedInState(0),
      totalGreenSteps(0) {
    setDurations(greenDur, yellowDur, redDur);
}

Direction TrafficSignal::getDirection() const noexcept { return direction; }
SignalState TrafficSignal::getState() const noexcept { return currentState; }
std::string TrafficSignal::getLight() const { return signalStateToString(currentState); }
bool TrafficSignal::allowsVehicles() const noexcept { return currentState == SignalState::GREEN; }
bool TrafficSignal::isYellow() const noexcept { return currentState == SignalState::YELLOW; }

int TrafficSignal::getGreenDuration() const noexcept { return greenDuration; }
int TrafficSignal::getYellowDuration() const noexcept { return yellowDuration; }
int TrafficSignal::getRedDuration() const noexcept { return redDuration; }
int TrafficSignal::getElapsedInState() const noexcept { return elapsedInState; }
int TrafficSignal::getTotalGreenSteps() const noexcept { return totalGreenSteps; }

int TrafficSignal::getCurrentDuration() const noexcept {
    switch (currentState) {
        case SignalState::GREEN:  return greenDuration;
        case SignalState::YELLOW: return yellowDuration;
        case SignalState::RED:    return redDuration;
    }
    return redDuration;
}

int TrafficSignal::getRemainingInState() const noexcept {
    int rem = getCurrentDuration() - elapsedInState;
    return (rem > 0) ? rem : 0;
}

void TrafficSignal::setState(SignalState newState) noexcept {
    if (currentState != newState) {
        currentState = newState;
        elapsedInState = 0;
    }
}

void TrafficSignal::setDurations(int greenDur, int yellowDur, int redDur) {
    if (greenDur < 1 || greenDur > 30) {
        throw InvalidSignalException("Green duration must be between 1 and 30 steps.");
    }
    if (yellowDur < 1 || yellowDur > 10) {
        throw InvalidSignalException("Yellow duration must be between 1 and 10 steps.");
    }
    if (redDur < 1 || redDur > 60) {
        throw InvalidSignalException("Red duration must be between 1 and 60 steps.");
    }
    greenDuration = greenDur;
    yellowDuration = yellowDur;
    redDuration = redDur;
}

void TrafficSignal::changeLight() {
    switch (currentState) {
        case SignalState::RED:
            setState(SignalState::GREEN);
            break;
        case SignalState::GREEN:
            setState(SignalState::YELLOW);
            break;
        case SignalState::YELLOW:
            setState(SignalState::RED);
            break;
    }
}

void TrafficSignal::tick() noexcept {
    ++elapsedInState;
    if (currentState == SignalState::GREEN) {
        ++totalGreenSteps;
    }
}

void TrafficSignal::reset(SignalState initialState) noexcept {
    currentState = initialState;
    elapsedInState = 0;
    totalGreenSteps = 0;
}

std::string TrafficSignal::toJson(std::size_t queueLength) const {
    std::ostringstream oss;
    oss << "{"
        << "\"direction\":\"" << directionToString(direction) << "\""
        << ",\"state\":\"" << signalStateToString(currentState) << "\""
        << ",\"duration\":" << getCurrentDuration()
        << ",\"greenDuration\":" << greenDuration
        << ",\"yellowDuration\":" << yellowDuration
        << ",\"redDuration\":" << redDuration
        << ",\"elapsed\":" << elapsedInState
        << ",\"remaining\":" << getRemainingInState()
        << ",\"totalGreenSteps\":" << totalGreenSteps
        << ",\"queueLength\":" << queueLength
        << "}";
    return oss.str();
}

} // namespace endsem
