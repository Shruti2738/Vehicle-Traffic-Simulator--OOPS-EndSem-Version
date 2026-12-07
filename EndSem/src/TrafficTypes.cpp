#include "TrafficTypes.h"
#include <cctype>
#include <cmath>
#include <sstream>
#include "SimulationException.h"

namespace endsem {

std::string toUpperTrimmed(const std::string& input) {
    std::size_t start = 0;
    while (start < input.size() && std::isspace(static_cast<unsigned char>(input[start]))) {
        ++start;
    }
    std::size_t end = input.size();
    while (end > start && std::isspace(static_cast<unsigned char>(input[end - 1]))) {
        --end;
    }
    std::string result;
    result.reserve(end - start);
    for (std::size_t i = start; i < end; ++i) {
        result.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(input[i]))));
    }
    return result;
}

std::string directionToString(Direction dir) {
    switch (dir) {
        case Direction::NORTH: return "NORTH";
        case Direction::SOUTH: return "SOUTH";
        case Direction::EAST:  return "EAST";
        case Direction::WEST:  return "WEST";
    }
    throw InvalidDirectionException("Unknown direction value.");
}

Direction stringToDirection(const std::string& str) {
    std::string norm = toUpperTrimmed(str);
    if (norm == "NORTH" || norm == "N") return Direction::NORTH;
    if (norm == "SOUTH" || norm == "S") return Direction::SOUTH;
    if (norm == "EAST"  || norm == "E") return Direction::EAST;
    if (norm == "WEST"  || norm == "W") return Direction::WEST;
    throw InvalidDirectionException("Invalid direction '" + str + "'. Expected NORTH, SOUTH, EAST, or WEST.");
}

std::vector<Direction> allDirections() {
    std::vector<Direction> dirs;
    dirs.push_back(Direction::NORTH);
    dirs.push_back(Direction::SOUTH);
    dirs.push_back(Direction::EAST);
    dirs.push_back(Direction::WEST);
    return dirs;
}

bool areDirectionsPerpendicular(Direction a, Direction b) noexcept {
    bool aNS = (a == Direction::NORTH || a == Direction::SOUTH);
    bool bNS = (b == Direction::NORTH || b == Direction::SOUTH);
    return aNS != bNS;
}

std::string signalStateToString(SignalState state) {
    switch (state) {
        case SignalState::RED:    return "RED";
        case SignalState::YELLOW: return "YELLOW";
        case SignalState::GREEN:  return "GREEN";
    }
    throw InvalidSignalException("Unknown signal state value.");
}

SignalState stringToSignalState(const std::string& str) {
    std::string norm = toUpperTrimmed(str);
    if (norm == "RED" || norm == "R") return SignalState::RED;
    if (norm == "YELLOW" || norm == "Y") return SignalState::YELLOW;
    if (norm == "GREEN" || norm == "G") return SignalState::GREEN;
    throw InvalidSignalException("Invalid signal state '" + str + "'. Expected RED, YELLOW, or GREEN.");
}

std::string vehicleStatusToString(VehicleStatus status) {
    switch (status) {
        case VehicleStatus::WAITING:  return "WAITING";
        case VehicleStatus::CROSSING: return "CROSSING";
        case VehicleStatus::CROSSED:  return "CROSSED";
    }
    return "WAITING";
}

std::string escapeJsonString(const std::string& input) {
    std::string out;
    out.reserve(input.size() + 8);
    for (std::size_t i = 0; i < input.size(); ++i) {
        char c = input[i];
        switch (c) {
            case '\"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\b': out += "\\b"; break;
            case '\f': out += "\\f"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:
                if (static_cast<unsigned char>(c) < 0x20) {
                    out += ' ';
                } else {
                    out += c;
                }
                break;
        }
    }
    return out;
}

std::string formatDecimal(double value) {
    if (std::isnan(value) || std::isinf(value)) {
        return "0.0";
    }
    long long scaled = static_cast<long long>(std::llround(value * 100.0));
    bool negative = (scaled < 0);
    if (negative) {
        scaled = -scaled;
    }
    long long whole = scaled / 100;
    long long frac = scaled % 100;
    std::ostringstream oss;
    if (negative && (whole > 0 || frac > 0)) {
        oss << '-';
    }
    oss << whole << '.';
    if (frac < 10) {
        oss << '0';
    }
    oss << frac;
    return oss.str();
}

} // namespace endsem
