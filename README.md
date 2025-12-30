# NSE Market Data Feed Handler

Low-latency market data exchange simulator and feed handler implemented in C++,
designed for Linux co-location environments.

---

## Overview

This project implements:
- A TCP-based **Exchange Simulator** generating market data using
  Geometric Brownian Motion (GBM)
- A **Feed Handler (Client)** using epoll with edge-triggered non-blocking sockets
- Fragmentation-safe binary protocol parsing
- Lock-free symbol cache (single-writer, multi-reader)
- Latency tracking with p50 / p99 / p999 percentiles
- Real-time terminal visualization

---

## Platform & Environment

**Important Note (macOS users):**

This project uses **Linux epoll**, which is not available on macOS.
Therefore, the project is built and run inside a **Linux Docker container**.

This setup mirrors real-world trading and co-location environments
where Linux is the standard OS.

---

## Prerequisites

- Docker Desktop (macOS / Linux)
- Git

---

## Build Instructions (Docker-based)

### 1. Build Docker Image
       docker build -t nse-feed

## 2. Run Docker Container
      docker run -it --rm -v $(pwd):/app nse-feed bash

## 3. Build Project
      mkdir -p build
      cd build
      cmake ..
      make -j

## 4. Running the System

Inside the Docker container:

- Start Exchange Simulator & Start Feed Handler

      ./exchange &
      ./client

## 5. Stop cleanly
      Ctrl + C
      jobs
      kill %1
      exit

---

## Features Implemented

- epoll-based non-blocking TCP server & client

- Edge-triggered event handling (EPOLLET)

- Fragmentation-safe TCP stream parsing

- Lock-free market state cache

- Histogram-based latency percentiles

- ANSI-based terminal UI refreshed every 500ms

---

## Documentation
Detailed design and analysis can be found in:

- docs/DESIGN.md

- docs/PERFORMANCE.md

- docs/QUESTIONS.md

---

## Author
Sandeep Kumar
