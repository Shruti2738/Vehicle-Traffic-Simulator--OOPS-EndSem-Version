#include "SimulationException.h"

namespace endsem {

SimulationException::SimulationException(const std::string& message, const std::string& code)
    : std::runtime_error(message), errorCode(code) {}

const std::string& SimulationException::getErrorCode() const noexcept {
    return errorCode;
}

InvalidVehicleException::InvalidVehicleException(const std::string& message)
    : SimulationException(message, "INVALID_VEHICLE") {}

InvalidSignalException::InvalidSignalException(const std::string& message)
    : SimulationException(message, "INVALID_SIGNAL") {}

EmptyQueueException::EmptyQueueException(const std::string& message)
    : SimulationException(message, "EMPTY_QUEUE") {}

InvalidDirectionException::InvalidDirectionException(const std::string& message)
    : SimulationException(message, "INVALID_DIRECTION") {}

} // namespace endsem
