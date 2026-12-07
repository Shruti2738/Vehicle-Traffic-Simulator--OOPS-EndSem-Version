#ifndef ENDSEM_INHERITANCE_DEMOS_H
#define ENDSEM_INHERITANCE_DEMOS_H

#include <string>
#include <vector>
#include "TrafficLogger.h"

namespace endsem {

// Supporting classes demonstrating explicit public, protected, and private inheritance
// without forcing awkward access modes into the main Vehicle hierarchy.

class SignalHardwareBase {
protected:
    int diagnosticPulseCount;
    std::string hardwareRevision;

public:
    explicit SignalHardwareBase(const std::string& revision = "SIG-HW-v2");
    virtual ~SignalHardwareBase() {}

    void emitHardwarePulse();
    int getHardwarePulseCount() const noexcept;
    std::string getHardwareRevision() const;
};

// PROTECTED INHERITANCE:
// Public members of SignalHardwareBase become protected in ProtectedSignalUnit,
// hiding raw hardware pulse methods from external callers while keeping them
// accessible to further derived classes.
class ProtectedSignalUnit : protected SignalHardwareBase {
public:
    explicit ProtectedSignalUnit(const std::string& revision = "SIG-PROT-v2");
    virtual ~ProtectedSignalUnit() {}

    std::string runSelfCheck();
};

// Publicly derives from ProtectedSignalUnit to prove protected-inherited members
// remain accessible inside subclasses.
class IntersectionDiagnosticMonitor : public ProtectedSignalUnit {
public:
    IntersectionDiagnosticMonitor();
    std::string collectExtendedTelemetry();
    int readInternalPulseCount() const noexcept;
};

// PRIVATE INHERITANCE ("implemented-in-terms-of"):
// Reuses TrafficLogger<std::string> internally while exposing only a strict,
// append-only audit API to external callers.
class MonitoredFleetAudit : private TrafficLogger<std::string> {
public:
    explicit MonitoredFleetAudit(std::size_t maxEntries = 50);

    void recordAuditEvent(const std::string& eventText);
    std::size_t getAuditEntryCount() const noexcept;
    std::vector<std::string> getAuditHistory() const;
};

} // namespace endsem

#endif
