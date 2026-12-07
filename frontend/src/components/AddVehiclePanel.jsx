import React, { useState } from 'react';
import { PlusCircle, CheckCircle2, AlertCircle } from 'lucide-react';

const VEHICLE_DEFAULTS = {
  Car: { speed: 45, fuel: 40, numPassengers: 2, fuelType: 'Petrol' },
  Bike: { speed: 55, fuel: 15, engineCapacityCC: 250 },
  Bus: { speed: 32, fuel: 90, passengerCapacity: 45 },
  Truck: { speed: 28, fuel: 120, loadCapacityTons: 8.5 },
  EmergencyVehicle: {
    speed: 75,
    fuel: 65,
    emergencyType: 'Ambulance',
    emergencyPriorityLevel: 5,
    emergencyActive: true
  }
};

export default function AddVehiclePanel({ onAddVehicle, busy }) {
  const [type, setType] = useState('Car');
  const [direction, setDirection] = useState('NORTH');
  const [speed, setSpeed] = useState(45);
  const [fuel, setFuel] = useState(40);

  // Derived fields
  const [numPassengers, setNumPassengers] = useState(2);
  const [fuelType, setFuelType] = useState('Petrol');
  const [engineCapacityCC, setEngineCapacityCC] = useState(250);
  const [passengerCapacity, setPassengerCapacity] = useState(45);
  const [loadCapacityTons, setLoadCapacityTons] = useState(8.5);
  const [emergencyType, setEmergencyType] = useState('Ambulance');
  const [emergencyPriorityLevel, setEmergencyPriorityLevel] = useState(5);
  const [emergencyActive, setEmergencyActive] = useState(true);

  const [feedback, setFeedback] = useState(null);

  const handleTypeChange = (nextType) => {
    setType(nextType);
    const defs = VEHICLE_DEFAULTS[nextType];
    if (defs) {
      setSpeed(defs.speed);
      setFuel(defs.fuel);
    }
  };

  const handleSubmit = async (e) => {
    e.preventDefault();
    setFeedback(null);
    const payload = {
      type,
      direction,
      speed: Number(speed),
      fuel: Number(fuel)
    };
    if (type === 'Car') {
      payload.numPassengers = Number(numPassengers);
      payload.fuelType = fuelType;
    } else if (type === 'Bike') {
      payload.engineCapacityCC = Number(engineCapacityCC);
    } else if (type === 'Bus') {
      payload.passengerCapacity = Number(passengerCapacity);
    } else if (type === 'Truck') {
      payload.loadCapacityTons = Number(loadCapacityTons);
    } else if (type === 'EmergencyVehicle') {
      payload.emergencyType = emergencyType;
      payload.emergencyPriorityLevel = Number(emergencyPriorityLevel);
      payload.emergencyActive = emergencyActive;
    }

    try {
      const created = await onAddVehicle(payload);
      setFeedback({
        ok: true,
        text: `${created.type} #${created.id} added to ${created.direction} queue.`
      });
    } catch (err) {
      setFeedback({ ok: false, text: err.message });
    }
  };

  return (
    <div className="bg-[#171D27] border border-[#232B3A] rounded-2xl p-4 sm:p-5">
      <div className="flex items-center gap-2 mb-4">
        <PlusCircle className="w-4 h-4 text-[#27D995]" />
        <h2 className="text-sm font-semibold text-[#F5F7FA] tracking-tight">Add Vehicle</h2>
      </div>

      <form onSubmit={handleSubmit} className="space-y-3">
        <div className="grid grid-cols-2 gap-3">
          <div>
            <label className="block text-[11px] text-[#929BAA] mb-1">Vehicle Type</label>
            <select
              value={type}
              onChange={(e) => handleTypeChange(e.target.value)}
              className="w-full bg-[#11151D] border border-[#253044] rounded-lg px-2.5 py-2 text-xs text-[#F5F7FA] focus:outline-none focus:border-[#529BFF]"
            >
              <option value="Car">Car</option>
              <option value="Bike">Bike</option>
              <option value="Bus">Bus</option>
              <option value="Truck">Truck</option>
              <option value="EmergencyVehicle">Emergency Vehicle</option>
            </select>
          </div>
          <div>
            <label className="block text-[11px] text-[#929BAA] mb-1">Direction</label>
            <select
              value={direction}
              onChange={(e) => setDirection(e.target.value)}
              className="w-full bg-[#11151D] border border-[#253044] rounded-lg px-2.5 py-2 text-xs text-[#F5F7FA] focus:outline-none focus:border-[#529BFF]"
            >
              <option value="NORTH">NORTH</option>
              <option value="SOUTH">SOUTH</option>
              <option value="EAST">EAST</option>
              <option value="WEST">WEST</option>
            </select>
          </div>
        </div>

        <div className="grid grid-cols-2 gap-3">
          <div>
            <label className="block text-[11px] text-[#929BAA] mb-1">Speed (km/h)</label>
            <input
              type="number"
              step="1"
              value={speed}
              onChange={(e) => setSpeed(e.target.value)}
              className="w-full bg-[#11151D] border border-[#253044] rounded-lg px-2.5 py-2 text-xs font-mono-num text-[#F5F7FA] focus:outline-none focus:border-[#529BFF]"
            />
          </div>
          <div>
            <label className="block text-[11px] text-[#929BAA] mb-1">Fuel</label>
            <input
              type="number"
              step="1"
              value={fuel}
              onChange={(e) => setFuel(e.target.value)}
              className="w-full bg-[#11151D] border border-[#253044] rounded-lg px-2.5 py-2 text-xs font-mono-num text-[#F5F7FA] focus:outline-none focus:border-[#529BFF]"
            />
          </div>
        </div>

        {type === 'Car' && (
          <div className="grid grid-cols-2 gap-3">
            <div>
              <label className="block text-[11px] text-[#929BAA] mb-1">Passengers</label>
              <input
                type="number"
                value={numPassengers}
                onChange={(e) => setNumPassengers(e.target.value)}
                className="w-full bg-[#11151D] border border-[#253044] rounded-lg px-2.5 py-2 text-xs font-mono-num text-[#F5F7FA] focus:outline-none focus:border-[#529BFF]"
              />
            </div>
            <div>
              <label className="block text-[11px] text-[#929BAA] mb-1">Fuel Type</label>
              <select
                value={fuelType}
                onChange={(e) => setFuelType(e.target.value)}
                className="w-full bg-[#11151D] border border-[#253044] rounded-lg px-2.5 py-2 text-xs text-[#F5F7FA] focus:outline-none focus:border-[#529BFF]"
              >
                <option value="Petrol">Petrol</option>
                <option value="Diesel">Diesel</option>
                <option value="Electric">Electric</option>
                <option value="Hybrid">Hybrid</option>
              </select>
            </div>
          </div>
        )}

        {type === 'Bike' && (
          <div>
            <label className="block text-[11px] text-[#929BAA] mb-1">Engine Capacity (CC)</label>
            <input
              type="number"
              value={engineCapacityCC}
              onChange={(e) => setEngineCapacityCC(e.target.value)}
              className="w-full bg-[#11151D] border border-[#253044] rounded-lg px-2.5 py-2 text-xs font-mono-num text-[#F5F7FA] focus:outline-none focus:border-[#529BFF]"
            />
          </div>
        )}

        {type === 'Bus' && (
          <div>
            <label className="block text-[11px] text-[#929BAA] mb-1">Passenger Capacity</label>
            <input
              type="number"
              value={passengerCapacity}
              onChange={(e) => setPassengerCapacity(e.target.value)}
              className="w-full bg-[#11151D] border border-[#253044] rounded-lg px-2.5 py-2 text-xs font-mono-num text-[#F5F7FA] focus:outline-none focus:border-[#529BFF]"
            />
          </div>
        )}

        {type === 'Truck' && (
          <div>
            <label className="block text-[11px] text-[#929BAA] mb-1">Load Capacity (Tons)</label>
            <input
              type="number"
              step="0.5"
              value={loadCapacityTons}
              onChange={(e) => setLoadCapacityTons(e.target.value)}
              className="w-full bg-[#11151D] border border-[#253044] rounded-lg px-2.5 py-2 text-xs font-mono-num text-[#F5F7FA] focus:outline-none focus:border-[#529BFF]"
            />
          </div>
        )}

        {type === 'EmergencyVehicle' && (
          <div className="space-y-3">
            <div className="grid grid-cols-2 gap-3">
              <div>
                <label className="block text-[11px] text-[#929BAA] mb-1">Emergency Type</label>
                <select
                  value={emergencyType}
                  onChange={(e) => setEmergencyType(e.target.value)}
                  className="w-full bg-[#11151D] border border-[#253044] rounded-lg px-2.5 py-2 text-xs text-[#F5F7FA] focus:outline-none focus:border-[#529BFF]"
                >
                  <option value="Ambulance">Ambulance</option>
                  <option value="Fire Truck">Fire Truck</option>
                  <option value="Police">Police</option>
                </select>
              </div>
              <div>
                <label className="block text-[11px] text-[#929BAA] mb-1">Priority Level (1-5)</label>
                <input
                  type="number"
                  min="1"
                  max="5"
                  value={emergencyPriorityLevel}
                  onChange={(e) => setEmergencyPriorityLevel(e.target.value)}
                  className="w-full bg-[#11151D] border border-[#253044] rounded-lg px-2.5 py-2 text-xs font-mono-num text-[#F5F7FA] focus:outline-none focus:border-[#529BFF]"
                />
              </div>
            </div>
            <label className="flex items-center gap-2 text-xs text-[#F5F7FA] cursor-pointer">
              <input
                type="checkbox"
                checked={emergencyActive}
                onChange={(e) => setEmergencyActive(e.target.checked)}
                className="accent-[#F05252]"
              />
              Emergency Siren Active (enables intersection preemption)
            </label>
          </div>
        )}

        <button
          type="submit"
          disabled={busy}
          className="w-full py-2 rounded-lg bg-[#529BFF] hover:bg-[#3f8af5] text-[#090B10] font-semibold text-xs transition cursor-pointer disabled:opacity-50"
        >
          Add Vehicle to C++ Engine
        </button>

        {feedback && (
          <div
            className={`flex items-start gap-2 rounded-lg px-3 py-2 text-xs border ${
              feedback.ok
                ? 'bg-[#27D995]/10 border-[#27D995]/30 text-[#27D995]'
                : 'bg-[#F05252]/10 border-[#F05252]/30 text-[#F05252]'
            }`}
          >
            {feedback.ok ? (
              <CheckCircle2 className="w-3.5 h-3.5 shrink-0 mt-0.5" />
            ) : (
              <AlertCircle className="w-3.5 h-3.5 shrink-0 mt-0.5" />
            )}
            <span>{feedback.text}</span>
          </div>
        )}
      </form>
    </div>
  );
}
