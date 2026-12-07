#ifndef ENDSEM_TRAFFIC_TYPES_H
#define ENDSEM_TRAFFIC_TYPES_H

#include <string>
#include <vector>

namespace endsem {

enum class Direction {
    NORTH = 0,
    SOUTH = 1,
    EAST = 2,
    WEST = 3
};

enum class SignalState {
    RED = 0,
    YELLOW = 1,
    GREEN = 2
};

enum class VehicleStatus {
    WAITING = 0,
    CROSSING = 1,
    CROSSED = 2
};

std::string directionToString(Direction dir);
Direction stringToDirection(const std::string& str);
std::vector<Direction> allDirections();
bool areDirectionsPerpendicular(Direction a, Direction b) noexcept;

std::string signalStateToString(SignalState state);
SignalState stringToSignalState(const std::string& str);

std::string vehicleStatusToString(VehicleStatus status);

std::string toUpperTrimmed(const std::string& input);
std::string escapeJsonString(const std::string& input);
std::string formatDecimal(double value);

} // namespace endsem

#endif
