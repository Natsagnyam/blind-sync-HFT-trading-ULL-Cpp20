#include "natska/natska_queue.hpp"

/* * Rule: No malloc, but static. */
static TradingEvent ring_buffer[RING_SIZE];
static producer_ctrl p_ctrl;
static consumer_ctrl c_ctrl;

__attribute__((noinline)) bool natska_try_enqueue(const TradingEvent& event) {
    uint32_t current_tail = p_ctrl.tail;
    uint32_t current_head = c_ctrl.head;

    if ((current_tail - current_head) >= RING_SIZE) {
        return false;
    }

    /* * Rule: No modulo % operation for the ring buffer. Use &. */
    uint32_t index = current_tail & (RING_SIZE - 1);
    ring_buffer[index] = event;

    p_ctrl.tail = current_tail + 1;
    return true;
}

__attribute__((noinline)) bool natska_try_dequeue(TradingEvent& event) {
    uint32_t current_head = c_ctrl.head;
    uint32_t current_tail = p_ctrl.tail;

    if (current_head == current_tail) {
        return false;
    }

    /* * Rule: No modulo % operation for the ring buffer. Use &. */
    uint32_t index = current_head & (RING_SIZE - 1);
    event = ring_buffer[index];

    c_ctrl.head = current_head + 1;
    return true;
}

// Telemetry snapshots executed completely independent of the hot loops
__attribute__((noinline)) uint32_t natska_get_head() noexcept {
    return c_ctrl.head;
}

__attribute__((noinline)) uint32_t natska_get_tail() noexcept {
    return p_ctrl.tail;
}