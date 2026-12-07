<div align="center">

# VEHICLE TRAFFIC SIMULATOR

### Intelligent Intersection Management — MidSem & Full OOP EndSem Edition

A modular C++11 Object-Oriented Programming traffic simulation engine paired with an Express REST bridge and an interactive React control-center dashboard.

</div>

---

## 1. Project Overview

The **Vehicle Traffic Simulator** models four-way urban intersection management using C++ Object-Oriented Programming principles. It preserves the original **MidSem** console project untouched while upgrading the architecture into a full **EndSem** simulation engine featuring polymorphic vehicles, four-way signal safety invariants, emergency preemption, generic STL/template utilities, exception handling, an Express REST API bridge, and a real-time React visualization.

---

## 2. MidSem vs EndSem Version Distinction

| Aspect | MidSem (`MidSem/`) | EndSem (`EndSem/` + `backend/` + `frontend/`) |
|:--|:--|:--|
| Scope | Single-signal, console-only simulation | 4-way (`NORTH`/`SOUTH`/`EAST`/`WEST`) intelligent intersection |
| Vehicle Model | Single `Vehicle` class | Polymorphic hierarchy: `Vehicle` base + `Car`, `Bike`, `Bus`, `Truck`, `EmergencyVehicle` |
| Signals | 1 `TrafficSignal` (`RED`/`GREEN`) | 4 `TrafficSignal` instances (`RED`/`YELLOW`/`GREEN`), durations, auto-cycling, manual safety checks, emergency preemption |
| Memory | Stack objects in `test_drive.cpp` | Factory-allocated derived `Vehicle*` objects with clear ownership & virtual destructors |
| Generic Programming | None | `TrafficQueue<T>`, `TrafficLogger<T>`, and 5 function templates |
| Error Handling | Basic console I/O | Custom `SimulationException` hierarchy, multiple `catch` blocks, rethrowing (`throw;`) |
| Interface | Interactive `std::cin` / `std::cout` | Dual-mode C++ binary (`--cli` console + `--bridge` JSON), Express REST API, React + SVG dashboard |

> **MidSem Preservation Guarantee:** Every original MidSem source file (`Vehicle`, `TrafficSignal`, `Intersection`, `TrafficSimulator`, `TrafficReport`, and `test_drive.cpp`) is preserved intact under [`MidSem/`](MidSem/) and compiles and runs independently.

---

## 3. Features

- **Polymorphic Vehicle Fleet**: `Car`, `Bike`, `Bus`, `Truck`, and `EmergencyVehicle` with distinct speeds, fuel consumption, crossing times, and priority levels.
- **4-Way Intersection & Safety Invariant**: Independent North, South, East, and West queues (`TrafficQueue<Vehicle*>`) and signals (`TrafficSignal`) that forbid conflicting perpendicular `GREEN`/`YELLOW` states.
- **Emergency Vehicle Preemption**: Active emergency vehicles automatically receive queue priority and safely transition perpendicular signals through `YELLOW` clearance before receiving `GREEN`.
- **Dual-Mode C++ Engine**: Run directly in interactive terminal mode (`--cli`) or as the live simulation backend via JSON-lines (`--bridge`).
- **Real-Time Control Center UI**: Interactive top-down SVG intersection animated directly from C++ simulation state, live vehicle inspector, manual signal overrides, Recharts analytics, in-memory `TrafficReport` viewer, and bounded activity feed.
- **Strict Stream & Memory Discipline**: Zero file I/O (`<fstream>` not used), zero stream manipulators (`<iomanip>` not used), and verified zero-leak dynamic cleanup.

---

## 4. OOP & Syllabus Concepts Demonstrated

