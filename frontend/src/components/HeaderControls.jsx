import React from 'react';
import {
  Play,
  Pause,
  RotateCcw,
  StepForward,
  FileBarChart2,
  Sparkles,
  Siren,
  Activity
} from 'lucide-react';

export default function HeaderControls({
  running,
  stepCount,
  speedMultiplier,
  emergencyPreemptionActive,
  emergencyPreemptionDirection,
  busy,
  onStart,
  onPause,
  onResume,
  onStep,
  onReset,
  onSpeedChange,
  onOpenReport,
  onSeedTraffic
}) {
  return (
    <header className="border-b border-[#1E2635] bg-[#11151D]/90 backdrop-blur-md sticky top-0 z-30">
      <div className="max-w-[1600px] mx-auto px-4 sm:px-6 py-3.5 flex flex-col lg:flex-row lg:items-center lg:justify-between gap-3">
        <div className="flex items-center gap-3.5">
          <div className="w-10 h-10 rounded-xl bg-[#171D27] border border-[#253044] flex items-center justify-center shadow-inner">
            <Activity className="w-5 h-5 text-[#529BFF]" />
          </div>
          <div>
            <div className="flex items-center gap-2.5 flex-wrap">
              <h1 className="text-base sm:text-lg font-semibold tracking-tight text-[#F5F7FA]">
                VEHICLE TRAFFIC SIMULATOR
              </h1>
              <span
                className={`inline-flex items-center gap-1.5 px-2.5 py-0.5 rounded-full text-[11px] font-medium border ${
                  running
                    ? 'bg-[#27D995]/10 text-[#27D995] border-[#27D995]/30'
                    : 'bg-[#929BAA]/10 text-[#929BAA] border-[#929BAA]/25'
                }`}
              >
                <span
                  className={`w-1.5 h-1.5 rounded-full ${
                    running ? 'bg-[#27D995] animate-pulse' : 'bg-[#929BAA]'
                  }`}
                />
                {running ? 'RUNNING' : stepCount > 0 ? 'PAUSED' : 'READY'}
              </span>

              {emergencyPreemptionActive && (
                <span className="inline-flex items-center gap-1 px-2.5 py-0.5 rounded-full text-[11px] font-medium bg-[#F05252]/15 text-[#F05252] border border-[#F05252]/40 animate-pulse">
                  <Siren className="w-3 h-3" />
                  PREEMPTION: {emergencyPreemptionDirection}
                </span>
              )}
            </div>
            <p className="text-xs text-[#929BAA] mt-0.5">
              Intelligent Intersection Management · Live C++11 Engine
            </p>
          </div>
        </div>

        <div className="flex items-center flex-wrap gap-2">
          <div className="px-3 py-1.5 rounded-lg bg-[#171D27] border border-[#232B3A] text-xs text-[#929BAA] flex items-center gap-2">
            <span>STEP</span>
            <span className="font-mono-num text-sm font-semibold text-[#F5F7FA]">
              {stepCount}
            </span>
          </div>

          <div className="h-6 w-px bg-[#232B3A] hidden sm:block mx-0.5" />

          {!running ? (
            <button
              type="button"
              onClick={stepCount > 0 ? onResume : onStart}
              disabled={busy}
              className="inline-flex items-center gap-1.5 px-3.5 py-1.5 rounded-lg bg-[#27D995] hover:bg-[#22c586] text-[#090B10] font-medium text-xs transition cursor-pointer disabled:opacity-50"
            >
              <Play className="w-3.5 h-3.5 fill-current" />
              {stepCount > 0 ? 'Resume' : 'Start'}
            </button>
          ) : (
            <button
              type="button"
              onClick={onPause}
              disabled={busy}
              className="inline-flex items-center gap-1.5 px-3.5 py-1.5 rounded-lg bg-[#F5C451] hover:bg-[#eab63f] text-[#090B10] font-medium text-xs transition cursor-pointer disabled:opacity-50"
            >
              <Pause className="w-3.5 h-3.5 fill-current" />
              Pause
            </button>
          )}

          <button
            type="button"
            onClick={onStep}
            disabled={busy || running}
            title={running ? 'Pause simulation to step manually' : 'Advance one C++ simulation step'}
            className="inline-flex items-center gap-1.5 px-3 py-1.5 rounded-lg bg-[#171D27] hover:bg-[#1E2634] border border-[#253044] text-xs font-medium text-[#F5F7FA] transition cursor-pointer disabled:opacity-40"
          >
            <StepForward className="w-3.5 h-3.5 text-[#529BFF]" />
            Step
          </button>

          <button
            type="button"
            onClick={onReset}
            disabled={busy}
            className="inline-flex items-center gap-1.5 px-3 py-1.5 rounded-lg bg-[#171D27] hover:bg-[#1E2634] border border-[#253044] text-xs font-medium text-[#F5F7FA] transition cursor-pointer disabled:opacity-50"
          >
            <RotateCcw className="w-3.5 h-3.5 text-[#F05252]" />
            Reset
          </button>

          <div className="inline-flex items-center rounded-lg bg-[#171D27] border border-[#253044] p-0.5">
            {[1, 2, 4].map((spd) => (
              <button
                key={spd}
                type="button"
                onClick={() => onSpeedChange(spd)}
                className={`px-2.5 py-1 rounded-md text-xs font-mono-num font-medium transition cursor-pointer ${
                  speedMultiplier === spd
                    ? 'bg-[#529BFF] text-[#090B10]'
                    : 'text-[#929BAA] hover:text-[#F5F7FA]'
                }`}
              >
                {spd}x
              </button>
            ))}
          </div>

          <button
            type="button"
            onClick={onSeedTraffic}
            disabled={busy}
            className="inline-flex items-center gap-1.5 px-3 py-1.5 rounded-lg bg-[#171D27] hover:bg-[#1E2634] border border-[#253044] text-xs font-medium text-[#529BFF] transition cursor-pointer disabled:opacity-50"
          >
            <Sparkles className="w-3.5 h-3.5" />
            Seed Traffic
          </button>

          <button
            type="button"
            onClick={onOpenReport}
            className="inline-flex items-center gap-1.5 px-3 py-1.5 rounded-lg bg-[#171D27] hover:bg-[#1E2634] border border-[#253044] text-xs font-medium text-[#F5F7FA] transition cursor-pointer"
          >
            <FileBarChart2 className="w-3.5 h-3.5 text-[#27D995]" />
            Report
          </button>
        </div>
      </div>
    </header>
  );
}
