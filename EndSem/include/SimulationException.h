#ifndef ENDSEM_SIMULATION_EXCEPTION_H
#define ENDSEM_SIMULATION_EXCEPTION_H

#include <stdexcept>
#include <string>

namespace endsem {

// Base custom exception for all simulation domain errors.
class SimulationException : public std::runtime_error {
protected:
    std::string errorCode;

public:
    explicit SimulationException(const std::string& message,
                                 const std::string& code = "SIMULATION_ERROR");
    virtual ~SimulationException() noexcept {}

    const std::string& getErrorCode() const noexcept;
};

// Thrown when vehicle type, speed, fuel, or subclass attributes are invalid.
class InvalidVehicleException : public SimulationException {
public:
    explicit InvalidVehicleException(const std::string& message);
    virtual ~InvalidVehicleException() noexcept {}
};

// Thrown on invalid signal duration, state name, or conflicting green/yellow states.
class InvalidSignalException : public SimulationException {
public:
    explicit InvalidSignalException(const std::string& message);
    virtual ~InvalidSignalException() noexcept {}
};

// Thrown when accessing or removing from an empty TrafficQueue.
class EmptyQueueException : public SimulationException {
public:
    explicit EmptyQueueException(const std::string& message);
    virtual ~EmptyQueueException() noexcept {}
};

// Thrown when an unrecognized traffic direction is supplied.
class InvalidDirectionException : public SimulationException {
public:
    explicit InvalidDirectionException(const std::string& message);
    virtual ~InvalidDirectionException() noexcept {}
};

} // namespace endsem

#endif
