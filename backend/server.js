const express = require('express');
const cors = require('cors');
const path = require('path');
const fs = require('fs');
const { spawn, execFileSync } = require('child_process');
const readline = require('readline');

const PORT = process.env.PORT || 5000;
const ROOT_DIR = path.resolve(__dirname, '..');
const ENGINE_EXE = path.join(ROOT_DIR, 'EndSem', 'build', process.platform === 'win32' ? 'traffic_engine.exe' : 'traffic_engine');

function ensureEngineBuilt() {
    if (fs.existsSync(ENGINE_EXE)) {
        return;
    }
    const buildDir = path.dirname(ENGINE_EXE);
    fs.mkdirSync(buildDir, { recursive: true });
    const srcDir = path.join(ROOT_DIR, 'EndSem', 'src');
    const incDir = path.join(ROOT_DIR, 'EndSem', 'include');
    const cppFiles = [
        'TrafficTypes.cpp',
        'SimulationException.cpp',
        'StreamUtils.cpp',
        'InheritanceDemos.cpp',
        'Vehicle.cpp',
        'Car.cpp',
        'Bike.cpp',
        'Bus.cpp',
        'Truck.cpp',
        'EmergencyVehicle.cpp',
        'VehicleFactory.cpp',
        'TrafficSignal.cpp',
        'Intersection.cpp',
        'TrafficReport.cpp',
        'TrafficSimulator.cpp',
        'main.cpp'
    ].map((f) => path.join(srcDir, f));

    const args = ['-std=c++11', '-Wall', '-Wextra', '-pedantic'];
    if (process.platform === 'win32') {
        args.push('-static');
    }
    args.push(`-I${incDir}`, ...cppFiles, '-o', ENGINE_EXE);

    console.log('[Backend] Compiling C++ EndSem engine...');
    execFileSync('g++', args, { stdio: 'inherit' });
    console.log('[Backend] C++ engine compiled at:', ENGINE_EXE);
}

class CppEngineBridge {
    constructor(executablePath) {
        this.executablePath = executablePath;
        this.proc = null;
        this.rl = null;
        this.queue = Promise.resolve();
        this.pendingResolve = null;
        this.pendingReject = null;
        this.startProcess();
    }

    startProcess() {
        this.proc = spawn(this.executablePath, ['--bridge'], {
            stdio: ['pipe', 'pipe', 'pipe']
        });

        this.rl = readline.createInterface({
            input: this.proc.stdout,
            crlfDelay: Infinity
        });

        this.rl.on('line', (line) => {
            if (!line.trim()) return;
            if (this.pendingResolve) {
                const resolve = this.pendingResolve;
                const reject = this.pendingReject;
                this.pendingResolve = null;
                this.pendingReject = null;
                try {
                    const parsed = JSON.parse(line);
                    resolve(parsed);
                } catch (err) {
                    reject(new Error(`Invalid JSON from C++ engine: ${err.message} | raw=${line}`));
                }
            }
        });

        this.proc.stderr.on('data', (chunk) => {
            const text = chunk.toString().trim();
            if (text) {
                console.error(`[C++ Engine stderr] ${text}`);
            }
        });

        this.proc.on('exit', (code, signal) => {
            console.error(`[C++ Engine] exited with code=${code} signal=${signal}`);
            if (this.pendingReject) {
                const reject = this.pendingReject;
                this.pendingResolve = null;
                this.pendingReject = null;
                reject(new Error(`C++ engine process exited unexpectedly (code=${code})`));
            }
            this.proc = null;
        });
    }

    sendCommand(payload) {
        this.queue = this.queue.then(() => new Promise((resolve, reject) => {
            if (!this.proc || this.proc.killed) {
                try {
                    this.startProcess();
                } catch (err) {
                    reject(err);
                    return;
                }
            }
            this.pendingResolve = resolve;
            this.pendingReject = reject;
            const serialized = JSON.stringify(payload) + '\n';
            this.proc.stdin.write(serialized, (err) => {
                if (err && this.pendingReject) {
                    const rej = this.pendingReject;
                    this.pendingResolve = null;
                    this.pendingReject = null;
                    rej(err);
                }
            });
        }));
        return this.queue;
    }

    shutdown() {
        if (this.rl) {
            this.rl.close();
        }
        if (this.proc && !this.proc.killed) {
            this.proc.kill();
        }
    }
}

ensureEngineBuilt();
const engine = new CppEngineBridge(ENGINE_EXE);

const app = express();
app.use(cors());
app.use(express.json());

// Auto-step timer driven by the C++ engine's running/speedMultiplier state (zero duplicated simulation logic in JS).
let autoTimer = null;
let lastSpeedMultiplier = 1;
let isAutoRunning = false;

function syncAutoLoopFromState(state) {
    if (!state || typeof state.running !== 'boolean') return;
    const shouldRun = state.running;
    const speed = state.speedMultiplier || 1;
    const intervalMs = Math.max(200, Math.round(1000 / speed));

    if (!shouldRun) {
        if (autoTimer) {
            clearInterval(autoTimer);
            autoTimer = null;
        }
        isAutoRunning = false;
        return;
    }

    if (!isAutoRunning || lastSpeedMultiplier !== speed) {
        if (autoTimer) {
            clearInterval(autoTimer);
        }
        isAutoRunning = true;
        lastSpeedMultiplier = speed;
        autoTimer = setInterval(async () => {
            try {
                const res = await engine.sendCommand({ cmd: 'STEP' });
                if (res && res.ok && res.data) {
                    syncAutoLoopFromState(res.data);
                }
            } catch (err) {
                console.error('[AutoLoop] Step error:', err.message);
            }
        }, intervalMs);
    }
}

