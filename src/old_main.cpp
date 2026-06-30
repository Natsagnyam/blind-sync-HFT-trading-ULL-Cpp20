#define _GNU_SOURCE
#include <sched.h>
#include <pthread.h>
#include <csignal>
#include <iostream>
#include <thread>
#include <atomic>
#include <chrono>

#include "natska_queue.hpp"

// Global control flag for graceful teardown sequence
// Using relaxed memory order to completely avoid runtime pipeline fences inside the loops
std::atomic<bool> g_engine_active{true};

/**
 * Enforces Territorial Sovereignty by bypassing the Linux OS scheduler
 * and locking the calling thread into a dedicated physical core silicon canvas.
 */
void pin_thread_to_core(int core_id) noexcept {
    cpu_set_t cpuset;
    CPU_ZERO(&cpuset);
    CPU_SET(core_id, &cpuset);
    
    pthread_t current_thread = pthread_self();
    if (pthread_setaffinity_np(current_thread, sizeof(cpu_set_t), &cpuset) != 0) {
        std::cerr << "[ERROR] Failed to pin thread to core " << core_id << "\n";
    }
}

/**
 * Signal Handler to capture Ctrl+C (SIGINT) or SIGTERM
 * Ensures we can exit the infinite hot-polling loops gracefully for telemetry analysis
 */
void signal_handler(int signal) {
    if (signal == SIGINT || signal == SIGTERM) {
        std::cout << "\n[NATSKA++] Requesting teardown...\n";
        g_engine_active.store(false, std::memory_order_relaxed);
    }
}

/**
 * Producer Core Routine - Pinned to Core 0
 * Runs a pure, non-blocking userspace hot-polling sequence.
 * Calls the decoupled, non-inlined 'natska_try_enqueue' instruction block.
 */
void producer_core_routine() noexcept {
    // Lock down to the first physical core alongside essential OS processes
    pin_thread_to_core(0);

    // Statically prepare template outbound trade frame to minimize stack re-allocation
    TradingEvent outbound_order{
        .order_id = 1000001,
        .price = 98450,
        .quantity = 100,
        .timestamp_ns = 0,
        .side = 'B',
        .symbol = {'E', 'U', 'R', 'U', 'S', 'D', '\0'}
    };

    while (g_engine_active.load(std::memory_order_relaxed)) {
        // Mocking ultra-high frequency time ingress
        outbound_order.timestamp_ns = std::chrono::high_resolution_clock::now().time_since_epoch().count();
        
        // Spin infinitely until the non-inlined boundary check clears a slot
        while (!natska_try_enqueue(outbound_order)) {
            if (!g_engine_active.load(std::memory_order_relaxed)) return;
            // Hot-poll: zero sleep, zero yields, zero software fences
        }
        
        outbound_order.order_id++;
    }
}

/**
 * Consumer Core Routine - Pinned to Isolated Core 1
 * Possesses total sovereignty over Core 1. 
 * Triggers the adaptive-tickless kernel boundary to completely dead-lock scheduling interrupts.
 */
void consumer_core_routine() noexcept {
    // Lock down to the isolated hardware sanctuary
    pin_thread_to_core(1);

    TradingEvent inbound_order{};
    uint64_t processed_count = 0;

    while (g_engine_active.load(std::memory_order_relaxed)) {
        // Explicit assembly 'call' to non-inlined function block
        if (natska_try_dequeue(inbound_order)) {
            processed_count++;
            // Instant clearance execution boundary 
            // Frame is completely digested entirely in userspace registers
        }
        // Hot-poll: zero sleep, zero yields, zero software fences
    }
    
    // Output execution proof to console upon exit boundary clearance
    std::cout << "[NATSKA++] Consumer complete. Frames processed: " << processed_count << "\n";
}

int main() {
    // Register OS system interrupts for graceful telemetry capture
    std::signal(SIGINT, signal_handler);
    std::signal(SIGTERM, signal_handler);

    std::cout << "[NATSKA++] Initializing Hardware-Pinned Blind Sync Engine...\n";

    // Launch execution loops on native thread boundaries
    std::thread producer_thread(producer_core_routine);
    std::thread consumer_thread(consumer_core_routine);

    // Await termination signal from user space
    if (producer_thread.joinable()) {
        producer_thread.join();
    }
    if (consumer_thread.joinable()) {
        consumer_thread.join();
    }

    std::cout << "[NATSKA++] Clean shutdown accomplished.\n";
    return 0;
}