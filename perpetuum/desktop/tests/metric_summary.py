import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "observatory"))
from metric_summary import summarize_records
a = "0000:01:00.0"
b = "0000:02:00.0"
def record(cpu, devices, stamp=0):
    return {"monotonic_ns": stamp, "snapshot": {"host": {"host_cpu_utilization_percent": cpu},
                         "gpu": {"devices": devices}}}
s = summarize_records([record(0, [{"pci_address": a, "gpu_busy_percent": 20}]),
                       record(101, [{"pci_address": b, "gpu_busy_percent": 80}], 1000000000),
                       record(40, [{"pci_address": a, "gpu_busy_percent": 40}], 4000000000)])
assert s["host"]["host_cpu_utilization_percent"]["mean"] == 20
assert s["gpu"][a]["gpu_busy_percent"]["mean"] == 30
assert s["gpu"][a]["gpu_busy_percent"]["count"] == 2
assert s["gpu"][b]["gpu_busy_percent"]["count"] == 1
assert s["gpu"][b]["gpu_busy_percent"]["total"] == 3
assert summarize_records([])["gpu"] == {}
assert summarize_records([record(None, [{"pci_address": a, "gpu_busy_percent": 10},
                                         {"pci_address": a, "gpu_busy_percent": 20}])])["gpu"][a]["gpu_busy_percent"]["count"] == 0

assert s["host"]["host_cpu_utilization_percent"]["slope_per_second"] == 10
assert s["gpu"][a]["gpu_busy_percent"]["slope_per_second"] == 5
assert s["gpu"][a]["gpu_busy_percent"]["p50"] == 30
assert s["gpu"][b]["gpu_busy_percent"]["slope_per_second"] is None
try:
    summarize_records([record(0, []), record(1, [])])
except ValueError:
    pass
else:
    raise AssertionError("duplicate timestamps accepted")

assert s["host"]["host_cpu_utilization_percent"]["regime"]["regime"] == "UNKNOWN"
assert s["host"]["host_cpu_utilization_percent"]["entropy"]["count"] == 2
assert s["host"]["host_memory_available_bytes"]["entropy"] is None
assert s["gpu"][a]["gpu_busy_percent"]["anomaly"]["status"] == "insufficient"
assert s["gpu"][a]["reported_vram_bytes"]["regime"] is None
stable = summarize_records([record(50, [], i*1000000000) for i in range(5)])
assert stable["host"]["host_cpu_utilization_percent"]["regime"]["regime"] == "STABLE"
assert stable["host"]["host_cpu_utilization_percent"]["anomaly"]["status"] == "zero_mad"
