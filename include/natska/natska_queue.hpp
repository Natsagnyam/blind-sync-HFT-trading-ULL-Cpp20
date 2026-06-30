#pragma once
#include <cstdint>

struct TradingEvent {
    uint64_t order_id;
    uint32_t price;
    uint32_t quantity;
    uint64_t timestamp_ns;
    char side; 
    char symbol[7];
};

#define RING_SIZE 65536

/* * Rule: No Atomic Battle. 
 * Separate structures are ensured to be on different Cache Lines via padding.
 */
struct producer_ctrl {
    uint8_t pad_top[124]; // Isolation: ensures the struct spans 2 full cache lines
    volatile uint32_t tail;
    uint8_t pad_bottom[124]; // Isolation: ensures the struct spans 2 full cache lines
} __attribute__((aligned(64)));

struct consumer_ctrl {
    uint8_t pad_top[124]; // Isolation: ensures the struct spans 2 full cache lines    
    volatile uint32_t head;
    uint8_t pad_bottom[124]; // Isolation
} __attribute__((aligned(64)));

// Non-inlined Core API Boundaries
__attribute__((noinline)) bool natska_try_enqueue(const TradingEvent& event);
__attribute__((noinline)) bool natska_try_dequeue(TradingEvent& event);

// Non-inlined Isolated Telemetry Getters
__attribute__((noinline)) uint32_t natska_get_head() noexcept;
__attribute__((noinline)) uint32_t natska_get_tail() noexcept;