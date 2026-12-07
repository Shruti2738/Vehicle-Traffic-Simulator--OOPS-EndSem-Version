import React, { useEffect, useState, useCallback } from 'react';
import { AlertTriangle } from 'lucide-react';
import { simulatorApi } from './api/simulatorApi';
import HeaderControls from './components/HeaderControls';
import MetricsStrip from './components/MetricsStrip';
import IntersectionCanvas from './components/IntersectionCanvas';
import AddVehiclePanel from './components/AddVehiclePanel';
import SignalControlPanel from './components/SignalControlPanel';
import VehicleTablePanel from './components/VehicleTablePanel';
import AnalyticsPanel from './components/AnalyticsPanel';
import ActivityFeedPanel from './components/ActivityFeedPanel';
import ReportModal from './components/ReportModal';

export default function App() {
  const [simState, setSimState] = useState(null);
  const [selectedVehicle, setSelectedVehicle] = useState(null);
  const [busy, setBusy] = useState(false);
  const [connectionError, setConnectionError] = useState(null);
  const [reportOpen, setReportOpen] = useState(false);
  const [reportData, setReportData] = useState(null);

  const syncSelectedVehicle = useCallback((nextState) => {
    setSelectedVehicle((prev) => {
      if (!prev || !nextState?.vehicles) return prev;
      return nextState.vehicles.find((v) => v.id === prev.id) || null;
    });
  }, []);

  const fetchState = useCallback(async () => {
    try {
      const data = await simulatorApi.getState();
      setSimState(data);
      syncSelectedVehicle(data);
      setConnectionError(null);
    } catch (err) {
      setConnectionError(err.message);
    }
  }, [syncSelectedVehicle]);

  useEffect(() => {
    fetchState();
  }, [fetchState]);

  // Poll live C++ state smoothly; faster when running.
  useEffect(() => {
    const intervalMs = simState?.running ? 350 : 1200;
    const id = setInterval(fetchState, intervalMs);
    return () => clearInterval(id);
  }, [fetchState, simState?.running]);

  const runAction = async (fn) => {
    setBusy(true);
    try {
      const next = await fn();
      if (next && next.signals) {
        setSimState(next);
        syncSelectedVehicle(next);
      } else if (next?.state) {
        setSimState(next.state);
        syncSelectedVehicle(next.state);
      }
      setConnectionError(null);
      return next;
    } catch (err) {
      setConnectionError(err.message);
      throw err;
    } finally {
      setBusy(false);
    }
  };

  const handleAddVehicle = async (vehicleData) => {
    const res = await runAction(() => simulatorApi.addVehicle(vehicleData));
    return res.vehicle;
  };

  const handleSeedTraffic = async () => {
    const samples = [
      { type: 'Car', direction: 'NORTH', speed: 48, fuel: 40, numPassengers: 2, fuelType: 'Electric' },
      { type: 'Bus', direction: 'SOUTH', speed: 32, fuel: 95, passengerCapacity: 48 },
      { type: 'Bike', direction: 'WEST', speed: 60, fuel: 14, engineCapacityCC: 350 },
      { type: 'Truck', direction: 'EAST', speed: 26, fuel: 130, loadCapacityTons: 12.0 },
      {
        type: 'EmergencyVehicle',
        direction: 'EAST',
        speed: 78,
        fuel: 65,
        emergencyType: 'Ambulance',
        emergencyPriorityLevel: 5,
        emergencyActive: true
      }
    ];
    setBusy(true);
    try {
      let latestState = null;
      for (const sample of samples) {
        const res = await simulatorApi.addVehicle(sample);
        latestState = res.state;
      }
      if (latestState) {
        setSimState(latestState);
        syncSelectedVehicle(latestState);
      }
      setConnectionError(null);
    } catch (err) {
      setConnectionError(err.message);
    } finally {
      setBusy(false);
    }
  };

  const handleOpenReport = async () => {
    try {
      const data = await simulatorApi.getCurrentReport();
      setReportData(data);
      setReportOpen(true);
    } catch (err) {
      setConnectionError(err.message);
    }
  };

  return (
    <div className="min-h-screen bg-[#090B10] text-[#F5F7FA] flex flex-col">
      <HeaderControls
        running={Boolean(simState?.running)}
        stepCount={simState?.stepCount ?? 0}
        speedMultiplier={simState?.speedMultiplier ?? 1}
        emergencyPreemptionActive={Boolean(simState?.emergencyPreemptionActive)}
        emergencyPreemptionDirection={simState?.emergencyPreemptionDirection || ''}
        busy={busy}
        onStart={() => runAction(simulatorApi.startSimulation)}
        onPause={() => runAction(simulatorApi.pauseSimulation)}
        onResume={() => runAction(simulatorApi.resumeSimulation)}
        onStep={() => runAction(simulatorApi.stepSimulation)}
        onReset={() => runAction(simulatorApi.resetSimulation)}
        onSpeedChange={(spd) => runAction(() => simulatorApi.setSpeed(spd))}
        onOpenReport={handleOpenReport}
        onSeedTraffic={handleSeedTraffic}
      />

      <main className="max-w-[1600px] w-full mx-auto px-4 sm:px-6 py-5 space-y-5 flex-1">
        {connectionError && (
          <div className="flex items-center gap-2.5 rounded-xl bg-[#F05252]/10 border border-[#F05252]/30 px-4 py-2.5 text-xs text-[#F05252]">
            <AlertTriangle className="w-4 h-4 shrink-0" />
            <span>Backend connection / simulation error: {connectionError}</span>
          </div>
        )}

        <MetricsStrip statistics={simState?.statistics} signals={simState?.signals} />

        <div className="grid grid-cols-1 xl:grid-cols-12 gap-5 items-start">
          {/* Centerpiece Intersection */}
          <div className="xl:col-span-7 space-y-5">
            <IntersectionCanvas
              signals={simState?.signals}
              vehicles={simState?.vehicles}
              selectedVehicleId={selectedVehicle?.id ?? null}
              onSelectVehicle={setSelectedVehicle}
            />
            <AnalyticsPanel statistics={simState?.statistics} signals={simState?.signals} />
          </div>

          {/* Control & Telemetry Column */}
          <div className="xl:col-span-5 space-y-5">
            <AddVehiclePanel onAddVehicle={handleAddVehicle} busy={busy} />
            <SignalControlPanel
              signals={simState?.signals}
              vehicles={simState?.vehicles}
              manualMode={Boolean(simState?.manualMode)}
              onControlSignal={(payload) => runAction(() => simulatorApi.controlSignal(payload))}
            />
            <VehicleTablePanel
              vehicles={simState?.vehicles}
              selectedVehicle={selectedVehicle}
              onSelectVehicle={setSelectedVehicle}
            />
            <ActivityFeedPanel events={simState?.events} />
          </div>
        </div>
      </main>

      <ReportModal
        open={reportOpen}
        reportData={reportData}
        onClose={() => setReportOpen(false)}
      />
    </div>
  );
}