| Syllabus Concept | Where Implemented | How Demonstrated |
|:--|:--|:--|
| **Classes & Objects** | `EndSem/include/*.h`, `MidSem/*.h` | `Vehicle`, `Car`, `Bike`, `Bus`, `Truck`, `EmergencyVehicle`, `TrafficSignal`, `Intersection`, `TrafficSimulator`, `TrafficReport` |
| **Encapsulation** | All classes | Private/protected state with validated getters/setters (`TrafficSignal::setDurations`, `Vehicle` constructors) |
| **Abstraction** | Header/implementation split + virtual interface | `.h` interfaces separated from `.cpp` logic; `Vehicle` exposes uniform polymorphic contract |
| **Constructors & Destructors** | `Vehicle.cpp`, `Car.cpp`, ..., `TrafficSimulator.cpp` | Base/derived construction validation, `virtual ~Vehicle()`, and `~TrafficSimulator()` cleanup |
| **`this` Pointer** | `EndSem/src/Vehicle.cpp` | Disambiguates members in constructors, chained mutators (`setDirection`, `setStatus`), and self-comparison in `operator==` |
| **Composition** | `TrafficSimulator.h`, `Intersection.h` | `TrafficSimulator` owns `Intersection`, `TrafficLogger`, `MonitoredFleetAudit`; `Intersection` composes 4 `TrafficSignal`s & 4 `TrafficQueue`s |
| **Static Members** | `Vehicle.h` / `Vehicle.cpp` | `nextId`, `totalCreated`, `activeCount`, `getTotalCreated()`, `getActiveCount()` |
| **Public Inheritance** | `Car.h`, `Bike.h`, `Bus.h`, `Truck.h`, `EmergencyVehicle.h` | All 5 vehicle subclasses inherit publicly from `Vehicle`; exceptions inherit publicly from `SimulationException` |
| **Protected Inheritance** | `EndSem/include/InheritanceDemos.h` | `ProtectedSignalUnit : protected SignalHardwareBase` hides raw hardware methods externally while keeping them accessible to `IntersectionDiagnosticMonitor` |
| **Private Inheritance** | `EndSem/include/InheritanceDemos.h` | `MonitoredFleetAudit : private TrafficLogger<std::string>` implements append-only auditing in terms of `TrafficLogger` |
| **Protected Members** | `EndSem/include/Vehicle.h`, `InheritanceDemos.h` | `id`, `speed`, `fuel`, `priority`, `waitingTime`, `direction`, `status`, `crossingProgress` accessed directly by derived classes |
| **Virtual Functions & Dynamic Binding** | `Vehicle.h` & derived classes | `displayDetails()`, `getPriority()`, `calculateCrossingTime()`, `move()`, `isEmergency()`, `toJson()` dispatched via `Vehicle*` |
| **Static Binding** | `Vehicle.h` / `Car.h` / etc. | Non-virtual `getStaticBindingLabel()` resolves by pointer type (`Vehicle*`) rather than runtime object type |
| **Virtual Destructor** | `Vehicle::~Vehicle()` | Deleting derived objects through `Vehicle*` invokes derived destructor before `Vehicle::~Vehicle()` |
| **Dynamic Memory Management** | `VehicleFactory.cpp`, `TrafficSimulator.cpp` | `VehicleFactory::createVehicle()` allocates with `new`; `TrafficSimulator` owns pointers in `ownedVehicles` and deletes them in `reset()` and `~TrafficSimulator()` |
| **Class Templates** | `TrafficQueue.h`, `TrafficLogger.h` | Generic `TrafficQueue<T>` (used for `Vehicle*` lanes) and bounded in-memory `TrafficLogger<T>` (used for `SimulationEvent` & `SignalLogEntry`) |
| **Function Templates** | `TrafficAlgorithms.h` | `findMaxValue<T>`, `countMatching<T, Pred>`, `calculateAverage<T>`, `displayCollection<T>`, `areEqual<T>` |
| **Friend Functions** | `Vehicle.h`, `TrafficReport.h` | `operator<<`, `printTrafficReport(const Vehicle&)`, `compareVehiclesByPriority(const Vehicle&, const Vehicle&)` |
| **Friend Classes** | `TrafficSimulator.h` | `TrafficAnalyticsInspector` inspects private simulator pointer counts and diagnostics |
| **Operator Overloading** | `Vehicle.h`, `TrafficReport.h`, `TrafficSimulator.h` | `Vehicle::operator==`, `Vehicle::operator<`, `operator<<`, `TrafficReport::operator+`, `TrafficSimulator::operator()()` and `operator()(Vehicle&)` |
| **Exception Handling** | `SimulationException.h`, `Intersection.cpp`, `TrafficSimulator.cpp` | Custom exceptions (`InvalidVehicleException`, `InvalidSignalException`, `EmptyQueueException`, `InvalidDirectionException`), multiple `catch` blocks, rethrowing (`throw;`), `noexcept` |
| **Streams & State Checks** | `StreamUtils.h` / `StreamUtils.cpp`, `main.cpp` | `std::cin`, `std::cout`, `std::cerr` with `good()`, `fail()`, `eof()`, and stream recovery (no `<fstream>`, no `<iomanip>`) |
| **STL Containers & Algorithms** | `TrafficSimulator.cpp`, `Intersection.cpp` | `vector`, `queue`, `deque`, `map`, `unordered_map`, `string`, `sort`, `max_element`, `for_each`, `count_if` |

