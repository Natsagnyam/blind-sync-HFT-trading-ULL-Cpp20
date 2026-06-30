#pragma once
#include <cstdint>

namespace NatskaEngine {

    // Optimized execution payload matching a standard HFT Order/Market Data line event
    struct alignas(64) TradingEvent {
        uint64_t timestamp_ns;
        uint64_t order_id;
        uint32_t price;
        uint32_t quantity;
        char     side;        // 'B' = Buy, 'S' = Sell
        char     symbol[7];
        uint8_t  pad[34];     // Explicit interior padding to reach exact 64-byte boundary
    };

}