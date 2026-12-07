#ifndef ENDSEM_EMERGENCY_VEHICLE_H
#define ENDSEM_EMERGENCY_VEHICLE_H

#include <string>
#include "Vehicle.h"

namespace endsem {

class EmergencyVehicle : public Vehicle {
private:
    std::string emergencyType;
    int emergencyPriorityLevel;
    bool emergencyActive;

public:
    EmergencyVehicle(double speed = 70.0,
                     double fuel = 65.0,
                     Direction dir = Direction::NORTH,
                     const std::string& emergType = "Ambulance",
                     int priorityLevel = 5,
                     bool active = true);

    virtual ~EmergencyVehicle() noexcept;

    const std::string& getEmergencyType() const noexcept;
    int getEmergencyPriorityLevel() const noexcept;
    bool isEmergencyActive() const noexcept;
    void setEmergencyActive(bool active) noexcept;

    std::string getStaticBindingLabel() const;

    virtual void displayDetails(std::ostream& out) const override;
    virtual int getPriority() const override;
    virtual double calculateCrossingTime() const override;
    virtual void move() override;
    virtual bool isEmergency() const noexcept override;
    virtual std::string getSpecificSummary() const override;
    virtual std::string toJson() const override;
};

} // namespace endsem

#endif
