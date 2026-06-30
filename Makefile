# ==============================================================================
# NATSKA ULTRA-LOW LATENCY ENGINE MAKEFILE
# Engineered for Intel x86-64 TSO Sovereignty & Maximum Core Saturation
# ==============================================================================

# Compiler selection
CXX      = g++

# Production Compilation Flags:
# -O3: Aggressive optimizations for maximum instruction throughput
# -std=c++20: Leverage modern C++ synchronization primitives and styling
# -pthread: Enable native POSIX thread configurations and affinity features
# -march=native: Target your specific Intel silicon architecture directly
CXXFLAGS = -O3 -std=c++20 -Wall -Wextra -pthread -march=native -Iinclude

# Project Binary Layout
TARGET   = natska_engine
SRCS     = src/main.cpp src/natska_queue.cpp
OBJS     = $(SRCS:.cpp=.o)
HEADERS  = natska_queue.hpp

# Standard Phony Targets
.PHONY: all clean asm run

# Default target: builds the complete engine binary
all: $(TARGET)

# Linking stage
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET)
	@echo "[NATSKA++] Engine binary linked successfully: ./$(TARGET)"

# Compilation stage for individual translation units
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@
	@echo "[NATSKA++] Compiled: $< -> $@"

# Verification Target: Generates a human-readable assembly dump
# Allows immediate verification of the __attribute__((noinline)) constraint
asm: $(TARGET)
	@echo "[NATSKA++] Disassembling binary to verify non-inlined instruction boundaries..."
	objdump -C -d $(TARGET) > $(TARGET).asm
	@echo "[NATSKA++] Assembly written to: $(TARGET).asm"
	@echo "[NATSKA++] Check $(TARGET).asm to view clean 'call' boundaries for queue operations."

# Quick Execution Target (Applies performance optimization before running)
run: $(TARGET)
	@echo "[NATSKA++] Applying performance profiles..."
	sudo ../scripts/tune_perf.sh
	@echo "[NATSKA++] Launching Engine..."
	./$(TARGET)

# Cleanup target to reset workspace boundaries
clean:
	rm -f $(OBJS) $(TARGET) $(TARGET).asm
	rm -f src/*.o $(TARGET) $(TARGET).asm
	@echo "[NATSKA++] Workspace cleaned successfully."


