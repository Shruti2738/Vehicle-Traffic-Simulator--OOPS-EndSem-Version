import React from 'react';
import { motion, AnimatePresence } from 'framer-motion';
import { Compass } from 'lucide-react';

const SIGNAL_COLORS = {
  GREEN: '#27D995',
  YELLOW: '#F5C451',
  RED: '#F05252'
};

function TrafficLightBox({ x, y, direction, signal }) {
  const state = signal?.state || 'RED';
  const remaining = signal?.remaining ?? 0;
  const color = SIGNAL_COLORS[state] || '#F05252';

  return (
    <g transform={`translate(${x}, ${y})`}>
      <rect
        x="-24"
        y="-14"
        width="48"
        height="28"
        rx="6"
        fill="#0D1118"
        stroke="#2A3447"
        strokeWidth="1.5"
      />
      <circle cx="-11" cy="0" r="5" fill={color} opacity="0.95" />
      <circle cx="-11" cy="0" r="8" fill={color} opacity="0.2" />
      <text
        x="8"
        y="3.5"
        textAnchor="middle"
        fill="#F5F7FA"
        fontSize="10"
        fontFamily="JetBrains Mono, monospace"
        fontWeight="600"
      >
        {direction[0]}·{remaining}
      </text>
    </g>
  );
}

function VehicleGlyph({ vehicle }) {
  const type = vehicle.type;
  const isEmerg = vehicle.isEmergency;

  if (type === 'Bike') {
    return (
      <g>
        <rect x="-6" y="-11" width="12" height="22" rx="5" fill="#1E293B" stroke="#94A3B8" strokeWidth="1.5" />
        <circle cx="0" cy="-6" r="2.5" fill="#529BFF" />
        <circle cx="0" cy="6" r="2.5" fill="#929BAA" />
      </g>
    );
  }
  if (type === 'Bus') {
    return (
      <g>
        <rect x="-12" y="-21" width="24" height="42" rx="4" fill="#2A2416" stroke="#F5C451" strokeWidth="1.6" />
        <rect x="-9" y="-17" width="18" height="6" rx="1.5" fill="#F5C451" opacity="0.85" />
        <line x1="-8" y1="-5" x2="8" y2="-5" stroke="#F5C451" strokeWidth="1" opacity="0.4" />
        <line x1="-8" y1="4" x2="8" y2="4" stroke="#F5C451" strokeWidth="1" opacity="0.4" />
      </g>
    );
  }
  if (type === 'Truck') {
    return (
      <g>
        <rect x="-12" y="-20" width="24" height="27" rx="3" fill="#1F2937" stroke="#929BAA" strokeWidth="1.5" />
        <rect x="-10" y="9" width="20" height="11" rx="2.5" fill="#334155" stroke="#CBD5E1" strokeWidth="1.3" />
      </g>
    );
  }
  if (type === 'EmergencyVehicle') {
    return (
      <g>
        <rect
          x="-11"
          y="-17"
          width="22"
          height="34"
          rx="4"
          fill="#2B1418"
          stroke={isEmerg ? '#F05252' : '#929BAA'}
          strokeWidth="1.8"
        />
        <rect x="-7" y="-13" width="14" height="5" rx="1.5" fill="#529BFF" opacity="0.85" />
        <line x1="0" y1="-3" x2="0" y2="7" stroke="#F05252" strokeWidth="2.4" />
        <line x1="-5" y1="2" x2="5" y2="2" stroke="#F05252" strokeWidth="2.4" />
        {isEmerg && (
          <circle cx="0" cy="-10" r="14" fill="#F05252" opacity="0.16" className="animate-ping" />
        )}
      </g>
    );
  }

  // Default: Car
  return (
    <g>
      <rect x="-10" y="-15" width="20" height="30" rx="5" fill="#132238" stroke="#529BFF" strokeWidth="1.6" />
      <rect x="-7" y="-10" width="14" height="6" rx="1.5" fill="#529BFF" opacity="0.7" />
      <rect x="-7" y="4" width="14" height="4" rx="1" fill="#529BFF" opacity="0.35" />
    </g>
  );
}

function computeVehicleTransform(vehicle, queueIndex) {
  const dir = vehicle.direction;
  const status = vehicle.status;
  const progress = Math.min(1, Math.max(0, Number(vehicle.crossingProgress || 0)));

  // Rotation angles assume VehicleGlyph faces DOWN (+Y) when angle=0, or UP (-Y)?
  // In VehicleGlyph above, windshield is at -Y (top). So angle=0 faces NORTH (-Y / UP).
  if (dir === 'NORTH') {
    // Approaches from top, travels DOWN (+Y) on right-hand lane x=285
    const x = 285;
    const y = status === 'CROSSING' ? 225 + progress * 195 : 210 - queueIndex * 42;
    return { x, y, rotate: 180 };
  }
  if (dir === 'SOUTH') {
    // Approaches from bottom, travels UP (-Y) on right-hand lane x=355
    const x = 355;
    const y = status === 'CROSSING' ? 415 - progress * 195 : 430 + queueIndex * 42;
    return { x, y, rotate: 0 };
  }
  if (dir === 'WEST') {
    // Approaches from left, travels RIGHT (+X) on right-hand lane y=355
    const y = 355;
    const x = status === 'CROSSING' ? 225 + progress * 195 : 210 - queueIndex * 42;
    return { x, y, rotate: 90 };
  }
  // EAST: approaches from right, travels LEFT (-X) on right-hand lane y=285
  const y = 285;
  const x = status === 'CROSSING' ? 415 - progress * 195 : 430 + queueIndex * 42;
  return { x, y, rotate: -90 };
}

