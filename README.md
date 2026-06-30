# NATSKA Ultra-Low Latency Engine (C++20 Framework)

An ultra-low latency, zero-jitter Single-Producer Single-Consumer (SPSC) lock-free ring buffer engine engineered for execution on Intel x86-64 hardware architectures. This engine is built in strict compliance with the **Natska-Rule++ Manifesto**, decoupling execution loop geometries to optimize hardware instruction processing pipelines.

---
## About the Project

`blind-date-sync` is an ultra-low latency, zero-jitter Single-Producer Single-Consumer (SPSC) ring buffer engine built in C++20. The project serves as an empirical verification framework for the **Natska-Rule++ Manifesto**, demonstrating how strict hardware-to-software alignment maps directly to Intel x86-64 Total Store Order (TSO) memory mechanics.

### Core Architectural Mandates Enforced:
1. **Zero Heap Allocation (No malloc):** Everything is resolved during compilation via static arrays to eliminate Operating System translation lookaside buffer (TLB) and page faults.
2. **Zero Atomic Battles:** `head` and `tail` pointers are separated onto discrete physical cache lines using dual-sided 124-byte padding zones to neutralize false sharing and MESI protocol invalidation loops.
3. **Single-Cycle Index Wrapping (No %):** Index pointer boundaries completely bypass hardware division penalties by using raw bitwise masking (`& (RING_SIZE - 1)`).
4. **Micro-Op Pipeline Isolation (No Inline):** Core queue utilities are completely decoupled into non-inlined translation units (`__attribute__((noinline))`), shrinking the main polling loops so they lock cleanly into the CPU's Loop Stream Detector (LSD).

### Cross-Language Micro-Architectural Context
This repository tracks the behavioral profiles of modern systems languages executing identical blind-synchronicity mandates. While pure C achieves total silicon saturation (100%/95% utilization), this C++20 framework illustrates the micro-architectural trade-off of high-level encapsulation: the 100%/75% utilization signature highlights the pipeline register staging and ABI translation unit call boundaries required to maintain strict layout isolation without compiler inlining.

###   Benchmark 

![benchmark_blind_CPP_](Docs/JPEG/benchmark_blind_CPP_.png)

## htop

![htop_blind_CPP](Docs/JPEG/htop_blind_CPP.png)


![Language_Comparison_Matrix](Docs/JPEG/Language_Comparison_Matrix.png)



## Technical Specifications & Architectural Tenets

The engine achieves deterministic execution loops by enforcing five strict laws of software-to-silicon alignment:

### 1. Zero Heap Allocation (`No malloc`)
All memory boundaries are resolved entirely during compilation. The core message ring buffer and thread control blocks are statically allocated, maximizing L1/L2 data cache predictability and completely eliminating Operating System translation lookaside buffer (TLB) or runtime heap allocation faults.

### 2. Zero Atomic Battles (Dual-Sided Cache Horizon Isolation)
Threads never compete for ownership of the same cache line. Inter-thread synchronization metrics are isolated using a dual-sided 124-byte padding array framework, rigidly aligned to 64-byte physical cache lines:
```cpp
struct producer_ctrl {
    uint8_t pad_top[124];    // Prevents false sharing from top boundary
    volatile uint32_t tail;  // Monotonic sequence tracker. No atomic, no fences
    uint8_t pad_bottom[124]; // Prevents false sharing from bottom boundary
} __attribute__((aligned(64)));




## Directory Layout
.
├── CMakeLists.txt
├── include
│   └── natska
│       ├── natska_queue.hpp     # Static layouts, padding boundaries, and API signatures
│       └── trading_event.hpp    # Standard 32-byte production trade data frame
├── Makefile                 # Core pipeline driver with asm generation support
├── scripts
│   ├── isolcpus_setup.sh    # Operating system isolation scripts
│   └── tune_perf.sh         # Core hardware governor lockdown tooling
└── src
    ├── main.cpp             # Pinned core routine drivers and async telemetry
    └── natska_queue.cpp     # Statically allocated queue bodies (Non-Inlined)




GRUB_CMDLINE_LINUX_DEFAULT="quiet splash iomem=relaxed intel_iommu=off hugepagesz=2M hugepages=512 isolcpus=1 nohz_full=1 processor.max_cstate=1 rcu_nocbs=1 irqaffinity=0 intel_idle.max_cstate=0 tsc=reliable"
GRUB_CMDLINE_LINUX=""


