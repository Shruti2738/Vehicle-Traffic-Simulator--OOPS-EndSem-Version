const assert = require('assert');
const http = require('http');

// Start backend on ephemeral test port
process.env.PORT = '5059';
const { server, cleanup } = require('./server');

function request(method, path, body = null) {
    return new Promise((resolve, reject) => {
        const data = body ? JSON.stringify(body) : null;
        const req = http.request({
            hostname: '127.0.0.1',
            port: 5059,
            path,
            method,
            headers: data ? {
                'Content-Type': 'application/json',
                'Content-Length': Buffer.byteLength(data)
            } : {}
        }, (res) => {
            let chunks = '';
            res.on('data', (d) => { chunks += d; });
            res.on('end', () => {
                resolve({ status: res.statusCode, body: JSON.parse(chunks) });
            });
        });
        req.on('error', reject);
        if (data) req.write(data);
        req.end();
    });
}

async function runTests() {
    try {
        let r = await request('GET', '/api/simulation/state');
        assert.strictEqual(r.status, 200);
        assert.strictEqual(r.body.ok, true);
        assert.strictEqual(r.body.data.stepCount, 0);

        // Add a Car to NORTH and an EmergencyVehicle to EAST
        r = await request('POST', '/api/vehicles', {
            type: 'Car',
            direction: 'NORTH',
            speed: 50,
            fuel: 35,
            numPassengers: 3,
            fuelType: 'Electric'
        });
        assert.strictEqual(r.status, 200);
        assert.strictEqual(r.body.data.vehicle.type, 'Car');

        r = await request('POST', '/api/vehicles', {
            type: 'EmergencyVehicle',
            direction: 'EAST',
            speed: 80,
            fuel: 60,
            emergencyType: 'Ambulance',
            emergencyPriorityLevel: 5,
            emergencyActive: true
        });
        assert.strictEqual(r.status, 200);
        assert.strictEqual(r.body.data.vehicle.isEmergency, true);

        // Invalid vehicle should return 400 from C++ exception
        r = await request('POST', '/api/vehicles', { type: 'Rocket', direction: 'NORTH' });
        assert.strictEqual(r.status, 400);
        assert.strictEqual(r.body.ok, false);

        // Step simulation
        r = await request('POST', '/api/simulation/step');
        assert.strictEqual(r.status, 200);
        assert.strictEqual(r.body.data.stepCount, 1);

        // Unsafe manual signal should return 400
        await request('POST', '/api/signals/control', { manualMode: true });
        await request('POST', '/api/signals/control', { axis: 'NS' });
        r = await request('POST', '/api/signals/control', { direction: 'EAST', state: 'GREEN' });
        assert.strictEqual(r.status, 400);
        assert.strictEqual(r.body.error.code, 'INVALID_SIGNAL');

        // Report endpoint
        r = await request('GET', '/api/reports/current');
        assert.strictEqual(r.status, 200);
        assert.strictEqual(r.body.data.report.totalVehiclesCreated, 2);

        // Reset endpoint
        r = await request('POST', '/api/simulation/reset');
        assert.strictEqual(r.status, 200);
        assert.strictEqual(r.body.data.vehicles.length, 0);

        console.log('ALL BACKEND API INTEGRATION TESTS PASSED.');
        cleanup();
    } catch (err) {
        console.error('BACKEND TEST FAILED:', err);
        cleanup();
        process.exit(1);
    }
}

server.on('listening', runTests);
