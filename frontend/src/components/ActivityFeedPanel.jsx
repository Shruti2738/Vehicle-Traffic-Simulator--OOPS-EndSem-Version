import React from 'react';
import { Terminal } from 'lucide-react';

const CATEGORY_COLORS = {
  SYSTEM: 'text-[#929BAA] bg-[#929BAA]/10 border-[#929BAA]/20',
  VEHICLE: 'text-[#529BFF] bg-[#529BFF]/10 border-[#529BFF]/25',
  SIGNAL: 'text-[#F5C451] bg-[#F5C451]/10 border-[#F5C451]/25',
  FLOW: 'text-[#529BFF] bg-[#529BFF]/10 border-[#529BFF]/25',
  CROSSED: 'text-[#27D995] bg-[#27D995]/10 border-[#27D995]/25',
  EMERGENCY: 'text-[#F05252] bg-[#F05252]/15 border-[#F05252]/30',
  ERROR: 'text-[#F05252] bg-[#F05252]/15 border-[#F05252]/30'
};

export default function ActivityFeedPanel({ events }) {
  const reversed = [...(events || [])].reverse();

  return (
    <div className="bg-[#171D27] border border-[#232B3A] rounded-2xl p-4 sm:p-5 flex flex-col">
      <div className="flex items-center justify-between mb-3">
        <div className="flex items-center gap-2">
          <Terminal className="w-4 h-4 text-[#529BFF]" />
          <h2 className="text-sm font-semibold text-[#F5F7FA] tracking-tight">
            Simulation Activity
          </h2>
        </div>
        <span className="text-[11px] font-mono-num text-[#929BAA]">In-Memory Log</span>
      </div>

      <div className="space-y-2 max-h-[260px] overflow-y-auto pr-1">
        {reversed.length === 0 ? (
          <p className="text-xs text-[#929BAA] py-6 text-center">No simulation events yet.</p>
        ) : (
          reversed.map((ev, idx) => (
            <div
              key={`${ev.step}-${ev.category}-${idx}`}
              className="flex items-start gap-2.5 bg-[#11151D] border border-[#202838] rounded-lg px-3 py-2 text-xs"
            >
              <span className="font-mono-num text-[10px] text-[#929BAA] pt-0.5 shrink-0">
                S{ev.step}
              </span>
              <span
                className={`px-1.5 py-0.5 rounded text-[10px] font-mono-num border shrink-0 ${
                  CATEGORY_COLORS[ev.category] || CATEGORY_COLORS.SYSTEM
                }`}
              >
                {ev.category}
              </span>
              <span className="text-[#F5F7FA]/90 leading-snug">{ev.message}</span>
            </div>
          ))
        )}
      </div>
    </div>
  );
}
