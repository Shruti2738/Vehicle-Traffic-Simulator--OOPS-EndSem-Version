#ifndef ENDSEM_TRAFFIC_SIGNAL_H
#define ENDSEM_TRAFFIC_SIGNAL_H

#include <string>
#include "TrafficTypes.h"

namespace endsem {

class TrafficSignal {
private:
    Direction direction;
    SignalState currentState;
    int greenDuration;
    int yellowDuration;
    int redDuration;
    int elapsedInState;
    int totalGreenSteps;

public:
    explicit TrafficSignal(Direction dir = Direction::NORTH,
                           SignalState initialState = SignalState::RED,
                           int greenDur = 4,
                           int yellowDur = 1,
                           int redDur = 5);

    Direction getDirection() const noexcept;
    SignalState getState() const noexcept;
    std::string getLight() const;
    bool allowsVehicles() const noexcept;
    bool isYellow() const noexcept;

    int getGreenDuration() const noexcept;
    int getYellowDuration() const noexcept;
    int getRedDuration() const noexcept;
    int getCurrentDuration() const noexcept;
    int getElapsedInState() const noexcept;
    int getRemainingInState() const noexcept;
    int getTotalGreenSteps() const noexcept;

    void setState(SignalState newState) noexcept;
    void setDurations(int greenDur, int yellowDur, int redDur);
    void changeLight();
    void tick() noexcept;
    void reset(SignalState initialState = SignalState::RED) noexcept;

    std::string toJson(std::size_t queueLength = 0) const;
};

} // namespace endsem

#endif
