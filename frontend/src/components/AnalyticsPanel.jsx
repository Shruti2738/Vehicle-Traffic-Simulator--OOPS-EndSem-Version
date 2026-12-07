import React from 'react';
import {
  ResponsiveContainer,
  BarChart,
  Bar,
  XAxis,
  YAxis,
  Tooltip,
  AreaChart,
  Area,
  CartesianGrid
} from 'recharts';
import { BarChart3 } from 'lucide-react';

const CUSTOM_TOOLTIP_STYLE = {
  backgroundColor: '#11151D',
  border: '1px solid #253044',
  borderRadius: '8px',
  fontSize: '12px',
  color: '#F5F7FA'
};

export default function AnalyticsPanel({ statistics, signals }) {
  const report = statistics?.report || {};
  const byType = report.countsByType || {};
  const crossedByDir = report.crossedByDirection || {};

  const typeData = [
    { name: 'Car', count: byType.Car ?? 0 },
    { name: 'Bike', count: byType.Bike ?? 0 },
    { name: 'Bus', count: byType.Bus ?? 0 },
    { name: 'Truck', count: byType.Truck ?? 0 },
    { name: 'Emerg', count: byType.EmergencyVehicle ?? 0 }
  ];

  const directionData = (signals || []).map((s) => ({
    name: s.direction[0],
    waiting: s.queueLength ?? 0,
    crossed: crossedByDir[s.direction] ?? 0
  }));

  const throughputData = (statistics?.throughputHistory || []).map((val, idx) => ({
    step: `T-${(statistics.throughputHistory.length - idx)}`,
    crossed: val
  }));

  return (
    <div className="bg-[#171D27] border border-[#232B3A] rounded-2xl p-4 sm:p-5 space-y-4">
      <div className="flex items-center justify-between">
        <div className="flex items-center gap-2">
          <BarChart3 className="w-4 h-4 text-[#27D995]" />
          <h2 className="text-sm font-semibold text-[#F5F7FA] tracking-tight">
            Traffic Analytics
          </h2>
        </div>
        <div className="flex items-center gap-4 text-[11px] font-mono-num text-[#929BAA]">
          <span>
            Max Queue: <strong className="text-[#F5F7FA]">{report.maxQueueLength ?? 0}</strong>
          </span>
          <span>
            Emergency Crossed:{' '}
            <strong className="text-[#F05252]">
              {report.emergencyCrossedCount ?? 0}/{report.emergencyVehicleCount ?? 0}
            </strong>
          </span>
        </div>
      </div>

      <div className="grid grid-cols-1 md:grid-cols-3 gap-4">
        <div className="bg-[#11151D] border border-[#232B3A] rounded-xl p-3">
          <p className="text-[11px] text-[#929BAA] mb-2">Vehicles by Type</p>
          <div className="h-44">
            <ResponsiveContainer width="100%" height="100%">
              <BarChart data={typeData} margin={{ top: 5, right: 8, left: -24, bottom: 0 }}>
                <CartesianGrid strokeDasharray="3 3" stroke="#1E2635" vertical={false} />
                <XAxis dataKey="name" tick={{ fill: '#929BAA', fontSize: 11 }} axisLine={false} tickLine={false} />
                <YAxis allowDecimals={false} tick={{ fill: '#929BAA', fontSize: 11 }} axisLine={false} tickLine={false} />
                <Tooltip contentStyle={CUSTOM_TOOLTIP_STYLE} />
                <Bar dataKey="count" fill="#529BFF" radius={[4, 4, 0, 0]} />
              </BarChart>
            </ResponsiveContainer>
          </div>
        </div>

        <div className="bg-[#11151D] border border-[#232B3A] rounded-xl p-3">
          <p className="text-[11px] text-[#929BAA] mb-2">Direction Flow (Crossed vs Queue)</p>
          <div className="h-44">
            <ResponsiveContainer width="100%" height="100%">
              <BarChart data={directionData} margin={{ top: 5, right: 8, left: -24, bottom: 0 }}>
                <CartesianGrid strokeDasharray="3 3" stroke="#1E2635" vertical={false} />
                <XAxis dataKey="name" tick={{ fill: '#929BAA', fontSize: 11 }} axisLine={false} tickLine={false} />
                <YAxis allowDecimals={false} tick={{ fill: '#929BAA', fontSize: 11 }} axisLine={false} tickLine={false} />
                <Tooltip contentStyle={CUSTOM_TOOLTIP_STYLE} />
                <Bar dataKey="crossed" name="Crossed" fill="#27D995" radius={[4, 4, 0, 0]} />
                <Bar dataKey="waiting" name="Waiting" fill="#F5C451" radius={[4, 4, 0, 0]} />
              </BarChart>
            </ResponsiveContainer>
          </div>
        </div>

        <div className="bg-[#11151D] border border-[#232B3A] rounded-xl p-3">
          <p className="text-[11px] text-[#929BAA] mb-2">Throughput per Step</p>
          <div className="h-44">
            <ResponsiveContainer width="100%" height="100%">
              <AreaChart
                data={throughputData.length > 0 ? throughputData : [{ step: '0', crossed: 0 }]}
                margin={{ top: 5, right: 8, left: -24, bottom: 0 }}
              >
                <CartesianGrid strokeDasharray="3 3" stroke="#1E2635" vertical={false} />
                <XAxis dataKey="step" tick={{ fill: '#929BAA', fontSize: 10 }} axisLine={false} tickLine={false} />
                <YAxis allowDecimals={false} tick={{ fill: '#929BAA', fontSize: 11 }} axisLine={false} tickLine={false} />
                <Tooltip contentStyle={CUSTOM_TOOLTIP_STYLE} />
                <Area
                  type="monotone"
                  dataKey="crossed"
                  stroke="#27D995"
                  fill="#27D995"
                  fillOpacity={0.18}
                  strokeWidth={2}
                />
              </AreaChart>
            </ResponsiveContainer>
          </div>
        </div>
      </div>
    </div>
  );
}
