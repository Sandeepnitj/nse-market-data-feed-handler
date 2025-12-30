# Critical Thinking Questions

## Why epoll over select/poll?
epoll scales O(1) with the number of active file descriptors and avoids
scanning inactive sockets, making it suitable for high-throughput systems.

## Why edge-triggered epoll?
Edge-triggered mode reduces the number of epoll events and system calls,
lowering latency at high message rates.

## How are slow consumers handled?
Non-blocking send is used. If a client cannot keep up, send() returns EAGAIN,
preventing the server from blocking.

## How is TCP fragmentation handled?
A rolling receive buffer is used. Messages are parsed only when enough bytes
are available, handling partial and multiple messages correctly.

## Why lock-free cache?
Single-writer, multi-reader access allows readers to get consistent snapshots
without mutexes, reducing latency and contention.

## How are percentiles computed efficiently?
Latency samples are stored in fixed histogram buckets, allowing percentile
calculation in O(n) without sorting.