---

## 5. Class Hierarchy & Architecture

### Vehicle & Exception Hierarchies

```text
Vehicle (Base)
├── Car
├── Bike
├── Bus
├── Truck
└── EmergencyVehicle

std::runtime_error
└── SimulationException
    ├── InvalidVehicleException
    ├── InvalidSignalException
    ├── EmptyQueueException
    └── InvalidDirectionException

SignalHardwareBase
└── (protected) ProtectedSignalUnit
    └── (public) IntersectionDiagnosticMonitor

TrafficLogger<std::string>
└── (private) MonitoredFleetAudit
```

### System Architecture

```text
┌───────────────────────────┐      HTTP/JSON (REST)      ┌──────────────────────────────┐
│   React + Vite Frontend   │  <──────────────────────>  │   Node.js / Express Bridge   │
│  (SVG Intersection, UI,   │       /api/simulation/*    │      (backend/server.js)     │
│   Recharts, Framer Motion)│       /api/vehicles/*      │   Owns zero simulation state │
└───────────────────────────┘       /api/signals/*       └──────────────┬───────────────┘
                                                                        │ stdin / stdout
                                                                        │ JSON Lines (--bridge)
                                                                        ▼
                                                         ┌──────────────────────────────┐
                                                         │   C++11 Simulation Engine    │
                                                         │  (EndSem/build/traffic_engine)│
                                                         │  - TrafficSimulator          │
                                                         │  - Intersection (4-way)      │
                                                         │  - TrafficSignal (N/S/E/W)   │
                                                         │  - TrafficQueue<Vehicle*>    │
                                                         │  - Polymorphic Vehicles      │
                                                         └──────────────────────────────┘
```

---

## 6. Project Structure

```text
vehicle-traffic-simulator/
├── MidSem/                         # Preserved original MidSem C++ project
│   ├── Vehicle.h / Vehicle.cpp
│   ├── TrafficSignal.h / TrafficSignal.cpp
│   ├── Intersection.h / Intersection.cpp
│   ├── TrafficSimulator.h / TrafficSimulator.cpp
│   ├── TrafficReport.h / TrafficReport.cpp
│   └── test_drive.cpp
├── EndSem/                         # Upgraded C++11 EndSem simulation engine
│   ├── CMakeLists.txt
│   ├── include/                    # All header files & templates
│   ├── src/                        # Class implementations & main.cpp (--cli / --bridge)
│   └── tests/
│       └── test_endsem.cpp         # Comprehensive C++ OOP & simulation test suite
├── backend/                        # Node.js / Express bridge to C++ engine
│   ├── package.json
│   ├── server.js
│   └── test_api.js                 # REST API integration tests
├── frontend/                       # React + Vite + Tailwind + Framer Motion + Recharts
│   ├── package.json
│   ├── vite.config.js
│   └── src/
│       ├── api/simulatorApi.js
│       ├── components/
│       │   ├── HeaderControls.jsx
│       │   ├── MetricsStrip.jsx
│       │   ├── IntersectionCanvas.jsx
│       │   ├── AddVehiclePanel.jsx
│       │   ├── SignalControlPanel.jsx
│       │   ├── VehicleTablePanel.jsx
│       │   ├── AnalyticsPanel.jsx
│       │   ├── ActivityFeedPanel.jsx
│       │   └── ReportModal.jsx
│       ├── App.jsx
│       └── main.jsx
├── assets/
└── README.md
```

---

## 7. Technology Stack

- **Simulation Engine:** C++11 (`g++` / MinGW-W64 or CMake + CTest)
- **Backend Bridge:** Node.js, Express, CORS (`child_process` NDJSON bridge to compiled C++ engine)
- **Frontend UI:** React 18, Vite, Tailwind CSS v4, Framer Motion, Lucide React, Recharts

---

## 8. Installation & Compilation Instructions

### Prerequisites

- **C++11 Compiler**: `g++` (e.g., MinGW-W64 on Windows or GCC/Clang on Linux/macOS) and optionally `cmake`
- **Node.js & npm** (Node 18+ recommended)

### A. Compile & Run the Original MidSem Project

