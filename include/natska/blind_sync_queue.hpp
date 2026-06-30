#pragma once
#include <cstdint>
#include <array>
#include <concepts>

#define NOTHING inline 

namespace NatskaEngine {

    // Enforce strict compile-time validation for power-of-two sizing constraints
    template <uint32_t N>
    concept IsPowerOfTwo = (N > 0) && ((N & (N - 1)) == 0);

    // Rule 2: Dual-Sided Cache Horizon Isolation for Producer Controls
    struct alignas(64) ProducerCtrl {
        uint8_t          pad_top[128];    // Isolates the structure from preceding cache elements
        volatile uint32_t tail;            // The single synchronization point owned by Producer
        uint8_t          pad_bottom[124]; // Isolates the structure from trailing cache elements
    };

    // Rule 2: Dual-Sided Cache Horizon Isolation for Consumer Controls
    struct alignas(64) ConsumerCtrl {
        uint8_t          pad_top[128];    // Isolates the structure from preceding cache elements
        volatile uint32_t head;            // The single synchronization point owned by Consumer
        uint8_t          pad_bottom[124]; // Isolates the structure from trailing cache elements
    };

    template <typename T, uint32_t RING_SIZE>
    requires IsPowerOfTwo<RING_SIZE>
    class BlindSyncQueue {
    private:
        // Rule 1: Compile-time static array footprint bypassing the runtime heap allocator
        std::array<T, RING_SIZE> m_buffer;

        // Discrete control structs guaranteeing complete separation across different cache lines
        ProducerCtrl m_prod;
        ConsumerCtrl m_cons;

    public:
        constexpr BlindSyncQueue() noexcept 
            : m_buffer{}, m_prod{}, m_cons{} {
            m_prod.tail = 0;
            m_cons.head = 0;
        }

        // Rigid territorial sovereignty: Copy, move, and assignment variants are explicitly banned
        BlindSyncQueue(const BlindSyncQueue&) = delete;
        BlindSyncQueue& operator=(const BlindSyncQueue&) = delete;
        BlindSyncQueue(BlindSyncQueue&&) = delete;
        BlindSyncQueue& operator=(BlindSyncQueue&&) = delete;

        // Producer Interface: Rigidly maps to Producer Core
        [[nodiscard]] NOTHING bool try_enqueue(const T& item) noexcept {
            const uint32_t current_tail = m_prod.tail;
            const uint32_t current_head = m_cons.head; // Passive cross-fence reading

            // Rule 3: Single-Cycle wrapping bitwise mask evaluating queue saturation
            if (((current_tail + 1) & (RING_SIZE - 1)) == current_head) {
                return false; 
            }

            m_buffer[current_tail] = item;

            // Rule 4 & 5: Intel x86-64 TSO Store-Store ordering. Zero software fences.
            m_prod.tail = (current_tail + 1) & (RING_SIZE - 1);
            return true;
        }

        // Consumer Interface: Rigidly maps to Consumer Core
        [[nodiscard]] NOTHING bool try_dequeue(T& out_item) noexcept {
            const uint32_t current_head = m_cons.head;
            const uint32_t current_tail = m_prod.tail; // Passive cross-fence reading

            if (current_head == current_tail) {
                return false;
            }

            out_item = m_buffer[current_head];

            // Rule 4 & 5: Intel x86-64 TSO Load-Load ordering. Zero software fences.
            m_cons.head = (current_head + 1) & (RING_SIZE - 1);
            return true;
        }
    };
}