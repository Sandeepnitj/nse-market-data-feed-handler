#pragma once
#include <cstdint>

#pragma pack(push, 1)

// Message types
enum MsgType : uint16_t {
    TRADE = 1,
    QUOTE = 2
};

// Common header (fixed size)
struct Header {
    uint16_t type;      // MsgType
    uint32_t seq;       // sequence number
    uint64_t ts_ns;     // timestamp (ns)
    uint16_t symbol;    // symbol id
};

// Trade payload
struct Trade {
    double price;
    uint32_t qty;
};

#pragma pack(pop)
