#ifndef ENDSEM_VEHICLE_H
#define ENDSEM_VEHICLE_H

#include <iostream>
#include <string>
#include "TrafficTypes.h"

namespace endsem {

// Base class for the polymorphic Vehicle hierarchy.
// Demonstrates encapsulation, protected members, static counters, virtual functions,
// virtual destructor, this pointer, operator overloading, and friend functions.
class Vehicle {
private:
    static int nextId;
    static int totalCreated;
    static int activeCount;
    static std::ostream* lifecycleLogStream;

protected:
    int id;
    std::string type;
    double speed;
    double position;
    double fuel;
    int priority;
    int waitingTime;
    Direction direction;
    VehicleStatus status;
    double crossingProgress;

    void logLifecycle(const std::string& action) const;
    std::string buildBaseJsonFields() const;

public:
    Vehicle(const std::string& vehicleType,
            double initialSpeed,
            double initialFuel,
            Direction dir = Direction::NORTH,
            int basePriority = 1);

    // Virtual destructor ensures derived destructors execute before base destructor.
    virtual ~Vehicle() noexcept;

    // Non-copyable base pointers avoid accidental slicing or double deletion.
    Vehicle(const Vehicle&) = delete;
    Vehicle& operator=(const Vehicle&) = delete;

    // Accessors
    int getId() const noexcept;
    const std::string& getType() const noexcept;
    double getSpeed() const noexcept;
    double getPosition() const noexcept;
    double getFuel() const noexcept;
    int getWaitingTime() const noexcept;
    Direction getDirection() const noexcept;
    VehicleStatus getStatus() const noexcept;
    double getCrossingProgress() const noexcept;

    // Mutators / simulation operations using 'this' pointer
    Vehicle& setDirection(Direction dir);
    Vehicle& setStatus(VehicleStatus newStatus);
    void waitOneMinute();
    void resetCrossingProgress() noexcept;
    void enterIntersection();
    bool advanceCrossingStep();

    // Non-virtual method to explicitly contrast static binding vs dynamic binding.
    std::string getStaticBindingLabel() const;

    // Virtual functions overridden by derived classes (runtime polymorphism).
    virtual void displayDetails(std::ostream& out) const;
    virtual int getPriority() const;
    virtual double calculateCrossingTime() const;
    virtual void move();
    virtual bool isEmergency() const noexcept;
    virtual std::string getSpecificSummary() const;
    virtual std::string toJson() const;

    // Overloaded operators
    bool operator==(const Vehicle& other) const noexcept;
    bool operator<(const Vehicle& other) const noexcept;

    // Static members
    static int getTotalCreated() noexcept;
    static int getActiveCount() noexcept;
    static void resetCountersForTesting() noexcept;
    static void setLifecycleLogStream(std::ostream* stream) noexcept;

    // Friend functions
    friend std::ostream& operator<<(std::ostream& output, const Vehicle& vehicle);
    friend void printTrafficReport(const Vehicle& vehicle);
    friend bool compareVehiclesByPriority(const Vehicle& a, const Vehicle& b);
};

} // namespace endsem

#endif
