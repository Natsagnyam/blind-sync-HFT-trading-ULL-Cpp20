#define _GNU_SOURCE
#include <sched.h>
#include <pthread.h>
#include <csignal>
#include <iostream>
#include <thread>
#include <atomic>
#include <chrono>

#include "natska/natska_queue.hpp"

std::atomic<bool> g_engine_active{true};

void pin_thread_to_core(int core_id) noexcept {
    cpu_set_t cpuset;
    CPU_ZERO(&cpuset);
    CPU_SET(core_id, &cpuset);
    
    pthread_t current_thread = pthread_self();
    if (pthread_setaffinity_np(current_thread, sizeof(cpu_set_t), &cpuset) != 0) {
        std::cerr << "[ERROR] Failed to pin thread to core " << core_id << "\n";
    }
}

void signal_handler(int signal) {
    if (signal == SIGINT || signal == SIGTERM) {
        g_engine_active.store(false, std::memory_order_relaxed);
    }
}

void producer_core_routine() noexcept {
    pin_thread_to_core(0);

    TradingEvent outbound_order{
        .order_id = 1000001,
        .price = 98450,
        .quantity = 100,
        .timestamp_ns = 0,
        .side = 'B',
        .symbol = {'E', 'U', 'R', 'U', 'S', 'D', '\0'}
    };

    while (g_engine_active.load(std::memory_order_relaxed)) {
        outbound_order.timestamp_ns = std::chrono::high_resolution_clock::now().time_since_epoch().count();
        
        while (!natska_try_enqueue(outbound_order)) {
            if (!g_engine_active.load(std::memory_order_relaxed)) return;
        }
        outbound_order.order_id++;
    }
}

void consumer_core_routine() noexcept {
    pin_thread_to_core(1);

    TradingEvent inbound_order{};

    while (g_engine_active.load(std::memory_order_relaxed)) {
        if (natska_try_dequeue(inbound_order)) {
            // Processing execution context
        }
    }
}

int main() {
    std::signal(SIGINT, signal_handler);
    std::signal(SIGTERM, signal_handler);

    // Exact string output pattern requested
    std::cout << "[blind-date-sync] Real-time engine active. Use Ctrl+C to terminate safely.\n" << std::flush;

    std::thread producer_thread(producer_core_routine);
    std::thread consumer_thread(consumer_core_routine);

    // Monitoring loop running on the host OS scheduler core mapping
    while (g_engine_active.load(std::memory_order_relaxed)) {
        uint32_t raw_head = natska_get_head();
        uint32_t raw_tail = natska_get_tail();
        
        /* * Rule: No modulo % operation for the ring buffer. Use &. */
        uint32_t masked_head = raw_head & (RING_SIZE - 1);
        uint32_t masked_tail = raw_tail & (RING_SIZE - 1);
        uint32_t in_flight = raw_tail - raw_head; 

        std::cout << "Telemetry -> Head: " << masked_head 
                  << " | Tail: " << masked_tail 
                  << " | In-Flight: " << in_flight << "\n" << std::flush;

        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    if (producer_thread.joinable()) producer_thread.join();
    if (consumer_thread.joinable()) consumer_thread.join();

    return 0;
}