"""Extract bounded host and per-device metrics from accepted snapshots."""
import re
from statistics_core import summarize
from temporal import temporal_summary
from anomaly import robust_anomalies
from entropy import histogram_entropy
from regime import classify_regime

HOST = {"host_cpu_utilization_percent": 100, "host_memory_available_bytes": (1 << 64)-1,
        "filesystem_available_bytes": (1 << 64)-1, "affinity_cpus": (1 << 64)-1,
        "cpu_psi_some_avg10": 100, "memory_psi_some_avg10": 100, "io_psi_some_avg10": 100}
GPU = {"gpu_busy_percent": 100, "reported_vram_bytes": (1 << 64)-1,
       "reported_vram_used_bytes": (1 << 64)-1, "derived_vram_available_bytes": (1 << 64)-1}

def mapping(value):
    return value if isinstance(value, dict) else {}

def metrics(rows, fields, stamps):
    def valid(row, key, limit):
        v = row.get(key)
        return v if type(v) in (int, float) and 0 <= v <= limit else None
    result = {}
    for key, limit in fields.items():
        values = [valid(row, key, limit) for row in rows]
        result[key] = summarize(values)
        result[key].update(temporal_summary(zip(stamps, values)))
        result[key]['anomaly'] = robust_anomalies(values)
        result[key]['entropy'] = histogram_entropy(values) if limit == 100 else None
        result[key]['regime'] = classify_regime(zip(stamps, values)) if limit == 100 else None
    return result

def summarize_records(records):
    if len(records) > 4096:
        raise ValueError("too many records")
    stamps = [mapping(record).get("monotonic_ns") for record in records]
    temporal_summary((stamp, None) for stamp in stamps)
    hosts = []
    devices = []
    identities = set()
    for record in records:
        snap = mapping(mapping(record).get("snapshot"))
        hosts.append(mapping(snap.get("host")))
        row = {}
        entries = mapping(snap.get("gpu")).get("devices")
        if isinstance(entries, list):
            for entry in entries:
                entry = mapping(entry)
                address = entry.get("pci_address")
                if not isinstance(address, str) or not re.fullmatch(r"[0-9a-fA-F]{4}:[0-9a-fA-F]{2}:[0-9a-fA-F]{2}\.[0-7]", address):
                    continue
                address = address.lower()
                row[address] = entry if address not in row else {}
                identities.add(address)
                if len(identities) > 256:
                    raise ValueError("too many GPU identities")
        devices.append(row)
    return {"host": metrics(hosts, HOST, stamps),
            "gpu": {address: metrics([row.get(address, {}) for row in devices], GPU, stamps)
                    for address in sorted(identities)}}