async function forwardToEngine(req, res, payload, syncState = false) {
    try {
        const result = await engine.sendCommand(payload);
        if (!result.ok) {
            const errObj = result.error || { code: 'ENGINE_ERROR', message: 'Unknown C++ engine error' };
            return res.status(400).json({ ok: false, error: errObj });
        }
        if (syncState) {
            const stateCandidate = result.data && result.data.state ? result.data.state : result.data;
            syncAutoLoopFromState(stateCandidate);
        }
        return res.json({ ok: true, data: result.data });
    } catch (err) {
        console.error('[Backend Error]', err.message);
        return res.status(500).json({
            ok: false,
            error: { code: 'BRIDGE_ERROR', message: err.message }
        });
    }
}

app.get('/api/health', (req, res) => {
    res.json({ ok: true, status: 'healthy', enginePath: ENGINE_EXE });
});

app.get('/api/simulation/state', (req, res) => {
    forwardToEngine(req, res, { cmd: 'GET_STATE' }, true);
});

app.get('/api/simulation/statistics', (req, res) => {
    forwardToEngine(req, res, { cmd: 'GET_STATISTICS' });
});

app.get('/api/vehicles', (req, res) => {
    forwardToEngine(req, res, { cmd: 'GET_VEHICLES' });
});

app.get('/api/vehicles/:id', (req, res) => {
    const id = Number(req.params.id);
    if (!Number.isInteger(id) || id <= 0) {
        return res.status(400).json({
            ok: false,
            error: { code: 'INVALID_ID', message: 'Vehicle ID must be a positive integer.' }
        });
    }
    return forwardToEngine(req, res, { cmd: 'GET_VEHICLE', id });
});

app.post('/api/vehicles', (req, res) => {
    const body = req.body || {};
    if (!body.type || typeof body.type !== 'string') {
        return res.status(400).json({
            ok: false,
            error: { code: 'INVALID_INPUT', message: 'Vehicle type is required.' }
        });
    }
    const payload = {
        cmd: 'ADD_VEHICLE',
        type: body.type,
        direction: body.direction || 'NORTH'
    };
    const optionalFields = [
        'speed', 'fuel', 'numPassengers', 'fuelType',
        'engineCapacityCC', 'passengerCapacity', 'loadCapacityTons',
        'emergencyType', 'emergencyPriorityLevel', 'emergencyActive'
    ];
    for (const key of optionalFields) {
        if (body[key] !== undefined && body[key] !== null && body[key] !== '') {
            payload[key] = body[key];
        }
    }
    return forwardToEngine(req, res, payload, true);
});

app.get('/api/signals', (req, res) => {
    forwardToEngine(req, res, { cmd: 'GET_SIGNALS' });
});

app.post('/api/signals/control', (req, res) => {
    const body = req.body || {};
    const payload = { cmd: 'CONTROL_SIGNAL' };
    const allowed = ['manualMode', 'axis', 'direction', 'state', 'greenDuration', 'yellowDuration', 'redDuration'];
    let hasParam = false;
    for (const key of allowed) {
        if (body[key] !== undefined && body[key] !== null && body[key] !== '') {
            payload[key] = body[key];
            hasParam = true;
        }
    }
    if (!hasParam) {
        return res.status(400).json({
            ok: false,
            error: { code: 'INVALID_INPUT', message: 'Provide manualMode, axis, direction/state, or signal durations.' }
        });
    }
    return forwardToEngine(req, res, payload, true);
});

app.post('/api/simulation/start', (req, res) => {
    forwardToEngine(req, res, { cmd: 'START' }, true);
});

app.post('/api/simulation/pause', (req, res) => {
    forwardToEngine(req, res, { cmd: 'PAUSE' }, true);
});

app.post('/api/simulation/resume', (req, res) => {
    forwardToEngine(req, res, { cmd: 'RESUME' }, true);
});

app.post('/api/simulation/reset', (req, res) => {
    forwardToEngine(req, res, { cmd: 'RESET' }, true);
});

app.post('/api/simulation/step', (req, res) => {
    forwardToEngine(req, res, { cmd: 'STEP' }, true);
});

app.post('/api/simulation/speed', (req, res) => {
    const speedMultiplier = Number((req.body || {}).speedMultiplier);
    if (![1, 2, 4].includes(speedMultiplier)) {
        return res.status(400).json({
            ok: false,
            error: { code: 'INVALID_SPEED', message: 'speedMultiplier must be 1, 2, or 4.' }
        });
    }
    return forwardToEngine(req, res, { cmd: 'SET_SPEED', speedMultiplier }, true);
});

app.get('/api/reports/current', (req, res) => {
    forwardToEngine(req, res, { cmd: 'GET_REPORT' });
});

const FRONTEND_DIST = path.join(ROOT_DIR, 'frontend', 'dist');
if (fs.existsSync(FRONTEND_DIST)) {
    app.use(express.static(FRONTEND_DIST));
    app.get('*', (req, res, next) => {
        if (req.path.startsWith('/api')) return next();
        res.sendFile(path.join(FRONTEND_DIST, 'index.html'));
    });
}

const server = app.listen(PORT, () => {
    console.log(`[Backend] Express API listening on http://localhost:${PORT}`);
});

function cleanup() {
    if (autoTimer) clearInterval(autoTimer);
    engine.shutdown();
    server.close(() => process.exit(0));
}

process.on('SIGINT', cleanup);
process.on('SIGTERM', cleanup);

module.exports = { app, engine, server, cleanup };
