#!/bin/bash
if [ "$EUID" -ne 0 ]; then
  echo "Please run as root (sudo)"
  exit 1
fi

echo "[NATSKA] Optimizing CPU Power States..."
# Handle standard cpufreq if present
if ls /sys/devices/system/cpu/cpu*/cpufreq/scaling_governor >/dev/null 2>&1; then
    for cpu in /sys/devices/system/cpu/cpu*/cpufreq/scaling_governor; do
        echo "performance" > "$cpu" 2>/dev/null
    done
# Handle Intel P-State scaling structures natively 
elif [ -d /sys/devices/system/cpu/intel_pstate ]; then
    echo "[NATSKA] intel_pstate driver detected. Forcing maximum performance scales..."
    echo 0 > /sys/devices/system/cpu/intel_pstate/no_turbo 2>/dev/null
    echo 100 > /sys/devices/system/cpu/intel_pstate/max_perf_pct 2>/dev/null
fi

echo "[NATSKA] Minimizing kernel thread-scheduling interference..."
echo 0 > /proc/sys/kernel/numa_balancing 2>/dev/null

echo "[NATSKA] Optimization script applied successfully."
