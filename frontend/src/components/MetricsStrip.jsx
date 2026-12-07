import React from 'react';
import { motion } from 'framer-motion';
import { CarFront, Clock, CheckCircle2, Siren, Hourglass, TrafficCone } from 'lucide-react';

export default function MetricsStrip({ statistics, signals }) {
  const report = statistics?.report || {};
  const greenDirections = (signals || [])
    .filter((s) => s.state === 'GREEN')
    .map((s) => s.direction[0])
    .join('/');
  const yellowDirections = (signals || [])
    .filter((s) => s.state === 'YELLOW')
    .map((s) => s.direction[0])
    .join('/');

  const signalSummary = greenDirections
    ? `${greenDirections} GREEN`
    : yellowDirections
    ? `${yellowDirections} YELLOW`
    : 'ALL RED';

  const items = [
    {
      label: 'Total Vehicles',
      value: report.totalVehiclesCreated ?? 0,
      icon: CarFront,
      accent: 'text-[#529BFF]'
    },
    {
      label: 'Waiting in Queue',
      value: report.vehiclesWaiting ?? 0,
      icon: Hourglass,
      accent: 'text-[#F5C451]'
    },
    {
      label: 'Vehicles Crossed',
      value: report.totalVehiclesCrossed ?? 0,
      icon: CheckCircle2,
      accent: 'text-[#27D995]'
    },
    {
      label: 'Emergency Units',
      value: report.emergencyVehicleCount ?? 0,
      icon: Siren,
      accent: 'text-[#F05252]'
    },
    {
      label: 'Avg Wait Time',
      value: `${Number(statistics?.averageWaitingTime ?? 0).toFixed(2)}m`,
      icon: Clock,
      accent: 'text-[#F5F7FA]'
    },
    {
      label: 'Current Signal',
      value: signalSummary,
      icon: TrafficCone,
      accent: greenDirections
        ? 'text-[#27D995]'
        : yellowDirections
        ? 'text-[#F5C451]'
        : 'text-[#F05252]'
    }
  ];

  return (
    <section className="grid grid-cols-2 sm:grid-cols-3 lg:grid-cols-6 gap-3">
      {items.map((item) => {
        const Icon = item.icon;
        return (
          <motion.div
            key={item.label}
            layout
            className="bg-[#171D27] border border-[#232B3A] rounded-xl px-4 py-3 flex items-center justify-between"
          >
            <div>
              <p className="text-[11px] uppercase tracking-wider text-[#929BAA]">{item.label}</p>
              <motion.p
                key={String(item.value)}
                initial={{ opacity: 0.6, y: 2 }}
                animate={{ opacity: 1, y: 0 }}
                transition={{ duration: 0.2 }}
                className={`font-mono-num text-lg font-semibold mt-1 ${item.accent}`}
              >
                {item.value}
              </motion.p>
            </div>
            <Icon className={`w-4 h-4 ${item.accent} opacity-80 shrink-0`} />
          </motion.div>
        );
      })}
    </section>
  );
}