```bash
cd MidSem
g++ -std=c++11 -static Vehicle.cpp TrafficSignal.cpp Intersection.cpp TrafficSimulator.cpp TrafficReport.cpp test_drive.cpp -o midsem_test
./midsem_test
```
*(Omit `-static` on macOS/Linux if static linking is not desired.)*

### B. Compile the EndSem C++ Engine & Test Suite

#### Using CMake (Recommended)

```bash
cmake -S EndSem -B EndSem/build -G "MinGW Makefiles"   # omit -G on Linux/macOS
cmake --build EndSem/build
ctest --test-dir EndSem/build --output-on-failure
```

#### Direct `g++` Compilation

```bash
g++ -std=c++11 -Wall -Wextra -pedantic -static -IEndSem/include \
  EndSem/src/*.cpp -o EndSem/build/traffic_engine
```

Run in interactive terminal CLI mode:
```bash
./EndSem/build/traffic_engine
```

---

## 9. Backend & Frontend Setup

### 1. Install Backend Dependencies

```bash
cd backend
npm install
```

### 2. Install Frontend Dependencies & Build

```bash
cd frontend
npm install
npm run build
```

---

## 10. How to Run the Full Application

### Development Mode (Two Terminals)

**Terminal 1 — Start Backend (spawns C++ `traffic_engine --bridge`):**
```bash
cd backend
npm start
```
Backend listens on `http://localhost:5000`.

**Terminal 2 — Start Frontend Dev Server:**
```bash
cd frontend
npm run dev
```
Open `http://localhost:5173` in your browser (Vite proxies `/api/*` requests to `http://localhost:5000`).

### Single-Server Mode (Built Frontend)

Once `frontend/npm run build` has been run, `backend/server.js` automatically serves `frontend/dist` at `http://localhost:5000`:
```bash
cd backend
npm start
```

---

## 11. Backend REST API Documentation

| Method | Endpoint | Description |
|:--|:--|:--|
| `GET` | `/api/health` | Health check and C++ engine path |
| `GET` | `/api/simulation/state` | Full simulation snapshot (signals, vehicles, stats, events) |
| `GET` | `/api/simulation/statistics` | Aggregated statistics, throughput history, and report metrics |
| `GET` | `/api/vehicles` | List all vehicles currently managed by C++ engine |
| `GET` | `/api/vehicles/:id` | Inspect a single vehicle by ID |
| `POST` | `/api/vehicles` | Create a derived C++ vehicle (`Car`, `Bike`, `Bus`, `Truck`, `EmergencyVehicle`) |
| `GET` | `/api/signals` | Get all 4 traffic signals and manual mode status |
| `POST` | `/api/signals/control` | Toggle manual mode, safely switch axis (`NS`/`EW`), set direction signal, or update durations |
| `POST` | `/api/simulation/start` | Start automatic simulation loop |
| `POST` | `/api/simulation/pause` | Pause simulation loop |
| `POST` | `/api/simulation/resume` | Resume simulation loop |
| `POST` | `/api/simulation/step` | Advance exactly 1 simulation step in C++ |
| `POST` | `/api/simulation/speed` | Set speed multiplier (`1`, `2`, or `4`) |
| `POST` | `/api/simulation/reset` | Reset intersection, destroy owned vehicles, clear stats |
| `GET` | `/api/reports/current` | Generate in-memory `TrafficReport` and `TrafficAnalyticsInspector` summary |

---

## 12. Testing Instructions

### C++ Unit & OOP Verification Suite

```bash
ctest --test-dir EndSem/build --output-on-failure
```
Verifies constructor/virtual-destructor order, `this` pointer, static counters, `public`/`protected`/`private` inheritance, static vs dynamic binding, zero-leak dynamic cleanup, `TrafficQueue<T>`, `TrafficLogger<T>`, function templates, friend functions/classes, overloaded operators, exception catching & rethrowing, `std::istream` state checks (`good`/`fail`/`eof`), STL algorithms, emergency preemption, safety invariants, and bridge JSON commands.

### Backend REST + C++ Bridge Integration Tests

```bash
cd backend
npm test
```
Tests live HTTP requests through Express into the compiled C++ `--bridge` binary, including C++ exception propagation (`400` responses for invalid vehicles and conflicting manual signals).

---

## 13. Visual Preview

Original MidSem console output screenshot preserved at [`assets/output.png`](assets/output.png).
