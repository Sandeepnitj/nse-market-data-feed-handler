# Design Document – NSE Market Data Feed Handler

## 1. System Architecture
The system consists of two main components:

- **Exchange Simulator (Server)**  
  Generates synthetic market data using Geometric Brownian Motion and broadcasts
  it over TCP.

- **Feed Handler (Client)**  
  Connects to the exchange, parses binary messages, maintains market state,
  tracks latency, and displays live data.

The system runs inside a Linux (Docker) environment to support epoll-based I/O.

---

## 2. Thread & Execution Model
- Single-threaded epoll-based server
- Single-threaded epoll-based client
- Non-blocking sockets using edge-triggered epoll (EPOLLET)

This minimizes context switches and system call overhead.

---

## 3. Data Flow
1. Server generates GBM-based ticks
2. Binary messages sent over TCP
3. Client receives data via epoll
4. Fragmentation-safe parser reconstructs messages
5. Lock-free symbol cache updated
6. Latency measured
7. Terminal UI refreshed periodically

---

## 4. Network Design
- TCP sockets with non-blocking mode
- epoll used for scalability and low latency
- Edge-triggered epoll to reduce syscall overhead
- MSG_DONTWAIT used for non-blocking send

---

## 5. Concurrency Model
- Single writer (feed handler)
- Multiple readers (UI, stats)
- Lock-free design using sequence counters
- Acquire-release memory ordering

---

## 6. Performance Optimizations
- No dynamic memory allocation in hot path
- Cache-line aligned data structures
- Histogram-based latency percentiles
- Minimal terminal refresh frequency (500 ms)
