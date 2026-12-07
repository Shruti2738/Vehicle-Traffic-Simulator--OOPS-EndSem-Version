#ifndef ENDSEM_VEHICLE_FACTORY_H
#define ENDSEM_VEHICLE_FACTORY_H

#include <string>
#include "Vehicle.h"

namespace endsem {

struct VehicleCreationParams {
    std::string type;
    Direction direction;
    double speed;
    double fuel;
    int numPassengers;
    std::string fuelType;
    int engineCapacityCC;
    int passengerCapacity;
    double loadCapacityTons;
    std::string emergencyType;
    int emergencyPriorityLevel;
    bool emergencyActive;

    VehicleCreationParams();
};

class VehicleFactory {
public:
    static Vehicle* createVehicle(const VehicleCreationParams& params);
};

} // namespace endsem

#endif