export default function IntersectionCanvas({
  signals,
  vehicles,
  selectedVehicleId,
  onSelectVehicle
}) {
  const signalMap = {};
  (signals || []).forEach((s) => {
    signalMap[s.direction] = s;
  });

  // Group waiting vehicles by direction to assign clean queue slot indices.
  const waitingByDir = { NORTH: [], SOUTH: [], EAST: [], WEST: [] };
  const crossingVehicles = [];

  (vehicles || []).forEach((v) => {
    if (v.status === 'WAITING') {
      if (waitingByDir[v.direction]) {
        waitingByDir[v.direction].push(v);
      }
    } else if (v.status === 'CROSSING') {
      crossingVehicles.push(v);
    }
  });

  // Sort waiting queue visuals so emergency vehicles appear near the stop line just as C++ promotes them.
  Object.keys(waitingByDir).forEach((dir) => {
    waitingByDir[dir].sort((a, b) => {
      if (a.isEmergency !== b.isEmergency) return a.isEmergency ? -1 : 1;
      return a.id - b.id;
    });
  });

  const renderList = [];
  Object.keys(waitingByDir).forEach((dir) => {
    waitingByDir[dir].slice(0, 5).forEach((v, idx) => {
      renderList.push({ vehicle: v, ...computeVehicleTransform(v, idx) });
    });
  });
  crossingVehicles.forEach((v) => {
    renderList.push({ vehicle: v, ...computeVehicleTransform(v, 0) });
  });

  return (
    <div className="bg-[#171D27] border border-[#232B3A] rounded-2xl p-4 sm:p-5 flex flex-col">
      <div className="flex items-center justify-between mb-3">
        <div className="flex items-center gap-2">
          <Compass className="w-4 h-4 text-[#529BFF]" />
          <h2 className="text-sm font-semibold text-[#F5F7FA] tracking-tight">
            Live Four-Way Intersection
          </h2>
        </div>
        <div className="flex items-center gap-3 text-[11px] text-[#929BAA]">
          <span className="flex items-center gap-1.5">
            <span className="w-2 h-2 rounded-full bg-[#529BFF]" /> Car
          </span>
          <span className="flex items-center gap-1.5">
            <span className="w-2 h-2 rounded-full bg-[#94A3B8]" /> Bike/Truck
          </span>
          <span className="flex items-center gap-1.5">
            <span className="w-2 h-2 rounded-full bg-[#F5C451]" /> Bus
          </span>
          <span className="flex items-center gap-1.5">
            <span className="w-2 h-2 rounded-full bg-[#F05252]" /> Emergency
          </span>
        </div>
      </div>

      <div className="relative w-full aspect-square max-h-[580px] mx-auto bg-[#090B10] rounded-xl border border-[#232B3A] overflow-hidden">
        <svg viewBox="0 0 640 640" className="w-full h-full select-none">
          {/* Quadrant terrain */}
          <rect x="0" y="0" width="640" height="640" fill="#0B0E14" />

          {/* Road Asphalt */}
          <rect x="250" y="0" width="140" height="640" fill="#141923" />
          <rect x="0" y="250" width="640" height="140" fill="#141923" />

          {/* Intersection Junction Box */}
          <rect x="250" y="250" width="140" height="140" fill="#181E2A" />

          {/* Road Edge Borders */}
          <line x1="250" y1="0" x2="250" y2="250" stroke="#283244" strokeWidth="2" />
          <line x1="390" y1="0" x2="390" y2="250" stroke="#283244" strokeWidth="2" />
          <line x1="250" y1="390" x2="250" y2="640" stroke="#283244" strokeWidth="2" />
          <line x1="390" y1="390" x2="390" y2="640" stroke="#283244" strokeWidth="2" />

          <line x1="0" y1="250" x2="250" y2="250" stroke="#283244" strokeWidth="2" />
          <line x1="0" y1="390" x2="250" y2="390" stroke="#283244" strokeWidth="2" />
          <line x1="390" y1="250" x2="640" y2="250" stroke="#283244" strokeWidth="2" />
          <line x1="390" y1="390" x2="640" y2="390" stroke="#283244" strokeWidth="2" />

          {/* Dashed Center Lane Markings */}
          <line x1="320" y1="0" x2="320" y2="235" stroke="#F5C451" strokeWidth="1.5" strokeDasharray="10 10" opacity="0.45" />
          <line x1="320" y1="405" x2="320" y2="640" stroke="#F5C451" strokeWidth="1.5" strokeDasharray="10 10" opacity="0.45" />
          <line x1="0" y1="320" x2="235" y2="320" stroke="#F5C451" strokeWidth="1.5" strokeDasharray="10 10" opacity="0.45" />
          <line x1="405" y1="320" x2="640" y2="320" stroke="#F5C451" strokeWidth="1.5" strokeDasharray="10 10" opacity="0.45" />

          {/* Stop Lines */}
          <line x1="252" y1="242" x2="318" y2="242" stroke="#F5F7FA" strokeWidth="3" opacity="0.7" />
          <line x1="322" y1="398" x2="388" y2="398" stroke="#F5F7FA" strokeWidth="3" opacity="0.7" />
          <line x1="242" y1="322" x2="242" y2="388" stroke="#F5F7FA" strokeWidth="3" opacity="0.7" />
          <line x1="398" y1="252" x2="398" y2="318" stroke="#F5F7FA" strokeWidth="3" opacity="0.7" />

          {/* Direction Watermarks */}
          <text x="320" y="24" textAnchor="middle" fill="#475569" fontSize="11" fontWeight="600" letterSpacing="2">
            NORTH
          </text>
          <text x="320" y="626" textAnchor="middle" fill="#475569" fontSize="11" fontWeight="600" letterSpacing="2">
            SOUTH
          </text>
          <text x="26" y="324" textAnchor="middle" fill="#475569" fontSize="11" fontWeight="600" letterSpacing="2">
            WEST
          </text>
          <text x="614" y="324" textAnchor="middle" fill="#475569" fontSize="11" fontWeight="600" letterSpacing="2">
            EAST
          </text>

          {/* Overflow queue badges if > 5 waiting */}
          {waitingByDir.NORTH.length > 5 && (
            <text x="285" y="18" textAnchor="middle" fill="#F5C451" fontSize="10" fontFamily="JetBrains Mono, monospace">
              +{waitingByDir.NORTH.length - 5} queued
            </text>
          )}
          {waitingByDir.SOUTH.length > 5 && (
            <text x="355" y="630" textAnchor="middle" fill="#F5C451" fontSize="10" fontFamily="JetBrains Mono, monospace">
              +{waitingByDir.SOUTH.length - 5} queued
            </text>
          )}
          {waitingByDir.WEST.length > 5 && (
            <text x="38" y="378" textAnchor="middle" fill="#F5C451" fontSize="10" fontFamily="JetBrains Mono, monospace">
              +{waitingByDir.WEST.length - 5}
            </text>
          )}
          {waitingByDir.EAST.length > 5 && (
            <text x="602" y="270" textAnchor="middle" fill="#F5C451" fontSize="10" fontFamily="JetBrains Mono, monospace">
              +{waitingByDir.EAST.length - 5}
            </text>
          )}

          {/* Traffic Signals at 4 approaches */}
          <TrafficLightBox x={218} y={224} direction="NORTH" signal={signalMap.NORTH} />
          <TrafficLightBox x={422} y={416} direction="SOUTH" signal={signalMap.SOUTH} />
          <TrafficLightBox x={218} y={416} direction="WEST" signal={signalMap.WEST} />
          <TrafficLightBox x={422} y={224} direction="EAST" signal={signalMap.EAST} />

          {/* Live Vehicles driven by C++ engine */}
          <AnimatePresence>
            {renderList.map(({ vehicle, x, y, rotate }) => {
              const isSelected = selectedVehicleId === vehicle.id;
              return (
                <motion.g
                  key={vehicle.id}
                  initial={{ opacity: 0, scale: 0.7, x, y }}
                  animate={{ opacity: 1, scale: isSelected ? 1.15 : 1, x, y }}
                  exit={{ opacity: 0, scale: 0.6 }}
                  transition={{ type: 'spring', stiffness: 170, damping: 22 }}
                  onClick={() => onSelectVehicle(vehicle)}
                  className="cursor-pointer"
                >
                  <g transform={`rotate(${rotate})`}>
                    {isSelected && (
                      <circle cx="0" cy="0" r="23" fill="none" stroke="#27D995" strokeWidth="1.5" strokeDasharray="3 3" />
                    )}
                    <VehicleGlyph vehicle={vehicle} />
                  </g>
                  <text
                    x="0"
                    y="-22"
                    textAnchor="middle"
                    fill={vehicle.isEmergency ? '#F05252' : '#929BAA'}
                    fontSize="9"
                    fontFamily="JetBrains Mono, monospace"
                    fontWeight="600"
                  >
                    #{vehicle.id}
                  </text>
                </motion.g>
              );
            })}
          </AnimatePresence>
        </svg>
      </div>
    </div>
  );
}
