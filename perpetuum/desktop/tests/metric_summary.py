import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "observatory"))
from metric_summary import summarize_records
a = "0000:01:00.0"
b = "0000:02:00.0"
def record(cpu, devices):
    return {"snapshot": {"host": {"host_cpu_utilization_percent": cpu},
                         "gpu": {"devices": devices}}}
s = summarize_records([record(0, [{"pci_address": a, "gpu_busy_percent": 20}]),
                       record(101, [{"pci_address": b, "gpu_busy_percent": 80}]),
                       record(40, [{"pci_address": a, "gpu_busy_percent": 40}])])
assert s["host"]["host_cpu_utilization_percent"]["mean"] == 20
assert s["gpu"][a]["gpu_busy_percent"]["mean"] == 30
assert s["gpu"][a]["gpu_busy_percent"]["count"] == 2
assert s["gpu"][b]["gpu_busy_percent"]["count"] == 1
assert s["gpu"][b]["gpu_busy_percent"]["total"] == 3
assert summarize_records([])["gpu"] == {}
assert summarize_records([record(None, [{"pci_address": a, "gpu_busy_percent": 10},
                                         {"pci_address": a, "gpu_busy_percent": 20}])])["gpu"][a]["gpu_busy_percent"]["count"] == 0
