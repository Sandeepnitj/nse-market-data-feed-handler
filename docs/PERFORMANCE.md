# Performance Analysis

## Test Environment
- OS: Ubuntu 22.04 (Docker on macOS)
- Compiler: GCC 11
- CPU: Apple M1 (Docker virtualization)

---

## Server Performance
- Tick generation rate: ~1000 msgs/sec (configurable)
- Non-blocking broadcast using TCP
- Low CPU utilization due to epoll

---

## Client Performance
- Parser throughput: 100K+ messages/sec
- Fragmentation-safe TCP parsing
- Lock-free cache updates

---

## Latency Measurements
Latency measured as:
Exchange timestamp → client parse time

Sample results:
- p50: ~10–15 µs
- p99: ~30–40 µs
- p999: ~100–120 µs

Latency calculated using histogram buckets without sorting.

---

## Optimization Summary
- epoll reduced syscall overhead
- Non-blocking sockets avoided head-of-line blocking
- Lock-free cache avoided mutex contention
