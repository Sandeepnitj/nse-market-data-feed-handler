#pragma once
#include <atomic>
#include <cstdint>

// Market state for one symbol
struct MarketState {
    double best_bid{0};
    double best_ask{0};
    double last_traded_price{0};
    uint32_t last_traded_qty{0};
    uint64_t update_count{0};
};

// Cache line aligned atomic wrapper
struct alignas(64) AtomicMarketState {
    std::atomic<uint64_t> seq{0};
    MarketState state;
};

class SymbolCache {
public:
    static constexpr int MAX_SYMBOLS = 10;

    void update_trade(
        int symbol,
        double price,
        uint32_t qty
    ) {
        auto& s = symbols[symbol];

        uint64_t v = s.seq.load(std::memory_order_relaxed);
        s.seq.store(v + 1, std::memory_order_release); // mark write start (odd)

        s.state.last_traded_price = price;
        s.state.last_traded_qty = qty;
        s.state.update_count++;

        s.seq.store(v + 2, std::memory_order_release); // mark write end (even)
    }

    MarketState read(int symbol) const {
        MarketState snapshot;
        const auto& s = symbols[symbol];
        uint64_t v1, v2;

        do {
            v1 = s.seq.load(std::memory_order_acquire);
            snapshot = s.state;
            v2 = s.seq.load(std::memory_order_acquire);
        } while (v1 != v2 || (v1 & 1));

        return snapshot;
    }

private:
    AtomicMarketState symbols[MAX_SYMBOLS];
};
