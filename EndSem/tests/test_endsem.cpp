#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "Bike.h"
#include "Bus.h"
#include "Car.h"
#include "EmergencyVehicle.h"
#include "InheritanceDemos.h"
#include "Intersection.h"
#include "SimulationException.h"
#include "StreamUtils.h"
#include "TrafficAlgorithms.h"
#include "TrafficLogger.h"
#include "TrafficQueue.h"
#include "TrafficReport.h"
#include "TrafficSignal.h"
#include "TrafficSimulator.h"
#include "Truck.h"
#include "Vehicle.h"
#include "VehicleFactory.h"

using namespace endsem;

namespace {

int testsPassed = 0;

void check(bool condition, const std::string& label) {
    if (!condition) {
        std::cerr << "[FAIL] " << label << "\n";
        assert(condition);
    }
    ++testsPassed;
}

void testConstructorsAndDestructorOrder() {
    std::ostringstream logStream;
    Vehicle::setLifecycleLogStream(&logStream);
    int initialActive = Vehicle::getActiveCount();

    {
        Vehicle* v = new Car(50.0, 35.0, Direction::NORTH, 4, "Electric");
        check(Vehicle::getActiveCount() == initialActive + 1, "Dynamic allocation increments activeCount");
        delete v; // Virtual destructor must run Car::~Car then Vehicle::~Vehicle
    }

    check(Vehicle::getActiveCount() == initialActive, "Virtual destructor cleans up activeCount");
    std::string logs = logStream.str();
    std::size_t carDtorPos = logs.find("Car::~Car destroyed");
    std::size_t baseDtorPos = logs.find("Vehicle::~Vehicle destroyed");
    check(carDtorPos != std::string::npos && baseDtorPos != std::string::npos, "Both derived and base destructors logged");
    check(carDtorPos < baseDtorPos, "Derived destructor runs before base destructor");
    Vehicle::setLifecycleLogStream(nullptr);
}

void testEncapsulationThisPointerAndStaticMembers() {
    int beforeTotal = Vehicle::getTotalCreated();
    Car c(48.0, 30.0, Direction::SOUTH, 3, "Hybrid");
    c.setDirection(Direction::EAST).setStatus(VehicleStatus::CROSSING); // chained via *this
    check(c.getDirection() == Direction::EAST, "this pointer chaining sets direction");
    check(c.getStatus() == VehicleStatus::CROSSING, "this pointer chaining sets status");
    check(c.getNumPassengers() == 3, "Encapsulated Car passenger count");
    check(c.getFuelType() == "Hybrid", "Encapsulated Car fuel type");
    check(Vehicle::getTotalCreated() == beforeTotal + 1, "Static totalCreated increments");
}

void testInheritanceModes() {
    // Public inheritance ("is-a"): Car* is a Vehicle*
    Car carObj(45.0, 20.0, Direction::NORTH, 2, "Petrol");
    Vehicle* basePtr = &carObj;
    check(basePtr->getType() == "Car", "Public inheritance allows Vehicle* to point to Car");

    // Protected inheritance: IntersectionDiagnosticMonitor derives publicly from
    // ProtectedSignalUnit which inherits protected from SignalHardwareBase.
    IntersectionDiagnosticMonitor monitor;
    std::string telemetry = monitor.collectExtendedTelemetry();
    check(telemetry.find("pulses=1") != std::string::npos, "Protected inheritance accessible inside derived class");
    check(monitor.readInternalPulseCount() == 1, "Protected base member exposed safely via derived accessor");

    // Private inheritance ("implemented-in-terms-of"): MonitoredFleetAudit
    MonitoredFleetAudit audit(10);
    audit.recordAuditEvent("Unit check event");
    check(audit.getAuditEntryCount() == 1, "Private inheritance exposes controlled audit count");
    check(audit.getAuditHistory()[0] == "Unit check event", "Private inheritance records entry");
}

void testPolymorphismStaticVsDynamicBinding() {
    Car car(50.0, 30.0, Direction::NORTH, 2, "Petrol");
    Bike bike(60.0, 10.0, Direction::SOUTH, 350);
    Bus bus(30.0, 80.0, Direction::EAST, 50);
    Truck truck(25.0, 100.0, Direction::WEST, 20.0);
    EmergencyVehicle amb(75.0, 60.0, Direction::EAST, "Ambulance", 5, true);

    std::vector<Vehicle*> fleet;
    fleet.push_back(&car);
    fleet.push_back(&bike);
    fleet.push_back(&bus);
    fleet.push_back(&truck);
    fleet.push_back(&amb);

    // Static binding demonstration: non-virtual getStaticBindingLabel() resolves by pointer type
    Vehicle* ptrToCar = &car;
    check(ptrToCar->getStaticBindingLabel() == "StaticBase:Vehicle", "Static binding resolves to Vehicle method");
    check(car.getStaticBindingLabel() == "StaticDerived:Car", "Direct derived call resolves to Car method");

    // Dynamic binding demonstration: virtual methods dispatch to actual runtime types
    check(fleet[1]->calculateCrossingTime() < fleet[3]->calculateCrossingTime(),
          "Bike crosses faster than heavy Truck via virtual calculateCrossingTime");
    check(fleet[4]->getPriority() > fleet[0]->getPriority(),
          "EmergencyVehicle priority exceeds Car via virtual getPriority");

    // Polymorphic move behavior
    double bikeFuelBefore = bike.getFuel();
    double busFuelBefore = bus.getFuel();
    fleet[1]->move();
    fleet[2]->move();
    check((bikeFuelBefore - bike.getFuel()) < (busFuelBefore - bus.getFuel()),
          "Polymorphic move consumes less fuel on Bike than Bus");

    // Polymorphic stream insertion via friend operator<<
    std::ostringstream oss;
    oss << *fleet[4];
    check(oss.str().find("Ambulance") != std::string::npos, "Virtual displayDetails used by operator<<");
}

void testDynamicMemoryAndZeroLeaks() {
    int baseline = Vehicle::getActiveCount();
    {
        TrafficSimulator sim;
        VehicleCreationParams p1;
        p1.type = "Car";
        p1.direction = Direction::NORTH;
        VehicleCreationParams p2;
        p2.type = "Truck";
        p2.direction = Direction::SOUTH;
        p2.loadCapacityTons = 18.0;
        sim.addVehicle(p1);
        sim.addVehicle(p2);
        check(TrafficAnalyticsInspector::getOwnedPointerCount(sim) == 2, "Simulator owns 2 dynamic vehicles");
        check(Vehicle::getActiveCount() == baseline + 2, "2 vehicles active on heap");
        sim.reset();
        check(Vehicle::getActiveCount() == baseline, "reset() deletes all owned vehicles cleanly");
        sim.addVehicle(p1);
        check(Vehicle::getActiveCount() == baseline + 1, "1 vehicle active before simulator destructor");
    }
    check(Vehicle::getActiveCount() == baseline, "Simulator destructor cleans up all remaining vehicles (zero leaks)");
}

void testTemplatesAndAlgorithms() {
    TrafficQueue<int> q;
    check(q.isEmpty(), "New TrafficQueue is empty");
    q.enqueue(10);
    q.enqueue(20);
    q.enqueueFront(99);
    check(q.size() == 3, "TrafficQueue size is 3");
    check(q.front() == 99, "enqueueFront places item at front");
    check(q.dequeue() == 99, "dequeue returns front item");
    check(q.dequeue() == 10, "dequeue maintains FIFO");
    check(q.dequeue() == 20, "dequeue removes last item");
    check(q.isEmpty(), "TrafficQueue empty after dequeuing all items");

    bool caughtEmpty = false;
    try {
        q.dequeue();
    } catch (const EmptyQueueException&) {
        caughtEmpty = true;
    }
    check(caughtEmpty, "EmptyQueueException thrown on empty dequeue");

    TrafficLogger<SimulationEvent> evLog(2);
    evLog.log(SimulationEvent(1, "FLOW", "First"));
    evLog.log(SimulationEvent(2, "FLOW", "Second"));
    evLog.log(SimulationEvent(3, "FLOW", "Third"));
    check(evLog.size() == 2, "Bounded TrafficLogger keeps capacity limit");
    check(evLog.getAll()[0].step == 2, "Oldest entry evicted when capacity exceeded");

    std::vector<int> nums;
    nums.push_back(4);
    nums.push_back(12);
    nums.push_back(8);
    check(findMaxValue(nums) == 12, "findMaxValue template returns max");
    check(calculateAverage(nums) == 8.0, "calculateAverage template returns mean");
    check(countMatching(nums, [](int x) { return x >= 8; }) == 2, "countMatching template counts predicate");
    check(areEqual(std::string("NORTH"), std::string("NORTH")), "areEqual template works");
}

void testFriendsAndOperators() {
    Car c1(40.0, 20.0, Direction::NORTH, 2, "Petrol");
    Car c2(40.0, 20.0, Direction::NORTH, 2, "Petrol");
    EmergencyVehicle ev(70.0, 50.0, Direction::NORTH, "Fire Truck", 5, true);

    check(c1 == c1, "Vehicle::operator== reflexive");
    check(!(c1 == c2), "Vehicle::operator== distinguishes distinct IDs");
    check(c1 < ev, "Vehicle::operator< orders lower priority before higher priority");
    check(compareVehiclesByPriority(ev, c1), "Friend compareVehiclesByPriority puts emergency first");

    TrafficReport r1(2, 5);
    TrafficReport r2(3, 7);
    TrafficReport combined = r1 + r2;
    check(combined.getVehicleCount() == 5, "TrafficReport::operator+ sums vehicle counts");
    check(combined.getTotalWaitingTime() == 12, "TrafficReport::operator+ sums waiting times");
    std::ostringstream reportOut;
    reportOut << combined;
    check(reportOut.str().find("Vehicles: 5") != std::string::npos, "TrafficReport::operator<< formats output");
}

void testExceptionsAndRethrowing() {
    // 1. Multiple catch blocks & invalid vehicle exception
    bool caughtInvalidVehicle = false;
    try {
        VehicleCreationParams bad;
        bad.type = "Spaceship";
        Vehicle* v = VehicleFactory::createVehicle(bad);
        delete v;
    } catch (const InvalidVehicleException&) {
        caughtInvalidVehicle = true;
    } catch (const SimulationException&) {
        check(false, "Should hit specific InvalidVehicleException catch before base SimulationException");
    }
    check(caughtInvalidVehicle, "InvalidVehicleException caught properly");

    // 2. Signal safety conflict & exception rethrowing from Intersection::setDirectionSignal
    TrafficSimulator sim;
    sim.setManualMode(true);
    // North & South start GREEN; trying to set EAST to GREEN must throw & rethrow InvalidSignalException
    bool caughtConflict = false;
    try {
        sim.controlSignal(Direction::EAST, SignalState::GREEN);
    } catch (const InvalidSignalException&) {
        caughtConflict = true;
    }
    check(caughtConflict, "Conflicting perpendicular GREEN throws & rethrows InvalidSignalException");
    check(!sim.getRecentEvents(10).empty(), "Rethrowing logged error event before propagating");
}

void testStreamsAndStateChecks() {
    std::istringstream goodStream("42.5");
    std::ostringstream errOut;
    double val = 0.0;
    check(StreamUtils::describeStreamState(goodStream) == "GOOD", "Stream initially GOOD");
    bool ok = StreamUtils::readPositiveDouble(goodStream, errOut, "", val);
    check(ok && val == 42.5, "StreamUtils reads positive double");

    // Test fail() recovery followed by valid input
    std::istringstream badThenGood("abc\n15\n");
    int intVal = 0;
    bool recovered = StreamUtils::readIntInRange(badThenGood, errOut, "", 1, 20, intVal);
    check(recovered && intVal == 15, "StreamUtils detects fail(), clears stream, and recovers");
    check(errOut.str().find("FAIL") != std::string::npos, "StreamUtils logs FAIL state");

    // Test eof() detection
    std::istringstream eofStream("");
    std::string word;
    bool eofHandled = !StreamUtils::readNonEmptyWord(eofStream, errOut, "", word);
    check(eofHandled && eofStream.eof(), "StreamUtils detects eof() cleanly");
}

void testSimulationFlowEmergencyPreemptionAndReports() {
    TrafficSimulator sim;

    // Add a regular car on NORTH (which starts GREEN)
    VehicleCreationParams carParams;
    carParams.type = "Car";
    carParams.direction = Direction::NORTH;
    Vehicle* car = sim.addVehicle(carParams);

    // Add a regular car on EAST (which starts RED) and an EmergencyVehicle behind it on EAST!
    VehicleCreationParams eastCarParams;
    eastCarParams.type = "Car";
    eastCarParams.direction = Direction::EAST;
    Vehicle* eastCar = sim.addVehicle(eastCarParams);

    VehicleCreationParams ambParams;
    ambParams.type = "EmergencyVehicle";
    ambParams.direction = Direction::EAST;
    ambParams.emergencyType = "Ambulance";
    ambParams.emergencyPriorityLevel = 5;
    ambParams.emergencyActive = true;
    Vehicle* amb = sim.addVehicle(ambParams);

    // Run steps via overloaded operator()()
    // Step 1: N/S should transition to YELLOW to preempt for EAST Ambulance; North car enters crossing
    sim();
    check(sim.getStepCount() == 1, "operator()() increments stepCount");
    check(sim.getIntersection().isEmergencyPreemptionActive(), "Emergency preemption activated");

    // Advance enough steps for preemption, ambulance crossing, east car, and cycle back to north car
    for (int i = 0; i < 10; ++i) {
        sim();
        if (i == 2) {
            // Ambulance should cross before regular eastCar even though eastCar arrived first
            check(amb->getStatus() == VehicleStatus::CROSSED, "Ambulance crosses first due to queue priority");
        }
    }

    check(amb->getStatus() == VehicleStatus::CROSSED, "EmergencyVehicle crossed safely via preemption");
    check(car->getStatus() == VehicleStatus::CROSSED, "North Car crossed safely");
    check(eastCar->getStatus() == VehicleStatus::CROSSED, "East Car crossed after emergency vehicle");

    // Verify intersection safety invariant: perpendicular directions never green/yellow simultaneously
    const Intersection& ix = sim.getIntersection();
    bool nsActive = ix.getSignalFor(Direction::NORTH).getState() != SignalState::RED ||
                    ix.getSignalFor(Direction::SOUTH).getState() != SignalState::RED;
    bool ewActive = ix.getSignalFor(Direction::EAST).getState() != SignalState::RED ||
                    ix.getSignalFor(Direction::WEST).getState() != SignalState::RED;
    check(!(nsActive && ewActive), "Safety invariant: N/S and E/W are never non-RED simultaneously");

    TrafficReport report = sim.generateReport();
    check(report.getVehicleCount() == 3, "Report shows 3 total vehicles");
    check(report.getVehiclesCrossed() == 3, "Report shows 3 vehicles crossed");
    check(report.getEmergencyVehicleCount() == 1, "Report shows 1 emergency vehicle");
    check(report.getEmergencyCrossedCount() == 1, "Report shows 1 emergency vehicle crossed");
    check(TrafficAnalyticsInspector::getHighestWaitAmongActive(sim) >= 0.0, "Friend inspector returns wait stat");

    // Test bridge JSON command handling
    std::string stateResp = sim.handleBridgeCommand("{\"cmd\":\"GET_STATE\"}");
    check(stateResp.find("\"ok\":true") != std::string::npos, "Bridge GET_STATE returns ok:true");
    std::string badResp = sim.handleBridgeCommand("{\"cmd\":\"CONTROL_SIGNAL\",\"direction\":\"EAST\",\"state\":\"GREEN\"}");
    check(badResp.find("\"ok\":false") != std::string::npos, "Bridge returns ok:false on disallowed manual signal");
}

} // namespace

int main() {
    std::cout << "Running EndSem C++ Verification Suite...\n";
    testConstructorsAndDestructorOrder();
    testEncapsulationThisPointerAndStaticMembers();
    testInheritanceModes();
    testPolymorphismStaticVsDynamicBinding();
    testDynamicMemoryAndZeroLeaks();
    testTemplatesAndAlgorithms();
    testFriendsAndOperators();
    testExceptionsAndRethrowing();
    testStreamsAndStateChecks();
    testSimulationFlowEmergencyPreemptionAndReports();
    std::cout << "ALL ENDSEM C++ CHECKS PASSED (" << testsPassed << " assertions verified).\n";
    return 0;
}
