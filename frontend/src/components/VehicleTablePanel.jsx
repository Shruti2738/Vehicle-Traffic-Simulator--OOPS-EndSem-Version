import React from 'react';
import { ListFilter, Eye, X, Siren } from 'lucide-react';

const STATUS_BADGE = {
  WAITING: 'bg-[#F5C451]/15 text-[#F5C451] border-[#F5C451]/30',
  CROSSING: 'bg-[#529BFF]/15 text-[#529BFF] border-[#529BFF]/30',
  CROSSED: 'bg-[#27D995]/15 text-[#27D995] border-[#27D995]/30'
};

const TYPE_BADGE = {
  Car: 'text-[#529BFF]',
  Bike: 'text-[#94A3B8]',
  Bus: 'text-[#F5C451]',
  Truck: 'text-[#CBD5E1]',
  EmergencyVehicle: 'text-[#F05252]'
};

export default function VehicleTablePanel({
  vehicles,
  selectedVehicle,
  onSelectVehicle
}) {
  const ordered = [...(vehicles || [])].sort((a, b) => b.id - a.id);

  return (
    <div className="bg-[#171D27] border border-[#232B3A] rounded-2xl p-4 sm:p-5 flex flex-col gap-4">
      <div className="flex items-center justify-between">
        <div className="flex items-center gap-2">
          <ListFilter className="w-4 h-4 text-[#529BFF]" />
          <h2 className="text-sm font-semibold text-[#F5F7FA] tracking-tight">
            Vehicle Management
          </h2>
        </div>
        <span className="text-xs font-mono-num text-[#929BAA]">
          {ordered.length} tracked
        </span>
      </div>

      {selectedVehicle && (
        <div className="bg-[#11151D] border border-[#2A3750] rounded-xl p-3.5 text-xs">
          <div className="flex items-center justify-between mb-2">
            <div className="flex items-center gap-2">
              <span className={`font-semibold ${TYPE_BADGE[selectedVehicle.type] || 'text-[#F5F7FA]'}`}>
                {selectedVehicle.type} #{selectedVehicle.id}
              </span>
              {selectedVehicle.isEmergency && (
                <Siren className="w-3.5 h-3.5 text-[#F05252]" />
              )}
              <span
                className={`px-2 py-0.5 rounded text-[10px] font-mono-num border ${
                  STATUS_BADGE[selectedVehicle.status] || STATUS_BADGE.WAITING
                }`}
              >
                {selectedVehicle.status}
              </span>
            </div>
            <button
              type="button"
              onClick={() => onSelectVehicle(null)}
              className="text-[#929BAA] hover:text-[#F5F7FA] cursor-pointer"
            >
              <X className="w-4 h-4" />
            </button>
          </div>

          <div className="grid grid-cols-2 sm:grid-cols-4 gap-2 text-[11px] font-mono-num">
            <div>
              <span className="text-[#929BAA] block">Direction</span>
              <span className="text-[#F5F7FA]">{selectedVehicle.direction}</span>
            </div>
            <div>
              <span className="text-[#929BAA] block">Speed / Fuel</span>
              <span className="text-[#F5F7FA]">
                {selectedVehicle.speed} km/h · {selectedVehicle.fuel}
              </span>
            </div>
            <div>
              <span className="text-[#929BAA] block">Priority / Wait</span>
              <span className="text-[#F5F7FA]">
                P{selectedVehicle.priority} · {selectedVehicle.waitingTime}m
              </span>
            </div>
            <div>
              <span className="text-[#929BAA] block">Cross Time</span>
              <span className="text-[#F5F7FA]">{selectedVehicle.crossingTime} steps</span>
            </div>
          </div>
          <p className="mt-2 pt-2 border-t border-[#1E2635] text-[11px] text-[#929BAA]">
            Polymorphic details: <span className="text-[#F5F7FA]">{selectedVehicle.summary}</span>
          </p>
        </div>
      )}

      <div className="overflow-x-auto max-h-[290px] overflow-y-auto">
        <table className="w-full text-left border-collapse text-xs">
          <thead className="sticky top-0 bg-[#171D27] text-[11px] uppercase tracking-wider text-[#929BAA] border-b border-[#232B3A]">
            <tr>
              <th className="py-2 pr-3 font-medium">ID</th>
              <th className="py-2 px-3 font-medium">Type</th>
              <th className="py-2 px-3 font-medium">Direction</th>
              <th className="py-2 px-3 font-medium">Priority</th>
              <th className="py-2 px-3 font-medium">Waiting</th>
              <th className="py-2 px-3 font-medium">Status</th>
              <th className="py-2 pl-3 text-right font-medium">Inspect</th>
            </tr>
          </thead>
          <tbody className="divide-y divide-[#1E2635]">
            {ordered.length === 0 ? (
              <tr>
                <td colSpan={7} className="py-8 text-center text-[#929BAA]">
                  No vehicles in simulation yet. Add one or click Seed Traffic.
                </td>
              </tr>
            ) : (
              ordered.map((v) => (
                <tr
                  key={v.id}
                  onClick={() => onSelectVehicle(v)}
                  className={`hover:bg-[#11151D]/80 transition cursor-pointer ${
                    selectedVehicle?.id === v.id ? 'bg-[#11151D]' : ''
                  }`}
                >
                  <td className="py-2.5 pr-3 font-mono-num text-[#F5F7FA]">#{v.id}</td>
                  <td className={`py-2.5 px-3 font-medium ${TYPE_BADGE[v.type] || 'text-[#F5F7FA]'}`}>
                    {v.type === 'EmergencyVehicle' ? 'Emergency' : v.type}
                  </td>
                  <td className="py-2.5 px-3 font-mono-num text-[#929BAA]">{v.direction}</td>
                  <td className="py-2.5 px-3 font-mono-num text-[#F5F7FA]">P{v.priority}</td>
                  <td className="py-2.5 px-3 font-mono-num text-[#929BAA]">{v.waitingTime}m</td>
                  <td className="py-2.5 px-3">
                    <span
                      className={`inline-block px-2 py-0.5 rounded text-[10px] font-mono-num border ${
                        STATUS_BADGE[v.status] || STATUS_BADGE.WAITING
                      }`}
                    >
                      {v.status}
                    </span>
                  </td>
                  <td className="py-2.5 pl-3 text-right">
                    <button
                      type="button"
                      onClick={(e) => {
                        e.stopPropagation();
                        onSelectVehicle(v);
                      }}
                      className="p-1 rounded hover:bg-[#232B3A] text-[#929BAA] hover:text-[#F5F7FA] cursor-pointer"
                    >
                      <Eye className="w-3.5 h-3.5" />
                    </button>
                  </td>
                </tr>
              ))
            )}
          </tbody>
        </table>
      </div>
    </div>
  );
}
