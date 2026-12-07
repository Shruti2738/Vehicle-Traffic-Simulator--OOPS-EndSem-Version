const API_BASE = '/api';

async function apiRequest(path, options = {}) {
  const res = await fetch(`${API_BASE}${path}`, {
    headers: {
      'Content-Type': 'application/json',
      ...(options.headers || {})
    },
    ...options
  });

  let payload;
  try {
    payload = await res.json();
  } catch {
    throw new Error(`Server returned invalid JSON (HTTP ${res.status})`);
  }

  if (!res.ok || !payload.ok) {
    const message = payload?.error?.message || `Request failed with HTTP ${res.status}`;
    const code = payload?.error?.code || 'API_ERROR';
    const err = new Error(message);
    err.code = code;
    throw err;
  }

  return payload.data;
}

export const simulatorApi = {
  getState: () => apiRequest('/simulation/state'),
  getStatistics: () => apiRequest('/simulation/statistics'),
  getVehicles: () => apiRequest('/vehicles'),
  getVehicleById: (id) => apiRequest(`/vehicles/${id}`),
  addVehicle: (vehicleData) =>
    apiRequest('/vehicles', {
      method: 'POST',
      body: JSON.stringify(vehicleData)
    }),
  getSignals: () => apiRequest('/signals'),
  controlSignal: (controlData) =>
    apiRequest('/signals/control', {
      method: 'POST',
      body: JSON.stringify(controlData)
    }),
  startSimulation: () => apiRequest('/simulation/start', { method: 'POST' }),
  pauseSimulation: () => apiRequest('/simulation/pause', { method: 'POST' }),
  resumeSimulation: () => apiRequest('/simulation/resume', { method: 'POST' }),
  resetSimulation: () => apiRequest('/simulation/reset', { method: 'POST' }),
  stepSimulation: () => apiRequest('/simulation/step', { method: 'POST' }),
  setSpeed: (speedMultiplier) =>
    apiRequest('/simulation/speed', {
      method: 'POST',
      body: JSON.stringify({ speedMultiplier })
    }),
  getCurrentReport: () => apiRequest('/reports/current')
};
