#include "InheritanceDemos.h"
#include <sstream>

namespace endsem {

SignalHardwareBase::SignalHardwareBase(const std::string& revision)
    : diagnosticPulseCount(0), hardwareRevision(revision) {}

void SignalHardwareBase::emitHardwarePulse() {
    ++diagnosticPulseCount;
}

int SignalHardwareBase::getHardwarePulseCount() const noexcept {
    return diagnosticPulseCount;
}

std::string SignalHardwareBase::getHardwareRevision() const {
    return hardwareRevision;
}

ProtectedSignalUnit::ProtectedSignalUnit(const std::string& revision)
    : SignalHardwareBase(revision) {}

std::string ProtectedSignalUnit::runSelfCheck() {
    // Accessible because SignalHardwareBase public members became protected here.
    emitHardwarePulse();
    std::ostringstream oss;
    oss << getHardwareRevision() << " OK (pulses=" << getHardwarePulseCount() << ")";
    return oss.str();
}

IntersectionDiagnosticMonitor::IntersectionDiagnosticMonitor()
    : ProtectedSignalUnit("SIG-MON-v2") {}

std::string IntersectionDiagnosticMonitor::collectExtendedTelemetry() {
    emitHardwarePulse();
    std::ostringstream oss;
    oss << "Monitor[" << hardwareRevision << "] pulses=" << diagnosticPulseCount;
    return oss.str();
}

int IntersectionDiagnosticMonitor::readInternalPulseCount() const noexcept {
    return getHardwarePulseCount();
}

MonitoredFleetAudit::MonitoredFleetAudit(std::size_t maxEntries)
    : TrafficLogger<std::string>(maxEntries) {}

void MonitoredFleetAudit::recordAuditEvent(const std::string& eventText) {
    log(eventText);
}

std::size_t MonitoredFleetAudit::getAuditEntryCount() const noexcept {
    return size();
}

std::vector<std::string> MonitoredFleetAudit::getAuditHistory() const {
    return getAll();
}

} // namespace endsem
