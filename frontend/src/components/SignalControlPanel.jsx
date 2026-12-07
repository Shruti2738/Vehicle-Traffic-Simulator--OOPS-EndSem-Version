import React, { useState } from 'react';
import { TrafficCone, ShieldAlert, ToggleLeft, ToggleRight } from 'lucide-react';

const STATE_STYLES = {
  GREEN: 'bg-[#27D995]/15 text-[#27D995] border-[#27D995]/30',
  YELLOW: 'bg-[#F5C451]/15 text-[#F5C451] border-[#F5C451]/30',
  RED: 'bg-[#F05252]/15 text-[#F05252] border-[#F05252]/30'
};

export default function SignalControlPanel({
  signals,
  vehicles,
  manualMode,
  onControlSignal
}) {
  const [errorMsg, setErrorMsg] = useState(null);

  const handleAction = async (payload) => {
    setErrorMsg(null);
    try {
      await onControlSignal(payload);
    } catch (err) {
      setErrorMsg(err.message);
    }
  };

  const waitingByDir = { NORTH: [], SOUTH: [], EAST: [], WEST: [] };
  (vehicles || []).forEach((v) => {
    if (v.status === 'WAITING' && waitingByDir[v.direction]) {
      waitingByDir[v.direction].push(v.id);
    }
  });

  return (
    <div className="bg-[#171D27] border border-[#232B3A] rounded-2xl p-4 sm:p-5">
      <div className="flex items-center justify-between gap-2 mb-3">
        <div className="flex items-center gap-2">
          <TrafficCone className="w-4 h-4 text-[#F5C451]" />
          <h2 className="text-sm font-semibold text-[#F5F7FA] tracking-tight">
            Traffic Signal Control
          </h2>
        </div>
        <button
          type="button"
          onClick={() => handleAction({ manualMode: !manualMode })}
          className={`inline-flex items-center gap-1.5 px-2.5 py-1 rounded-lg text-[11px] font-medium border transition cursor-pointer ${
            manualMode
              ? 'bg-[#F5C451]/15 text-[#F5C451] border-[#F5C451]/35'
              : 'bg-[#11151D] text-[#929BAA] border-[#253044] hover:text-[#F5F7FA]'
          }`}
        >
          {manualMode ? <ToggleRight className="w-4 h-4" /> : <ToggleLeft className="w-4 h-4" />}
          {manualMode ? 'Manual Mode' : 'Auto Cycle'}
        </button>
      </div>

      {manualMode && (
        <div className="flex items-center gap-2 mb-3">
          <button
            type="button"
            onClick={() => handleAction({ axis: 'NS' })}
            className="flex-1 py-1.5 rounded-lg bg-[#11151D] hover:bg-[#1E2634] border border-[#253044] text-[11px] font-medium text-[#27D995] transition cursor-pointer"
          >
            Safe Switch: N/S Green
          </button>
          <button
            type="button"
            onClick={() => handleAction({ axis: 'EW' })}
            className="flex-1 py-1.5 rounded-lg bg-[#11151D] hover:bg-[#1E2634] border border-[#253044] text-[11px] font-medium text-[#27D995] transition cursor-pointer"
          >
            Safe Switch: E/W Green
          </button>
        </div>
      )}

      {errorMsg && (
        <div className="mb-3 flex items-start gap-2 rounded-lg bg-[#F05252]/10 border border-[#F05252]/30 px-3 py-2 text-xs text-[#F05252]">
          <ShieldAlert className="w-4 h-4 shrink-0 mt-0.5" />
          <span>{errorMsg}</span>
        </div>
      )}

      <div className="grid grid-cols-1 sm:grid-cols-2 gap-2.5">
        {(signals || []).map((sig) => {
          const waitingIds = waitingByDir[sig.direction] || [];
          return (
            <div
              key={sig.direction}
              className="bg-[#11151D] border border-[#232B3A] rounded-xl p-3 flex flex-col justify-between gap-2"
            >
              <div className="flex items-center justify-between">
                <div>
                  <p className="text-xs font-semibold text-[#F5F7FA]">{sig.direction}</p>
                  <p className="text-[11px] text-[#929BAA] font-mono-num">
                    Dur: {sig.duration}s · Rem: {sig.remaining}s
                  </p>
                </div>
                <span
                  className={`px-2 py-0.5 rounded-md text-[11px] font-mono-num font-semibold border ${
                    STATE_STYLES[sig.state] || STATE_STYLES.RED
                  }`}
                >
                  {sig.state}
                </span>
              </div>

              <div className="flex items-center justify-between text-[11px] text-[#929BAA]">
                <span>Queue: <strong className="font-mono-num text-[#F5F7FA]">{sig.queueLength}</strong></span>
                <span className="font-mono-num truncate max-w-[115px]">
                  {waitingIds.length > 0 ? waitingIds.map((id) => `#${id}`).join(', ') : 'Empty'}
                </span>
              </div>

              {manualMode && (
                <div className="grid grid-cols-3 gap-1 pt-1 border-t border-[#1E2635]">
                  {['RED', 'YELLOW', 'GREEN'].map((targetState) => (
                    <button
                      key={targetState}
                      type="button"
                      onClick={() => handleAction({ direction: sig.direction, state: targetState })}
                      className={`py-1 rounded text-[10px] font-mono-num font-medium border transition cursor-pointer ${
                        sig.state === targetState
                          ? STATE_STYLES[targetState]
                          : 'bg-[#171D27] text-[#929BAA] border-[#253044] hover:text-[#F5F7FA]'
                      }`}
                    >
                      {targetState[0]}
                    </button>
                  ))}
                </div>
              )}
            </div>
          );
        })}
      </div>
    </div>
  );
}
