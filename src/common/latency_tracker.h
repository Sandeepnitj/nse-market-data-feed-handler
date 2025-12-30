#pragma once
#include <atomic>
#include <cstdint>
#include <vector>
#include <iostream>

class LatencyTracker {
public:
    static constexpr uint64_t MAX_US = 1000; // track up to 1 ms
    static constexpr uint64_t BUCKETS = MAX_US + 1;

    void record(uint64_t latency_ns) {
        uint64_t us = latency_ns / 1000;
        if (us > MAX_US) us = MAX_US;
        histogram[us].fetch_add(1, std::memory_order_relaxed);
        count.fetch_add(1, std::memory_order_relaxed);
    }

    void print_stats() const {
        uint64_t total = count.load();
        if (total == 0) return;

        uint64_t cum = 0;
        uint64_t p50 = 0, p99 = 0, p999 = 0;

        for (uint64_t i = 0; i < BUCKETS; i++) {
            cum += histogram[i].load(std::memory_order_relaxed);
            if (cum >= total * 50 / 100 && p50 == 0) p50 = i;
            if (cum >= total * 99 / 100 && p99 == 0) p99 = i;
            if (cum >= total * 999 / 1000 && p999 == 0) p999 = i;
        }

        std::cout
            << "[Latency us] "
            << "p50=" << p50
            << " p99=" << p99
            << " p999=" << p999
            << " samples=" << total
            << "\n";
    }

private:
    std::atomic<uint64_t> histogram[BUCKETS]{};
    std::atomic<uint64_t> count{0};
};
