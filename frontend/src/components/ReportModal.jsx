import React from 'react';
import { X, FileBarChart2 } from 'lucide-react';

export default function ReportModal({ open, reportData, onClose }) {
  if (!open || !reportData) return null;
  const r = reportData.report || {};

  return (
    <div className="fixed inset-0 z-50 flex items-center justify-center bg-black/70 backdrop-blur-sm p-4">
      <div className="bg-[#171D27] border border-[#253044] rounded-2xl max-w-2xl w-full p-5 sm:p-6 shadow-2xl space-y-4">
        <div className="flex items-center justify-between border-b border-[#232B3A] pb-3">
          <div className="flex items-center gap-2">
            <FileBarChart2 className="w-5 h-5 text-[#27D995]" />
            <div>
              <h3 className="text-base font-semibold text-[#F5F7FA]">
                C++ TrafficReport Summary
              </h3>
              <p className="text-[11px] text-[#929BAA]">
                Generated in memory by EndSem::TrafficReport &amp; TrafficAnalyticsInspector
              </p>
            </div>
          </div>
          <button
            type="button"
            onClick={onClose}
            className="p-1.5 rounded-lg hover:bg-[#11151D] text-[#929BAA] hover:text-[#F5F7FA] cursor-pointer"
          >
            <X className="w-4 h-4" />
          </button>
        </div>

        <div className="grid grid-cols-2 sm:grid-cols-4 gap-3 text-xs font-mono-num">
          <div className="bg-[#11151D] border border-[#232B3A] rounded-xl p-3">
            <span className="text-[#929BAA] block text-[11px]">Created</span>
            <span className="text-lg font-semibold text-[#529BFF]">{r.totalVehiclesCreated ?? 0}</span>
          </div>
          <div className="bg-[#11151D] border border-[#232B3A] rounded-xl p-3">
            <span className="text-[#929BAA] block text-[11px]">Crossed</span>
            <span className="text-lg font-semibold text-[#27D995]">{r.totalVehiclesCrossed ?? 0}</span>
          </div>
          <div className="bg-[#11151D] border border-[#232B3A] rounded-xl p-3">
            <span className="text-[#929BAA] block text-[11px]">Avg Wait</span>
            <span className="text-lg font-semibold text-[#F5C451]">
              {Number(r.averageWaitingTime ?? 0).toFixed(2)}m
            </span>
          </div>
          <div className="bg-[#11151D] border border-[#232B3A] rounded-xl p-3">
            <span className="text-[#929BAA] block text-[11px]">Max Queue</span>
            <span className="text-lg font-semibold text-[#F5F7FA]">{r.maxQueueLength ?? 0}</span>
          </div>
        </div>

        <div className="grid grid-cols-1 sm:grid-cols-2 gap-3 text-xs">
          <div className="bg-[#11151D] border border-[#232B3A] rounded-xl p-3.5">
            <p className="text-[#929BAA] font-medium mb-2">Counts by Vehicle Type</p>
            <div className="space-y-1 font-mono-num">
              {Object.entries(r.countsByType || {}).map(([k, v]) => (
                <div key={k} className="flex justify-between">
                  <span className="text-[#929BAA]">{k}</span>
                  <span className="text-[#F5F7FA]">{v}</span>
                </div>
              ))}
            </div>
          </div>

          <div className="bg-[#11151D] border border-[#232B3A] rounded-xl p-3.5">
            <p className="text-[#929BAA] font-medium mb-2">Signal Green Steps &amp; Crossed</p>
            <div className="space-y-1 font-mono-num">
              {Object.entries(r.signalGreenSteps || {}).map(([dir, green]) => (
                <div key={dir} className="flex justify-between">
                  <span className="text-[#929BAA]">{dir}</span>
                  <span className="text-[#F5F7FA]">
                    {green} green · {(r.crossedByDirection || {})[dir] ?? 0} crossed
                  </span>
                </div>
              ))}
            </div>
          </div>
        </div>

        {reportData.inspectorSummary && (
          <div className="bg-[#090B10] border border-[#232B3A] rounded-xl p-3 text-[11px] font-mono-num text-[#929BAA]">
            Friend Inspector: <span className="text-[#F5F7FA]">{reportData.inspectorSummary}</span>
          </div>
        )}
      </div>
    </div>
  );
}
