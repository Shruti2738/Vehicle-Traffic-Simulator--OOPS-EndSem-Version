#include "VehicleFactory.h"
#include "Bike.h"
#include "Bus.h"
#include "Car.h"
#include "EmergencyVehicle.h"
#include "SimulationException.h"
#include "Truck.h"

namespace endsem {

VehicleCreationParams::VehicleCreationParams()
    : type("Car"),
      direction(Direction::NORTH),
      speed(45.0),
      fuel(40.0),
      numPassengers(2),
      fuelType("Petrol"),
      engineCapacityCC(250),
      passengerCapacity(45),
      loadCapacityTons(8.5),
      emergencyType("Ambulance"),
      emergencyPriorityLevel(5),
      emergencyActive(true) {}

Vehicle* VehicleFactory::createVehicle(const VehicleCreationParams& params) {
    std::string norm = toUpperTrimmed(params.type);
    if (norm == "CAR") {
        return new Car(params.speed, params.fuel, params.direction,
                       params.numPassengers, params.fuelType);
    }
    if (norm == "BIKE") {
        return new Bike(params.speed, params.fuel, params.direction,
                        params.engineCapacityCC);
    }
    if (norm == "BUS") {
        return new Bus(params.speed, params.fuel, params.direction,
                       params.passengerCapacity);
    }
    if (norm == "TRUCK") {
        return new Truck(params.speed, params.fuel, params.direction,
                         params.loadCapacityTons);
    }
    if (norm == "EMERGENCY" || norm == "EMERGENCYVEHICLE" || norm == "EMERGENCY VEHICLE") {
        return new EmergencyVehicle(params.speed, params.fuel, params.direction,
                                    params.emergencyType, params.emergencyPriorityLevel,
                                    params.emergencyActive);
    }
    throw InvalidVehicleException("Unsupported vehicle type '" + params.type +
                                  "'. Expected Car, Bike, Bus, Truck, or EmergencyVehicle.");
}

} // namespace endsem
