# 🖥️ Distributed Server Monitor
[![C++ CI Pipeline](https://github.com/safa-banak/server-monitor-v2/actions/workflows/ci.yml/badge.svg)](https://github.com/safa-banak/server-monitor-v2/actions/workflows/ci.yml)

[![C++ CI Pipeline](https://github.com/safa-banak/server-monitor-v2/actions/workflows/ci.yml/badge.svg)](https://github.com/safa-banak/server-monitor-v2/actions/workflows/ci.yml)

A high-performance, distributed server monitoring system built from scratch using **C++20**, **Qt6**, **TCP Sockets**, and **SQLite**. 

This project follows a modern microservice-like architecture, separating the data collection (Agent), storage/querying (Collector), and visualization (Qt Dashboard).

## 🏗️ System Architecture

```mermaid
graph LR
    Agent["Linux Agent<br/>(C++)"] -- "NDJSON / TCP :9000" --> Ingest["Ingest Server<br/>(Collector)"]
    Ingest -- "SQLite INSERT" --> DB[("SQLite DB")]
    Dashboard["Qt Dashboard<br/>(GUI)"] -- "NDJSON / TCP :9001" --> Query["Query Server<br/>(Collector)"]
    Query -- "SQLite SELECT" --> DB
```

## 📸 Dashboard Preview

![Server Monitor Dashboard](docs/dashboard.png)

## ✨ Features
- **Linux Agent**: Collects CPU, RAM, and Load metrics directly from `/proc`.
- **TCP Collector**: High-performance, multi-threaded server for ingesting metrics.
- **Query Server**: Separate read-only port for the dashboard to fetch data.
- **SQLite Storage**: Lightweight, transactional database with proper indexing.
- **Qt6 Dashboard**: Live tabular view and real-time **QtCharts** line graphs for CPU and RAM usage.
- **Dockerized Backend**: Multi-stage `Dockerfile` and `docker-compose.yml` for portable deployment.
- **Unit Testing & CI**: Google Test suite integrated with GitHub Actions CI pipeline.
- **Graceful Shutdown**: Proper signal handling (`SIGINT`) for clean exits.

## 🛠️ Prerequisites
- **OS**: Linux (Ubuntu/Debian recommended)
- **Compiler**: GCC 10+ (C++20 support)
- **Libraries**: `SQLite3`, `Qt6` (Core, Widgets, Network, Charts), `CMake` (3.20+)
- **Optional**: `nlohmann/json` (included in `third_party/`)

## 🚀 How to Build
```bash
mkdir build && cd build
cmake ..
make -j$(nproc)
```

## 🏃 How to Run
You need three separate terminals (or use Docker Compose for backend):
1. **Start the Collector**:
   ```bash
   ./build/collector/collector
   ```
2. **Start the Agent**:
   ```bash
   ./build/agent/agent
   ```
3. **Start the Dashboard**:
   ```bash
   ./build/dashboard/dashboard
   ```

## 🧪 Running Tests
```bash
cd build
ctest --output-on-failure
```

## 🗺️ Roadmap
- [x] End-to-End MVP (Agent -> Collector -> DB -> Dashboard)
- [x] Dockerize the Collector and Agent
- [x] Add Unit Tests (Google Test) & GitHub Actions CI
- [x] Real-time QtCharts Visualization
- [ ] Implement Disk Usage Metric
- [ ] Implement Alerting (e.g., email/webhook when CPU > 90%)
